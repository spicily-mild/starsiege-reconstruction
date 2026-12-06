export const meta = {
  name: 'starsiege-wave-args-check',
  description: 'Read-only check of the prepared wave arguments (waves 6-9, 28 first-draft units): each item re-checked by a Sonnet checker told to refute it (already written? a Tribes file? wrong path or fact? header clash inside the wave?)',
  phases: [
    { title: 'Check', detail: 'one Sonnet checker per group of about five items, told to refute each item', model: 'sonnet' },
  ],
}

const ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
const GROUPS = args.groups
if (!GROUPS || !GROUPS.length) throw new Error('args.groups is empty')

const SCHEMA = {
  type: 'object',
  required: ['group', 'items', 'summary', 'not_covered'],
  properties: {
    group: { type: 'string' },
    items: {
      type: 'array',
      items: {
        type: 'object',
        required: ['name', 'verdict', 'findings'],
        properties: {
          name: { type: 'string' },
          verdict: { type: 'string', enum: ['stands', 'fix', 'drop'], description: 'stands = launch as written; fix = launch after the changes in findings; drop = not a first-draft unit (already written, a Tribes file holds all of it and is swapped, or blocked)' },
          findings: {
            type: 'array',
            items: {
              type: 'object',
              required: ['kind', 'what', 'evidence'],
              properties: {
                kind: { type: 'string', enum: ['already_written', 'tribes_file', 'wrong_path', 'wrong_fact', 'header_clash', 'range', 'brief', 'other'] },
                what: { type: 'string', description: 'one or two lines: what is wrong or missing' },
                evidence: { type: 'string', description: 'file:line, a table row, or the first line a tool printed' },
                fix: { type: 'string', description: 'the exact change to the unit (a path, a sentence of facts, an address to add or remove), or empty' },
              },
            },
          },
        },
      },
    },
    summary: { type: 'string', description: 'at most 6 lines' },
    not_covered: { type: 'string' },
    requests_used: { type: 'number' },
  },
}

function prompt(g) {
  return `You are a read-only checker in the Starsiege reconstruction. Repo root: ${ROOT} (run everything from there; CLAUDE.md is loaded). Today is 2026-12-05 (187th session).

The lead prepared waves of class runs for FIRST DRAFTS: each item sends one Sonnet matcher (about 1-2 million cost units) to write functions that have no body anywhere in recon, in the holes between swapped part files. A wrong item wastes a whole run. ONE deliverable: for each item of your group, try to refute it and say whether it stands, needs a fix, or must be dropped.

Your group ${g.tag}: the items ${g.names.join(', ')} of ${g.file} (read them with: python3 -I -c "import json;[print(json.dumps(i,indent=1)) for i in json.load(open('${g.file}'))['items'] if i['name'] in ${JSON.stringify(g.names).replace(/"/g, "'")}]"). The unit list they were generated from: recon/notes/wave_units_2026-12-05.json (fields addrs = the functions the unit is for, holes, family, needs). The other items of the same file run at the same time.

Per item, check in this order and stop digging once an item is clearly fine on a point:
1. ALREADY WRITTEN? For every function the facts mark "YOURS, never written": \`grep -rn -i "0xADDR" recon/*/code --include=*.cpp --include=*.inc | head\` and read about 15 lines around each hit that is not in a swapped neighbour (\`sed -n\`). A BODY = C++ code of a function that a comment or the file head assigns to this address (also in .new.cpp, .draft.cpp, _wip or numbered variants). A MENTION (a "not written" list, a caller's comment, a call target, a declaration) is no body. Also \`grep -i ADDR tables/second_tier.csv tables/functional.csv tables/blockers.csv\`. If a body exists: finding already_written with file:line (the function must leave the unit).
2. THE TRIBES CHECK (owner's rule: every item before the launch): \`python3 -I scripts/sources.py CLASSNAME\` (and a second spelling: FearGui::X for SimGui::X, the short name without Gui/Sim/ES prefix) and \`ls tribes/program/code tribes/darkstar/*/code 2>/dev/null | grep -i WORD\`. A Tribes file that holds the same function(s) and is not named in the item's \`tribes\` field or facts: finding tribes_file (the item becomes a back-port). A Tribes class of the same name with different code is NOT a finding when the facts already say so.
3. PATHS AND BRIEFS: every path in facts, \`brief\` and \`tribes\` exists (\`ls\`); each brief lists the item's YOURS addresses (\`grep -c -i ADDR BRIEF\`); header and stem are free: \`ls recon/include/HEADER recon/*/code/STEM*.cpp\` must find nothing.
4. RANGE: \`python3 -I scripts/range_state.py LO HI\` for each hole named in \`limits\`: no swapped file inside a hole, and the YOURS addresses are \`unstarted\`.
5. FACTS: every claim in the hand-written first part of \`facts\` (sizes, names, percentages, "X is declared in Y", "H-0NN", "at its stop rule", a caller) that is cheap to check: \`grep -n\` the header or table named, \`grep -i ADDR tables/match_status.csv\` for a size. A claim the files contradict: finding wrong_fact with the corrected sentence in \`fix\`. Do not re-measure drafts with the compiler.
6. HEADER CLASH INSIDE THE WAVE: the private header family of the item (unit field \`family\`) must not be the family of another item of the same file, and two items must not need NEW declarations in one and the same existing header. \`grep -n "#include" \` on one or two existing sources of the class shows what they include. Many classes include vehicle_p.h or guiPersTags_p.h read-only: that alone is no clash. A clash: finding header_clash naming both items.
7. Anything else that would make the run fail or waste it (a unit marked \`needs: run H\` whose need is in fact already met in the header; a function that is not code; a unit that is blocked by a row of tables/blockers.csv): finding other.

Limits: you edit nothing; no compiler runs needed; no check_state or check_full; no git command that writes; no agents; no sleep loops. THE REPOSITORY IS PUBLIC: no disassembly listing, instruction lines or retail bytes in your answer. Stop and answer at about 45 requests or 110k of context; items you did not reach go under not_covered, never a guessed verdict. An item with no finding gets verdict stands and an empty findings list.`
}

const results = await parallel(GROUPS.map(g => () =>
  agent(prompt(g), { label: `check:${g.tag}`, phase: 'Check', model: 'sonnet', schema: SCHEMA }).then(r => (r ? { ...r, group: g.tag } : { group: g.tag, failed: true }))))
const done = results.filter(Boolean)
log(`checked groups: ${done.filter(r => !r.failed).length} of ${GROUPS.length}`)
return done