export const meta = {
  name: 'starsiege-survey-verify',
  description: 'Verifiers re-check each range survey: disputed "unwritten" claims, the largest drafts re-measured, not_code evidence',
  phases: [
    { title: 'Verify', detail: 'one Sonnet verifier per survey, told to refute it', model: 'sonnet' },
  ],
}

const ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
const JOURNAL = '/home/olli/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/687efc87-7cc8-4155-8e15-e665078add4a/subagents/workflows/wf_30e6c81f-bf8/journal.jsonl'
const TAGS = (args && args.tags) || []

const SCHEMA = {
  type: 'object',
  required: ['tag', 'rows', 'summary', 'not_covered'],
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
          true_state: { type: 'string', enum: ['unwritten', 'draft_diff', 'draft_same_shape', 'functional', 'draft_broken', 'not_code', 'not_checked'] },
          agrees: { type: 'boolean', description: 'true when the survey row stands as it is (state and, for drafts, the strict figure within 1 point)' },
          file: { type: 'string', description: 'the recon file that holds the body you measured, or empty' },
          strict_pct: { type: 'number' },
          lenient_pct: { type: 'number' },
          diff_class: { type: 'string', enum: ['none', 'register', 'slot_frame', 'order', 'shape', 'calls_offsets', 'compile_error', 'unknown'] },
          evidence: { type: 'string', description: 'file:line and what stands there, or the first line try_func printed' },
        },
      },
    },
    summary: { type: 'string', description: 'at most 6 lines: how many rows stand, how many fall, and the bytes that change state' },
    not_covered: { type: 'string' },
    requests_used: { type: 'number' },
  },
}

function prompt(tag) {
  return `You are a read-only verifier in the Starsiege reconstruction. Repo root: ${ROOT} (run everything from there; CLAUDE.md is loaded). Today is 2026-12-05 (174th session).

A surveyor (tag ${tag}) classed every function its range still has as \`unstarted\`: unwritten (no body anywhere in recon), draft_diff, draft_same_shape, functional, not_code. The order of work for the coming weeks is ranked from those bytes. A text scan disagrees with part of it: the survey calls functions "unwritten" whose address is written in an unswapped recon file. Either the mention is only a comment (a list of unwritten addresses, a caller's note) and the survey is right, or a body exists and the surveyor missed it. ONE deliverable: for each row of your list the TRUE state, with the evidence. Try to refute the survey: a row stands only when the file shows it.

Your list (four sections): \`python3 -I scripts/probes/survey_table.py ${JOURNAL} --cross --tag ${tag}\`
The survey's report: recon/notes/reports/survey_${tag}_2026-12-05.md (read it only where a row needs it).
Setup: \`export SS_WORK=work/vf_${tag}; mkdir -p $SS_WORK\` in every Bash call that compiles. Long output to a file under $SS_WORK.

Section A (survey and scan disagree; every row):
- \`grep -n -i ADDR FILE\` for each file named, then read about 20 lines around each hit (\`sed -n\`). A BODY = C++ code of a function that the comment or the file's head assigns to this retail address (also in a \`.new.cpp\`, \`.draft.cpp\`, \`_wip\` or numbered variant: those are drafts). A MENTION = the address in a list ("unwritten: ...", "left: ..."), in a caller's comment, as a call target or in a declaration: no body.
- If a body exists: measure it, strict (no flag): \`.venv/bin/python -I scripts/try_func.py recon/<lib>/code/FILE.cpp SYMBOL-SUBSTRING ADDR\`; on DIFF once more with \`-S\`. Several variant files: measure at most three and report the best strict figure with its file. NO-SYMBOL prints the object's symbols: pick the right one and retry once. COMPILE-ERROR: state draft_broken with the first error.
- If only mentions: true_state unwritten, evidence = file:line and what the line is.
Section B (the largest drafts): re-measure each as above; agrees = same state and strict figure within 1 point.
Section C (largest "unwritten" rows the scan agrees with): the scan misses a body that does not write its address. Search by name: the name in your list or in \`grep -i ADDR tables/match_status.csv\`, the class name, a string the function uses (\`.venv/bin/python -I scripts/blockmap.py ADDR ADDR+SIZE\` prints strings and callees): \`grep -rln "NAME" recon/*/code --include=*.cpp | head\`. No body found by two searches: unwritten stands (say which searches).
Section D (not_code / not_checked): check the claim: \`grep -n -i ADDR tables/not_class_runs.csv tables/class_runs.csv\`, \`python3 -I scripts/range_state.py ADDR ADDR+SIZE\`, and what \`blockmap.py\` shows for it. not_checked rows: classify them yourself by A's method.

Batch the measurements: one Bash call with a loop over many functions, first line of each only.
Limits: you edit nothing outside $SS_WORK. No check_state, no check_full, no git command that writes, no agents, no pgrep or sleep loops. No disassembly listing and no retail bytes in your answer (addresses, names, percentages, file:line, prose). Stop and answer at about 40 requests or 100k of context; rows you did not reach go into not_covered and are NOT returned as rows. Report figures exactly as the tools print them.`
}

phase('Verify')
const out = await parallel(TAGS.map(tag => () =>
  agent(prompt(tag), { label: `verify:${tag}`, phase: 'Verify', model: 'sonnet', schema: SCHEMA }).then(r => (r ? { ...r, tag } : null))))
log(`verifiers returned: ${out.filter(Boolean).length} of ${TAGS.length}`)
return { verified: out.filter(Boolean), missing: TAGS.filter((t, i) => !out[i]) }
