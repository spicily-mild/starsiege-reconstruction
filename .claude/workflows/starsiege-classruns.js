export const meta = {
  name: 'starsiege-classruns',
  description: 'Parallel S1 class runs: one sonnet matcher per Starsiege-only class, own work folder and swaps copy; the lead accepts with accept_run.py',
  whenToUse: 'The lead chose a wave of class runs by the test in CLAUDE.md "Agents" (independent units, one per class family and private header; STATUS Next item 3). args: {date: "YYYY-MM-DD", deadline?: "HH:MM:SS", items: [...]}; see .claude/skills/parallel-run/SKILL.md, section "Class runs in parallel"',
  phases: [{ title: 'Class runs', detail: 'one matcher per class, files and work folders disjoint', model: 'sonnet' }],
}
// args.items: one object per agent (independent classes only: no two items share a range, a private header or a class family):
//   {name, what, range, limits, brief, header, stem, lib?, facts?, tribes?, model?, effort?}
//   tribes  (2026-11-27) a Tribes file path or a list of them: the item is a BACK-PORT; the prompt says to start from them (skill backport)
//   args.dry (2026-12-06) true: check the args (date, unique names, fields, limits, overlap) and return BEFORE the first agent: a wave is proven without a launch
//   args.nogate (2026-12-04) true: agents never run check_state (another job edits shared headers); swap_preflight only, the lead gates
//   cap     (2026-11-27, a trial) about how many tool calls the agent may make before it reports and returns (default 60)
//   model   reaches the agent call below (default sonnet); scripts/swarm_cost.py prints the model the replies name, per agent
//   name    short, unique, letters/digits: the agent's work folder work/<name>, its tools folder and its report file
//   what    the class or classes, in words;  range: the brief's `file, at least`;  limits: the addresses the agent may write inside
//   brief   work/briefs/<CLASS>.md from scripts/make_brief.py;  header: private header name in recon/include;  stem: source file stem
// The standing rules of a class run are in .claude/agents/matcher.md: this prompt adds only the target and the rules of a parallel run.
const DATE = args.date
const D = args.deadline
if (!DATE) throw new Error('args.date (YYYY-MM-DD) is missing: it names the report files')
const REPORT = {
  type: 'object',
  properties: {
    name: { type: 'string' },
    swaps_lines: { type: 'array', items: { type: 'string' } },
    gate: { type: 'string' },
    written: { type: 'integer' }, exact: { type: 'integer' }, functional: { type: 'integer' }, diff: { type: 'integer' }, unwritten: { type: 'integer' },
    bytes_in_parts: { type: 'integer' },
    bounds: { type: 'string' },
    blocker: { type: 'string' },
    requests: { type: 'array', items: { type: 'string' } },
    report: { type: 'string' },
  },
  required: ['name', 'swaps_lines', 'gate', 'written', 'exact', 'report'],
}
const prompt = (it) => `Class run "${it.name}" in a PARALLEL S1 run of the Starsiege reconstruction (repo root /home/olli/claude/transfer/linux_kit/starsiege). Other matcher agents work other classes at the same time; the lead accepts every run afterwards with scripts/accept_run.py.
Your standing rules are the two class-run sections of your agent definition and the skill .claude/skills/starsiege-only/SKILL.md. Do NOT read docs/STATUS.md or docs/WORK_PACKAGES.md and do not run scripts/session_start.py: this prompt and the brief are the whole task.

TARGET: ${it.what}; retail ${it.range}. That range is the brief's "file, at least": a lower-bound hint from references, and such a range was several 1999 files three times out of five. Decide the file bounds first (what precedes the first constructor, what follows the last vtable user, the end markers named in the skill) and write the evidence into the file's first comment.
HARD LIMITS: write only functions inside ${it.limits}. Code outside belongs to another agent of this run or to a swapped file: report what you learn about it, do not write it.
BRIEF: ${it.brief} (RTTI, vtables, strings and callees per function, twin code to copy, script evidence, Ghidra output). Read it instead of the project.
YOUR NAME: ${it.name}. In every shell: cd /home/olli/claude/transfer/linux_kit/starsiege && export SS_WORK=work/${it.name} SS_SWAPS=work/${it.name}/swaps.txt   (first: mkdir -p work/${it.name} && cp tools/swaps.txt work/${it.name}/swaps.txt)
YOUR FILES: the private header recon/include/${it.header} (new; nothing else includes it), the source recon/${it.lib || 'program'}/code/${it.stem}.cpp and its parts ${it.stem}_pN.cpp, saved variants and helper scripts under recon/program/tools_${it.name}/, the full report recon/notes/reports/${it.name}_${DATE}.md.
${it.facts ? 'KNOWN: ' + it.facts : ''}
${it.tribes ? 'BACK-PORT: this item is a Tribes file, not a file to write from nothing. Start from ' + [].concat(it.tribes).join(', ') + ' with the skill .claude/skills/backport/SKILL.md (copy it into YOUR FILES, then change it to the retail 1.000 form); the brief is the retail evidence.' : ''}
RULES OF A PARALLEL RUN (they override the standing rules where they differ)
${args.nogate ? '- NO GATE IN THIS RUN (overrides every gate line below): another job is editing shared headers at the same time. Never run tools/check_state. Prove each part with scripts/swap_preflight.py SRC ADDR [DATA] (strict compare, ownership, data placement, externals) and list its line under swaps_lines with the suffix " # unproven: lead gates"; the lead runs the one full check after the run.\n' : ''}- tools/check_state is serialised across all agents: a run waits for the others, and while ANY check runs the guard hook refuses writes into recon/include. A refused header edit is not an error: wait 60 seconds and repeat it. Iterate with scripts/port_file.py and scripts/funcdiff.py (your own folder, no lock).
- Run the gate (CHECK_STATE_WAIT=200 tools/check_state --full > work/${it.name}/check_full.log 2>&1, then read its last 5 lines; a last line "relink not run (queue)" means the lock was busy: do not run it again, report that line) only when parts are ready to prove, at most three times in the whole run.
- Never edit an existing header in recon/include, tools/swaps.txt, tools/communal_pins.txt, docs/, tables/ or a recon file that is not yours; never commit; never run git checkout, stash, reset or clean. A needed change outside your files is a line under requests (file, member or line, the retail evidence).
- If your gate fails only for a reason the lead must fix (a communal pin, a shared header, a swapped caller's name), keep the part, list its line under swaps_lines with the suffix " # unproven: <reason>" and say so under gate.
- Before reporting a part: .venv/bin/python -I scripts/name_conflicts.py --objs work/${it.name} --list work/${it.name}/swaps.txt
- Before each gate run, per part: .venv/bin/python -I scripts/probes/lib_extern_check.py --obj work/${it.name}/PART.obj _TEXT=ADDR [_DATA=ADDR] (half a second). A FLAG line is a library function called under a name retail does not link (mkdir for _mkdir pulled a library stub and failed a relink): change the spelling of the call until no FLAG is left (docs/HANDOFF_MATCHING.md trap 22).
- CONTEXT IS THE COST: every tool call re-reads your whole conversation (last wave: up to 150 calls and 360k tokens per agent). Count your tool calls. After about ${it.cap || 60}: start no new function; leave your files compiling, prove what is ready (one gate run), write the report with the state of every unfinished function (what was tried, the first difference left) and return. A fresh agent continues from your report.
${D ? '- HARD DEADLINE ' + D + ' local time (date +%T, check it every few steps). At the deadline: make sure your files compile, write the report file, return. The run is stopped about a minute later.' : ''}
RETURN: name; swaps_lines exactly as they must go into tools/swaps.txt; gate (the ALL CHECKS PASSED line of your last check, or why there is none); counts written / exact / functional / diff / unwritten; bytes_in_parts (bytes of the parts in swaps_lines); bounds (the file bounds you decided, one line); blocker (the largest exact run that could not be swapped and why); requests; report (the path of the full report).`
const items = args.items || []
if (!items.length) throw new Error('args.items is empty: see .claude/skills/parallel-run/SKILL.md, "Class runs in parallel"')
const names = items.map(it => it.name)
if (new Set(names).size !== names.length) throw new Error('item names must be unique')
const span = (s) => { const m = /0x([0-9a-f]+)-0x([0-9a-f]+)/i.exec(s || ''); return m ? [parseInt(m[1], 16), parseInt(m[2], 16)] : null }
for (let i = 0; i < items.length; i++) for (let j = i + 1; j < items.length; j++) {
  const a = span(items[i].limits), b = span(items[j].limits)
  if (!a || !b) throw new Error('every item needs limits "0xLO-0xHI"')
  if (a[0] < b[1] && b[0] < a[1]) throw new Error(`limits overlap: ${items[i].name} and ${items[j].name}`)
}
const missing = items.flatMap(it => ['name', 'what', 'range', 'limits', 'brief', 'header', 'stem'].filter(k => !it[k]).map(k => `${it.name || '?'}.${k}`))
if (missing.length) throw new Error('items lack fields: ' + missing.join(', '))
if (args.dry) return { dry: true, checked: 'date, unique names, fields, limits, no overlap', items: names, prompt_chars: items.map(it => prompt(it).length) }
log(`${items.length} class runs${D ? ', deadline ' + D : ''}: ${names.join(', ')}`)
phase('Class runs')
const results = await parallel(items.map(it => () =>
  agent(prompt(it), { label: it.name, phase: 'Class runs', schema: REPORT, agentType: 'matcher', model: it.model || 'sonnet', ...(it.effort ? { effort: it.effort } : {}) })
    .then(r => r ? { ...r, name: it.name } : { name: it.name, swaps_lines: [], gate: 'no report (agent stopped or failed)', written: 0, exact: 0, report: '' })))
return results.filter(Boolean)
