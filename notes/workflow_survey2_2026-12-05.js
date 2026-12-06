export const meta = {
  name: 'starsiege-open-ranges-survey2',
  description: 'Read-only second survey: the unstarted functions of 256 B or more that no survey has classed (204 functions, 162 KB, 10 lists), each list re-checked by a verifier told to refute it; finds the first-draft units for the next part waves',
  phases: [
    { title: 'Survey', detail: 'one Sonnet surveyor per list: per-function state measured with strict try_func, next units with what a class-run brief needs', model: 'sonnet' },
    { title: 'Verify', detail: 'one Sonnet verifier per list, told to refute the survey rows and the fresh-write units', model: 'sonnet' },
  ],
}

const ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
const DATE = '2026-12-05'
const ITEMS = args.items
if (!ITEMS || !ITEMS.length) throw new Error('args.items is empty: work/sv2/items.json of scripts/probes/survey_split.py')

const STATES = ['unwritten', 'draft_diff', 'draft_same_shape', 'functional', 'draft_broken', 'not_code', 'not_checked']
const DIFFS = ['none', 'register', 'slot_frame', 'order', 'shape', 'calls_offsets', 'compile_error', 'unknown']

const SURVEY_SCHEMA = {
  type: 'object',
  required: ['tag', 'functions', 'next_units', 'summary', 'report_path', 'not_covered'],
  properties: {
    tag: { type: 'string' },
    summary: { type: 'string', description: 'at most 8 lines: what the list holds, in plain words' },
    functions: {
      type: 'array',
      items: {
        type: 'object',
        required: ['addr', 'size', 'state'],
        properties: {
          addr: { type: 'string', description: 'retail address, 0x...' },
          size: { type: 'number' },
          name: { type: 'string', description: 'our name (a guess unless verified) or empty' },
          state: { type: 'string', enum: STATES },
          hint_draft: { type: 'boolean', description: 'true when the list column hint_state says draft, second_tier or blocker for this row' },
          file: { type: 'string', description: 'recon path of the draft, or empty' },
          strict_pct: { type: 'number', description: 'strict try_func similarity, 100 for SAME-SHAPE; omit when unwritten' },
          lenient_pct: { type: 'number', description: 'try_func -S similarity when strict is a DIFF' },
          measured: { type: 'boolean', description: 'true = you ran try_func now; false = the figure is from a record' },
          diff_class: { type: 'string', enum: DIFFS },
          rounds: { type: 'number', description: 'rounds of variants the records show for it, 0 if none' },
          note: { type: 'string', description: 'one line: for unwritten with hint_draft what the mention in the hinted file really is; else why it is not in the relink, the blocker, a twin or Tribes lead, the record you read' },
        },
      },
    },
    next_units: {
      type: 'array',
      items: {
        type: 'object',
        required: ['what', 'bytes', 'kind', 'why'],
        properties: {
          what: { type: 'string' },
          cls: { type: 'string', description: 'the class name as the status table label or the RTTI spells it (for scripts/make_brief.py)' },
          addrs: { type: 'string', description: 'the addresses of the unit, space separated' },
          range: { type: 'string', description: '0xLO-0xHI: the free stretch the unit lies in (between the swapped files around it, from range_state.py)' },
          bytes: { type: 'number' },
          kind: { type: 'string', enum: ['fresh_write', 'backport', 'spelling_round', 'model_first', 'header_first', 'swap_ready', 'whole_only', 'toolchain', 'park'] },
          header: { type: 'string', description: 'existing private header(s) in recon/include the class files include, or empty' },
          header_change: { type: 'string', description: 'a change the unit needs in an EXISTING shared or private header (member, slot, signature), or empty when it can be written with what is declared' },
          tribes: { type: 'string', description: 'a Tribes file or class that is the same code or a close relative (path under tribes/), or empty' },
          read_first: { type: 'string', description: 'recon files and the earlier run report a matcher should read first (paths that exist)' },
          needs: { type: 'string', description: 'what must exist first (a header change, a layout, a model, a pin), or empty' },
          why: { type: 'string' },
        },
      },
    },
    stale_records: { type: 'array', items: { type: 'string' }, description: 'rows of class_runs.csv, blockers.csv, second_tier.csv, STATUS or a file head comment that your measurement contradicts: where, what it says, what is true' },
    not_covered: { type: 'string', description: 'what you did not look at and why; empty when everything was covered' },
    report_path: { type: 'string' },
    requests_used: { type: 'number' },
  },
}

const VERIFY_SCHEMA = {
  type: 'object',
  required: ['tag', 'rows', 'units', 'summary', 'not_covered'],
  properties: {
    tag: { type: 'string' },
    rows: {
      type: 'array',
      items: {
        type: 'object',
        required: ['addr', 'section', 'survey_state', 'true_state', 'agrees', 'evidence'],
        properties: {
          addr: { type: 'string' },
          size: { type: 'number' },
          section: { type: 'string', enum: ['A', 'B', 'C', 'D'] },
          survey_state: { type: 'string' },
          true_state: { type: 'string', enum: STATES },
          agrees: { type: 'boolean', description: 'true when the survey row stands as it is (state and, for drafts, the strict figure within 1 point)' },
          file: { type: 'string', description: 'the recon file that holds the body you measured, or empty' },
          strict_pct: { type: 'number' },
          lenient_pct: { type: 'number' },
          diff_class: { type: 'string', enum: DIFFS },
          evidence: { type: 'string', description: 'file:line and what stands there, or the first line try_func printed' },
        },
      },
    },
    units: {
      type: 'array',
      items: {
        type: 'object',
        required: ['what', 'stands', 'evidence'],
        properties: {
          what: { type: 'string' },
          stands: { type: 'boolean', description: 'true when the unit can go to a matcher as a first draft as the survey describes it' },
          tribes_found: { type: 'string', description: 'a Tribes file of the same class or name that the survey did not name, or empty' },
          swapped_inside: { type: 'string', description: 'swapped files inside the unit range (from range_state.py), or empty' },
          header_family: { type: 'string', description: 'vehicle_p.h, herc_p.h, tank_p.h, staticShape_p.h, hudBase_p.h, a flyer header or another private header that other classes share and this unit includes; empty when none' },
          evidence: { type: 'string' },
        },
      },
    },
    summary: { type: 'string', description: 'at most 6 lines: how many rows stand, how many fall, the bytes that change state, units that fall' },
    not_covered: { type: 'string' },
    requests_used: { type: 'number' },
  },
}

function surveyPrompt(it) {
  return `You are ONE of ${ITEMS.length} read-only surveyors of the Starsiege reconstruction. Repo root: ${ROOT} (run every command from there; the rules of CLAUDE.md are loaded for you). Today is ${DATE} (187th session).

ONE deliverable: for every function of your list, say what our files and records REALLY hold for it now, and propose the next units of work in the form a class-run brief needs. Nothing is reconstructed in this job: you write no C++ and fix nothing.

Why: the next multi-agent waves take only FIRST DRAFTS (functions never written), because a swarm over functions that already have a stuck draft brought a third of the yield (186th session). The first survey (174th) classed the 18 largest groups; your list is part of the rest: functions the status table calls \`unstarted\`, 256 B or more, in about 290 small class groups that had one class run each. The recorded figures (tables/class_runs.csv, tables/blockers.csv, head comments) are partly stale: your measurement decides, the records explain.

Your list (tag ${it.tag}): ${it.list} (${it.n} functions, ${it.bytes} B, addresses ${it.lo}-${it.hi}; columns addr,size,tu,name,hint_state,hint_files). Largest labels: ${it.title}.
hint_state and hint_files are a text scan (scripts/probes/open_functions.py) that is often wrong both ways (gate 34 of 89): \`draft\` only means the address is written somewhere in an unswapped recon file, which may be a "not written" list, a caller's comment or a declaration. A hint where to look, never your answer.

Steps
0. \`export SS_WORK=work/sv2_${it.tag}; mkdir -p $SS_WORK\` in every Bash call that compiles (try_func then keeps its objects in $SS_WORK/tf; without it agents collide). Load no skill; do not read whole docs. Long output goes to a file under $SS_WORK, you read the summary.
1. Read the list. Per tu label (class group) of the list, once: \`python3 -I scripts/range_state.py START END\` over the label's functions (the swapped files around each hole, the Tribes files placed there).
2. The records, by grep only (never a whole table or log): the addresses and the file/class names in tables/class_runs.csv, tables/blockers.csv, tables/functional.csv, tables/second_tier.csv, tables/not_class_runs.csv, tools/swaps.txt (parked lines carry their reason); the reports those rows name under recon/notes/reports/ (only the parts on your functions); the head comments of the recon sources (find them: \`grep -l -i 0xADDR recon/*/code/*.cpp recon/*/code/*.inc\`, and \`ls recon/program/code | grep -i BASE\`); docs/PROGRESS_LOG.md only by \`grep -n\` for an address or file name.
3. Measure. For every function that has a BODY in a recon file that is NOT an active line of tools/swaps.txt, run the strict check (no flag): \`.venv/bin/python -I scripts/try_func.py recon/<lib>/code/FILE.cpp SYMBOL-SUBSTRING 0xADDR\`. First line: SAME-SHAPE, DIFF <pct>, NO-SYMBOL or COMPILE-ERROR. On a DIFF run it once more with \`-S\` (lenient: REGISTERS-ONLY / SLOTS-ONLY / DIFF with both figures) to class the difference. BATCH this: one Bash call with a loop over 10-25 functions that keeps only the first line of each (\`| head -1\`), written to $SS_WORK/measure.log. Never judge by -S alone, and never copy a percentage from a record when you can measure it (set measured=false where you could not). A BODY = C++ code of a function that a comment or the file's head assigns to this retail address (also in a .new.cpp, .draft.cpp, _wip or numbered variant: those are drafts); a MENTION (a list "unwritten: ...", a caller's comment, a call target, a declaration) is no body.
4. For a function with no body anywhere: state \`unwritten\`. When the hint says draft, second_tier or blocker, set hint_draft=true and say in \`note\` what the mention really is (file:line, in a few words). For every unwritten function put a lead in \`note\` where it is cheap to see: a matched twin in a sibling file, or "fresh".
5. THE TRIBES CHECK, once per class group (owner's rule: Tribes first): \`python3 -I scripts/sources.py CLASSNAME\` (and a second word when the class has another Tribes spelling, e.g. FearGui::X for SimGui::X) shows our sources, the Tribes tree, the forks and the June 1999 debug build side by side. A Tribes file that holds the same class or the same functions makes the unit a \`backport\`, not a fresh_write: name the file under \`tribes\`.
6. States: unwritten | draft_diff (give strict_pct, lenient_pct, diff_class) | draft_same_shape (strict SAME-SHAPE but not in the relink: say in note WHY, from the records or the file: literals or data in the object, mid-dword tail, communals, a neighbour missing, whole-file-only, a failed relink with its trap) | functional (row in tables/functional.csv) | draft_broken (does not compile now: first error in note) | not_code (type descriptors, data in _TEXT, a compiler end block: name the evidence) | not_checked (you ran out of budget: never fill a row you did not check).
7. Next units, at most 8, largest bytes first, ONE class group per unit (never two units for one class or one private header), each with its kind: fresh_write (never written, a matcher can write it now) | backport (a Tribes file holds it) | spelling_round (a draft within reach of variants) | model_first | header_first (one layout or header change unblocks several functions: name it) | swap_ready (exact, needs placement work only) | whole_only (counts only when a whole giant function or file is exact) | toolchain | park (at its stop rule, no new idea). For a fresh_write or backport unit give what the brief needs: cls (the class name for make_brief.py), addrs, range (the free stretch between the swapped files around it), header (the existing private header its files include; check \`ls recon/include | grep -i NAME\` and the #include lines of the class's recon files), header_change (empty when the unit can be written with what is declared), tribes, read_first (existing recon files of the class and the earlier run's report: paths that exist). The small unstarted functions of the same class under 256 B are not in your list: they go with the unit, mention them in \`what\` only if you saw them. Bytes are retail bytes of the listed functions in the unit.
8. Report file: recon/notes/reports/survey2_${it.tag}_${DATE}.md, plain markdown, about 50-120 lines: one table of the functions (addr | size | name | state | strict | -S | file | note), then the next units, then stale records, then what you did not cover. THE REPOSITORY IS PUBLIC: no disassembly listing, no instruction lines and no retail bytes in the report or in your answer (addresses, names, sizes, percentages and prose only).

Limits
- You edit nothing except files under $SS_WORK and your one report file. No change to recon sources, headers, tables, docs, tools/swaps.txt.
- Never run tools/check_state or tools/check_full; no git command that writes; no agents; no pgrep or sleep loops.
- Stop and answer at about 50 requests or 120k of context, whichever comes first. A list of addresses you did not reach (state not_checked, and named in not_covered) is a valid result; a guessed row is not.
- Report figures exactly as the tools print them.

Your answer is the structured result (every function of your list as one row). It is read by a program and re-checked by a verifier and with the tools.`
}

const big = (rows, n) => rows.slice().sort((a, b) => (b.size || 0) - (a.size || 0)).slice(0, n)
const line = (f) => `${f.addr} | ${f.size} | ${f.state}${f.strict_pct != null ? ' ' + f.strict_pct + '%' : ''} | ${f.file || '-'} | ${(f.note || '').slice(0, 220)}`

function verifyPrompt(s, it) {
  const fn = s.functions || []
  const A = big(fn.filter(f => f.state === 'unwritten' && f.hint_draft), 12)
  const B = big(fn.filter(f => f.state === 'draft_diff' || f.state === 'draft_same_shape'), 4)
  const C = big(fn.filter(f => f.state === 'unwritten' && !f.hint_draft), 5)
  const D = big(fn.filter(f => ['not_code', 'not_checked', 'draft_broken', 'functional'].includes(f.state)), 8)
  const U = (s.next_units || []).filter(u => u.kind === 'fresh_write' || u.kind === 'backport').slice(0, 6)
  const dropped = fn.length - new Set([...A, ...B, ...C, ...D].map(f => f.addr)).size
  const sec = (name, rows) => `Section ${name} (${rows.length} rows):\n${rows.map(line).join('\n') || '(none)'}`
  return `You are a read-only verifier in the Starsiege reconstruction. Repo root: ${ROOT} (run everything from there; CLAUDE.md is loaded). Today is ${DATE} (187th session).

A surveyor (tag ${it.tag}) classed the functions of the list ${it.list}: unwritten (no body anywhere in recon), draft_diff, draft_same_shape, functional, not_code. The next multi-agent waves are composed from its "unwritten" rows and its fresh-write units, so a wrong row costs a whole agent run: a function called unwritten that has a draft sends a matcher to write it twice, and a class that has a Tribes file is a back-port, not a class run. ONE deliverable: for each row below the TRUE state with the evidence, and for each unit whether it stands. Try to refute the survey: a row stands only when the files show it.

Columns: addr | size | survey state | file | note. The survey's report: recon/notes/reports/survey2_${it.tag}_${DATE}.md (read it only where a row needs it). ${dropped} rows of the survey are not in your sections (sampled out: largest first).
${sec('A: unwritten, but a text scan found the address in an unswapped recon file', A)}
${sec('B: the largest drafts', B)}
${sec('C: the largest unwritten rows the scan agrees with', C)}
${sec('D: functional / not_code / not_checked / broken', D)}
Units E (${U.length}):
${U.map(u => `- ${u.kind} | ${u.cls || ''} | ${u.bytes} B | ${u.what} | addrs ${u.addrs || '-'} | range ${u.range || '-'} | header ${u.header || '-'} | header_change ${u.header_change || '-'} | tribes ${u.tribes || '-'} | read_first ${u.read_first || '-'}`).join('\n') || '(none)'}

Setup: \`export SS_WORK=work/vf2_${it.tag}; mkdir -p $SS_WORK\` in every Bash call that compiles. Long output to a file under $SS_WORK.
Section A (every row): \`grep -n -i ADDR\` in the files the list's hint_files column names for it (\`grep -i ADDR ${it.list}\`; paths are under recon/), then read about 20 lines around each hit (\`sed -n\`). A BODY = C++ code of a function that the comment or the file's head assigns to this retail address (also in a .new.cpp, .draft.cpp, _wip or numbered variant: those are drafts). A MENTION = the address in a list ("unwritten: ...", "left: ..."), in a caller's comment, as a call target or in a declaration: no body. If a body exists: measure it, strict (no flag): \`.venv/bin/python -I scripts/try_func.py recon/<lib>/code/FILE.cpp SYMBOL-SUBSTRING ADDR\`; on DIFF once more with \`-S\`. NO-SYMBOL prints the object's symbols: pick the right one and retry once. COMPILE-ERROR: state draft_broken with the first error. If only mentions: true_state unwritten, evidence = file:line and what the line is.
Section B: re-measure each as above; agrees = same state and strict figure within 1 point.
Section C: the scan misses a body that does not write its address. Search by name: the name in the list or in \`grep -i ADDR tables/match_status.csv\`, the class name, a string the function uses (\`.venv/bin/python -I scripts/blockmap.py ADDR ADDR+SIZE\` prints strings and callees): \`grep -rln "NAME" recon/*/code --include=*.cpp | head\`. No body found by two searches: unwritten stands (say which searches).
Section D: check the claim: \`grep -n -i ADDR tables/not_class_runs.csv tables/class_runs.csv tables/functional.csv\`, \`python3 -I scripts/range_state.py ADDR ADDR+SIZE\`, and what blockmap.py shows for it. not_checked rows: classify them yourself by A's method.
Units E (every unit): (1) \`python3 -I scripts/range_state.py LO HI\` over its range: name the swapped files inside (swapped_inside) and check that its addresses are open; (2) the Tribes check: \`python3 -I scripts/sources.py CLASSNAME\` and \`ls tribes/program/code tribes/darkstar/*/code 2>/dev/null | grep -i WORD\` for the class's short name with and without a fear/sim/gui prefix: a Tribes file the survey did not name goes under tribes_found, and the unit does not stand as fresh_write; (3) the private header: the #include lines of the class's existing recon files; name under header_family one that other classes share (vehicle_p.h, herc_p.h, tank_p.h, staticShape_p.h, hudBase_p.h, the flyer headers, or any private header two class groups include); (4) every path under read_first exists (\`ls\`). stands = the addresses are unwritten, no Tribes file holds them, and the paths exist.

Limits: you edit nothing except files under $SS_WORK. No check_state or check_full, no git command that writes, no agents, no sleep loops. THE REPOSITORY IS PUBLIC: no disassembly listing, instruction lines or retail bytes in your answer. Stop and answer at about 40 requests or 100k of context; rows you did not reach go under not_covered, never a guessed row.

Your answer is the structured result: one row per function you checked, one entry per unit.`
}

const results = await pipeline(
  ITEMS,
  (it) => agent(surveyPrompt(it), { label: `survey:${it.tag}`, phase: 'Survey', model: 'sonnet', schema: SURVEY_SCHEMA })
    .then(r => { if (!r) throw new Error('survey ' + it.tag + ' returned nothing'); return { ...r, tag: it.tag } }),
  (s, it) => agent(verifyPrompt(s, it), { label: `verify:${it.tag}`, phase: 'Verify', model: 'sonnet', schema: VERIFY_SCHEMA })
    .then(v => ({ survey: s, verify: v ? { ...v, tag: it.tag } : null })),
)

const count = (rows, st) => rows.filter(f => f.state === st).reduce((a, f) => [a[0] + 1, a[1] + (f.size || 0)], [0, 0])
const out = results.map((r, i) => {
  const it = ITEMS[i]
  if (!r) return { tag: it.tag, failed: true }
  const fn = r.survey.functions || []
  const v = r.verify
  return {
    tag: it.tag, listed: it.n, returned: fn.length,
    unwritten: count(fn, 'unwritten'), draft_diff: count(fn, 'draft_diff'), same_shape: count(fn, 'draft_same_shape'), not_code: count(fn, 'not_code'), not_checked: count(fn, 'not_checked'),
    units: (r.survey.next_units || []).map(u => `${u.kind} ${u.bytes} B ${u.cls || ''}: ${(u.what || '').slice(0, 90)}`),
    verify: v ? { rows: (v.rows || []).length, fell: (v.rows || []).filter(x => !x.agrees).map(x => `${x.addr} ${x.survey_state}->${x.true_state}`), units_fell: (v.units || []).filter(u => !u.stands).map(u => `${(u.what || '').slice(0, 70)}: ${(u.tribes_found || u.evidence || '').slice(0, 140)}`), summary: v.summary } : 'verifier returned nothing',
    report: r.survey.report_path, not_covered: r.survey.not_covered,
  }
})
log(`surveys returned: ${out.filter(o => !o.failed).length} of ${ITEMS.length}; lists without a result: ${out.filter(o => o.failed).map(o => o.tag).join(' ') || 'none'}`)
return out