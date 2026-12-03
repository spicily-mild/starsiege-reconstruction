export const meta = {
  name: 'starsiege-154-consolecallback',
  description: '154th: consoleCallback 0x4afd38 (skeleton, 8 parallel case batches, integration) and, beside it, 3 matchers (spawnExplosion, showList, Herc) and one lead-C agent (R13, R47, docs rows)',
  phases: [
    { title: 'Skeleton', detail: 'head, switch with 159 labels in source order, one .inc per case, the 49 cases under 150 B', model: 'sonnet' },
    { title: 'Batches', detail: 'one sonnet matcher per batch of about 5.5 KB of cases, editing only its own .inc files', model: 'sonnet' },
    { title: 'Integrate', detail: 'whole-function compare, frame, literal order, data part; swap only if whole' },
    { title: 'Side', detail: 'spawnExplosion, showList, Herc, lead C (checks, no header edits)', model: 'sonnet' },
  ],
}
const root = '/home/olli/claude/transfer/linux_kit/starsiege'
const PLAN = `${root}/recon/notes/fearplug_scout_2026-12-03.md`
const CSV = `${root}/recon/notes/fearplug_cases_2026-12-03.csv`
const R = {
  type: 'object',
  properties: {
    cases_exact: { type: 'array', items: { type: 'string' }, description: 'order:name of cases whose body matches retail (switch_cases.py or objdis vs retdis), register-only differences counted apart' },
    cases_regs_only: { type: 'array', items: { type: 'string' } },
    cases_diff: { type: 'array', items: { type: 'string' }, description: 'order:name | first difference' },
    cases_not_worked: { type: 'array', items: { type: 'string' } },
    requests: { type: 'array', items: { type: 'string' }, description: 'header changes / accessors / pins the lead must make, with evidence' },
    swaps: { type: 'array', items: { type: 'string' } },
    report: { type: 'string' },
    summary: { type: 'string' },
  },
  required: ['cases_exact', 'cases_diff', 'cases_not_worked', 'requests', 'report', 'summary'],
}
const rules = (name) => `YOUR NAME: ${name}. Work in ${root}; in every shell command: cd ${root} && export SS_WORK=work/${name} && ... NEVER run tools/check_state, tools/check_full or scripts/swap_bisect.py; edit no recon file outside the ones named for you; a shared-header change is a request in your result (use a local cast meanwhile, with a comment). Every name and signature starts with python3 -I scripts/sources.py WORD. The 1999 scripts name the commands (data/extract/pick_nov13/data1_files/scripts/*.cs; the usage strings are in the exe). Stop rule per case: two rounds of variants that do not move the first difference. CAP about 60 tool calls, then leave everything compiling and report. Write your report to ${root}/recon/notes/reports/${name}_2026-12-03.md with rows "order | id | name | retail_start | VERDICT | note".`

async function ccChain() {
const sk = await agent(rules('cc_skel') + ` TASK: step (1) of the plan in ${PLAN} (read it whole first; the case table is ${CSV}; the 6-case draft is recon/program/tools_wf_fear/fearcc_scout_draft.txt; the init and ids are in recon/program/code/fearPlugin.cpp and the swapped parts fearPlugin_p1..p5.cpp, read them, do not edit them). Create recon/program/code/fearPlugin_cc.cpp (ESBasePlugin::consoleCallback only: the head with its locals in retail's frame order, switch (id) with ALL 159 case labels in retail SOURCE order (CSV column source_order), shared bodies 115+116 and 119-121 as shared labels, each body as #include "fearCC/NNN_name.inc" with NNN = source order three digits) and the folder recon/program/code/fearCC/ with one .inc per case: write the 49 cases under 150 B for real, every other .inc a stub (break;) with a comment "// stub: order NNN, retail START, N B". Prove the jump table pairs: scripts/switch_cases.py (see its docstring; --frame --regs) against 0x4afd38. Also write recon/program/code/fearCC/README.txt: how to compile and score one case (the exact commands you used), which file each later batch edits, what the head looks like. The 8 later agents read that README first, so make it exact.`,
  { label: 'cc_skel', phase: 'Skeleton', schema: R, agentType: 'matcher', model: 'sonnet' })
log(`skeleton: ${sk ? sk.summary : 'no result'}`)

phase('Batches')
const batches = args.batches
const res = await parallel(batches.map(b => () =>
  agent(rules(b.tag) + ` TASK: step (2) of the plan in ${PLAN}. First read recon/program/code/fearCC/README.txt (written by the skeleton agent, whose result was: ${JSON.stringify(sk)}). Your cases (${b.bytes} B), edit ONLY their .inc files in recon/program/code/fearCC/: ${b.cases}. Seven other agents edit other .inc files at the same time, so the frame and registers of the whole function move under you: score each case by its body shape (switch_cases.py, objdis vs retdis on the case range), a register-only or frame-offset-only difference is cases_regs_only, not DIFF. Literal text must be exactly retail's (retdata.py / the strings column of the CSV).`,
    { label: b.tag, phase: 'Batches', schema: R, agentType: 'matcher', model: 'sonnet' }).then(r => ({ tag: b.tag, r }))))

phase('Integrate')
const integ = await agent(rules('cc_int') + ` TASK: step (3) of the plan in ${PLAN}: integration. The skeleton and 8 batch agents have written recon/program/code/fearPlugin_cc.cpp and recon/program/code/fearCC/*.inc; their results: ${JSON.stringify(res.filter(Boolean))}. You may edit fearPlugin_cc.cpp and any fearCC/*.inc now. Compile the whole function, compare it with retail 0x4afd38 (try_func.py strict, then -S; funcdiff.py -s/--slots), the frame size (~9.2 KB in retail), the head's register/stack choice, the literal order against 0x6ca4ec..0x6ccaec (obj_data.py vs retdata.py). Fix what is cheap across cases. If and only if the whole function and its data are exact, prepare the swaps line(s) per the plan step (4) and run scripts/swap_preflight.py; report the line only with PREFLIGHT PASS. Otherwise rank the remaining differences by how many bytes they hold back.`,
  { label: 'cc_int', phase: 'Integrate', schema: R, agentType: 'matcher', model: 'sonnet' })

return { skeleton: sk, batches: res, integration: integ }
}
const side = (name, task) => agent(rules(name) + ' ' + task, { label: name, phase: 'Side', schema: R, agentType: 'matcher', model: 'sonnet' })
const sideNote = ' Put each exact function in a NEW part file named as given, run scripts/swap_preflight.py on it with SS_SWAPS=work/NAME/swaps.txt (a copy of tools/swaps.txt), and return only PREFLIGHT PASS lines in swaps; the lead adds them. Your fields cases_* hold functions here (address:name).'
const sides = [
  () => side('sx_static', 'TASK: StaticShape spawnExplosion 0x451aa8 (2044 B), assigned by the 152nd triage R48. Read recon/notes/reports/we_static_2026-12-03.md first (its file, header and neighbours). Part name staticShape_sx1.cpp (then sx2 ...).' + sideNote),
  () => side('sx_join', 'TASK: JoinDelegate::showList 0x536214 (768 B, no literals), DIFF at 80.2% strict; best draft recon/program/tools_we_join/showList_best_80pct.txt (R55). Read recon/notes/reports/we_join_2026-12-03.md and wf_join_2026-12-03.md first: once showList is exact, joinDelegate_z1 + showList + updateButtons (x3 draft, EXACT) can be one part. Part names joinDelegate_sx1.cpp ...' + sideNote),
  () => side('sx_herc', 'TASK: Herc. (1) R53: one scripts/cpp_permuter.py run on Herc::onSimActionEvent 0x49bae0 (816 B, register-only at 98.1%, draft herc_qb.cpp); results to recon/notes/permuter/. (2) Herc::onSimRenderQueryImage 0x49be28 (800 B, NOT WORKED; x87 + spline; the Tank sibling may be swapped: grep tools/swaps.txt for tank). Read recon/notes/reports/we_herc_2026-12-03.md and wf_herc_2026-12-03.md first. herc_p.h is shared: do not edit it (requests only). Part names herc_sx1.cpp ...' + sideNote),
  () => agent(`YOUR NAME: lead_c. Work in ${root}. You do the remaining lead rows of ${root}/recon/notes/batch152/requests_triage.md (read it; passes A and B reported in recon/notes/batch152/apply_154_A.md and _B.md). Other agents are writing recon/program/code/fearPlugin_cc.cpp, recon/program/code/fearCC/, staticShape_sx*, joinDelegate_sx*, herc_sx*: never touch those; edit nothing in recon/include. Rows: (1) R13: unpark ONE of vehCustController_q1/q2/q3 at a time (python3 -I scripts/swaps.py unpark NAME), run tools/check_state --full (Bash timeout 600000; it holds a lock; log tail only); on failure python3 -I scripts/relink_triage.py and park it again with the reason (swaps.py park NAME "154th: ..."); keep the passing ones. (2) R47 staticShape_q2 0x457518 (101 B): the merge with p3e or a pin, only if a preflight passes, then one check. (3) docs-only rows R9 (tables rows), R31 (two BORLAND_QUIRKS lines), R51 (stand-ins as guesses in tables/differences_1999.csv or PROGRESS_LOG wording as the triage says). Do NOT commit (other agents are mid-edit; the lead commits at the end). Leave the last check passing. Write recon/notes/batch152/apply_154_C.md and return the structured result (cases_exact = rows applied, cases_diff = rows tried and failed with reason, cases_not_worked = rows skipped, swaps = lines now active).`,
    { label: 'lead_c', phase: 'Side', schema: R, agentType: 'headers' }),
]
const all = await parallel([() => ccChain(), ...sides])
return { cc: all[0], static: all[1], join: all[2], herc: all[3], lead_c: all[4] }
