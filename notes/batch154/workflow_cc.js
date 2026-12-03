export const meta = {
  name: 'starsiege-154-consolecallback',
  description: '154th: ESBasePlugin::consoleCallback 0x4afd38 per the wf_fear plan: skeleton + small cases, 8 parallel case batches, one integration pass',
  phases: [
    { title: 'Skeleton', detail: 'head, switch with 159 labels in source order, one .inc per case, the 49 cases under 150 B', model: 'sonnet' },
    { title: 'Batches', detail: 'one sonnet matcher per batch of about 5.5 KB of cases, editing only its own .inc files', model: 'sonnet' },
    { title: 'Integrate', detail: 'whole-function compare, frame, literal order, data part; swap only if whole' },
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

phase('Skeleton')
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
