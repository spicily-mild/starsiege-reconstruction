export const meta = {
  name: 'starsiege-155',
  description: '155th: consoleCallback stub cases (3 matchers), showList exact (1 matcher), and one sequential lead chain: re-verify 153rd requests, apply the safe ones + cc header requests with a check, then R13 placement fix; a verifier at the end',
  phases: [
    { title: 'Matchers', detail: 'cc stubs in 3 agents, showList', model: 'sonnet' },
    { title: 'Lead chain', detail: 'triage re-check (read-only), apply with check_state, R13' },
    { title: 'Verify', detail: 'independent re-check of every claimed swaps line and exact case' },
  ],
}
const root = '/home/olli/claude/transfer/linux_kit/starsiege'
const D = '2026-12-03'
const R = {
  type: 'object',
  properties: {
    exact: { type: 'array', items: { type: 'string' }, description: 'cases/functions/rows done: order:name or address:name or Rnn' },
    regs_only: { type: 'array', items: { type: 'string' } },
    diff: { type: 'array', items: { type: 'string' }, description: 'item | first difference / reason failed' },
    not_worked: { type: 'array', items: { type: 'string' } },
    requests: { type: 'array', items: { type: 'string' }, description: 'header changes / pins / renames the lead must make, with evidence' },
    swaps: { type: 'array', items: { type: 'string' }, description: 'swaps lines with PREFLIGHT PASS (matchers) or lines now active (lead)' },
    files_changed: { type: 'array', items: { type: 'string' } },
    report: { type: 'string' },
    summary: { type: 'string' },
  },
  required: ['exact', 'diff', 'not_worked', 'requests', 'swaps', 'report', 'summary'],
}
const rules = (name) => `YOUR NAME: ${name}. Work in ${root}; in every shell command: cd ${root} && export SS_WORK=work/${name} && ... Every name and signature starts with python3 -I scripts/sources.py WORD. Stop rule: two rounds of variants that do not move the first difference. CAP about 60 tool calls, then leave everything compiling and report. If a write into recon/ is refused by a hook (a relink check is running), keep working in work/${name} and retry later. Write your report to ${root}/recon/notes/reports/${name}_${D}.md.`
const mrules = (name) => rules(name) + ` NEVER run tools/check_state, tools/check_full or scripts/swap_bisect.py; edit no recon file outside the ones named for you; a shared-header change is a request in your result (a local cast meanwhile, with a comment).`
const CC = ` First read ${root}/recon/program/code/fearCC/README.txt (how to compile and score one case: recon/program/tools_cc_skel/score.sh --case VALUE, case.py ORDER) and ${root}/recon/notes/reports/cc_int_${D}.md (the integration state: frame/register ranking is C25 and NOT yours; score bodies by shape, register/frame-only = regs_only). Case table ${root}/recon/notes/fearplug_cases_${D}.csv. The 1999 scripts name the commands (data/extract/pick_nov13/data1_files/scripts/*.cs). Literal text exactly retail's (retdata.py). Two other agents edit other .inc files at the same time; a lead agent may change headers in recon/include meanwhile (rebuild if a compile breaks, report it). Edit ONLY your .inc files (plus at most one line each in the Stand-ins block of fearPlugin_cc.cpp, named in your report). The function is not swapped (swaps only whole): swaps stays empty.`

const matchers = [
  () => agent(mrules('cc_s1') + CC + ` YOUR CASES: order 045 createServer (recon/program/code/fearCC/045_createServer.inc, the largest stub). Write the body for real from retail (case.py 045), then score.`,
    { label: 'cc_s1', phase: 'Matchers', schema: R, agentType: 'matcher', model: 'sonnet' }),
  () => agent(mrules('cc_s2') + CC + ` YOUR CASES: order 034 focusCamera and 035 smoothCameraPath (034_focusCamera.inc, 035_smoothCameraPath.inc). Case 033 playerFocusCamera sets the head's bool flag [ebp-0x39] and FALLS INTO 034, which tests it: do not edit 033.`,
    { label: 'cc_s2', phase: 'Matchers', schema: R, agentType: 'matcher', model: 'sonnet' }),
  () => agent(mrules('cc_s3') + CC + ` YOUR CASES: playSound (find its .inc: ls recon/program/code/fearCC | grep -i playSound; it may be a partial stub) and order 152 checkDirectXVersion (152_checkDirectXVersion.inc).`,
    { label: 'cc_s3', phase: 'Matchers', schema: R, agentType: 'matcher', model: 'sonnet' }),
  () => agent(mrules('sx_show') + ` TASK: JoinDelegate::showList 0x536214 (768 B, no literals) is at 99.2% strict: retail keeps the local "servers" in a stack slot; \`volatile\` reproduces it but is not original source. Read recon/notes/reports/sx_join_${D}.md and we_join_${D}.md, wf_join_${D}.md first (draft file and neighbours there). Find a plausible 1999 spelling that keeps it in memory (C34: a variable used again later stays on the stack; its address taken by a call or reference parameter, e.g. passing it by reference to a helper, an iterator object, a Vector/VectorPtr member access, a for-loop over a container whose begin/end are re-read, a second use after a call; BORLAND_QUIRKS.md search "stack" "spill"; scripts/cpp_permuter.py on the draft). Score with strict .venv/bin/python -I scripts/try_func.py. If exact: put showList (and, if the reports say so, joinDelegate_z1 + updateButtons from the x3 draft) in a NEW part joinDelegate_sx2.cpp, run scripts/swap_preflight.py with SS_SWAPS=work/sx_show/swaps.txt (a copy of tools/swaps.txt), return only PREFLIGHT PASS lines. If not exact after the stop rule: record it functional-candidate with the exact difference.`,
    { label: 'sx_show', phase: 'Matchers', schema: R, agentType: 'matcher', model: 'sonnet' }),
]

async function leadChain() {
  const tri = await agent(rules('tri155') + ` READ-ONLY (edit nothing in recon/ or tables/ except your report). TASK: re-check ${root}/recon/notes/batch153/requests_triage.md row by row with tools, not grep: it was a shallow first pass (10 UNSURE; some rows may be done already by the 154th: recon/notes/batch152/apply_154_A.md, _B.md, PROGRESS_LOG 154th). For each row: is it still open (git log -S, grep tools/swaps.txt, the header as it is now); for swaps-line rows run scripts/swap_preflight.py against a COPY (SS_SWAPS=work/tri155/swaps.txt); for header rows name every swapped includer (grep -l the header over files in tools/swaps.txt) and the exact edit; for UNSURE rows settle them with retail (retdis.py, try_func.py) or mark NEEDS-AGENT. Also collect the header requests of the cc_* reports (recon/notes/reports/cc_*_${D}.md, cc_int's Requests section: ESNavMarker/esNavMarker_p.h PlayerPacketStreamClient guard, SimManager::eventQueue access, Vehicle::playOrderSound 5th param float, retBuf probably not needed) as rows C1.. with the same checks. Output ${root}/recon/notes/batch155/requests_verified.md: id | target | exact edit | verdict APPLY-NOW / APPLY-RISKY / DONE / DROP / NEEDS-AGENT | bytes | evidence (command + result). In the result: exact = APPLY-NOW ids, diff = APPLY-RISKY ids with risk, not_worked = NEEDS-AGENT ids.`,
    { label: 'tri155', phase: 'Lead chain', schema: R, agentType: 'verifier' })
  log(`triage: ${tri ? tri.summary : 'no result'}`)
  const app = await agent(rules('apply155') + ` You are the lead's header/swaps applier. TASK: apply the APPLY-NOW rows of ${root}/recon/notes/batch155/requests_verified.md (result of the re-check: ${JSON.stringify(tri)}), then APPLY-RISKY rows one group at a time if budget remains. Other agents are editing recon/program/code/fearCC/*.inc and joinDelegate_sx* / showList drafts: never touch those. Header edits: scripts/header_change.py where it applies; keep every swapped includer compiling. Swaps lines: only after scripts/swap_preflight.py PASS. Gate: tools/check_state --full (Bash timeout 600000, log tail only) after each group; on failure python3 -I scripts/relink_triage.py, revert or park that group (swaps.py park NAME "155th: ..."), never leave it failing. Do NOT commit (the lead commits). Record 1999 differences in tables/differences_1999.csv, guessed names marked GUESS. Write ${root}/recon/notes/batch155/apply_155.md. Result: exact = rows applied, diff = rows tried and reverted with reason, not_worked = rows left, swaps = lines now active that you added.`,
    { label: 'apply155', phase: 'Lead chain', schema: R, agentType: 'headers' })
  log(`apply: ${app ? app.summary : 'no result'}`)
  const r13 = await agent(rules('r13_155') + ` TASK: R13 placement fix. vehCustController_q1/q2/q3 are parked: their file-scope data must follow the array at 0x6d9098 that vehCustController_p8c.cpp defines today, but retail places 0x6d9098 before theirs (PROGRESS_LOG 154th, recon/notes/batch152/apply_154_C.md, tools/swaps.txt lines with vehCustController). Fix: move the 0x6d9098 definition into the earliest part (by retail address) whose data range covers it or precedes q1's, keep p8c's code referring to it extern; preflight each changed line (scripts/swap_preflight.py SRC ADDR DATA); then unpark q1, q2, q3 one at a time (python3 -I scripts/swaps.py unpark NAME) with tools/check_state --full after each (timeout 600000; log tail only; it holds a lock); on failure relink_triage.py and park again with the reason. A changed swapped file and its swaps line change in ONE command. If budget remains: the joinDelegate_p4 pin (recon/notes/reports/wi_int_${D}.md and we_join_${D}.md say what) the same way. Never leave the check failing. Do NOT commit. Result: exact = parts now in, diff = tried and parked with reason.`,
    { label: 'r13_155', phase: 'Lead chain', schema: R, agentType: 'headers' })
  return { tri, app, r13 }
}

phase('Matchers')
const all = await parallel([() => leadChain(), ...matchers])
const [lead, s1, s2, s3, show] = all
phase('Verify')
const ver = await agent(`YOUR NAME: ver155. Work in ${root} (export SS_WORK=work/ver155). READ-ONLY. Re-check every claim below with the tools, adversarially (default to NOT CONFIRMED when a tool does not show it): (a) every swaps line claimed by matchers: scripts/swap_preflight.py against a copy of tools/swaps.txt (SS_SWAPS=work/ver155/swaps.txt); (b) every line the lead chain says is now active: grep tools/swaps.txt, and run tools/check_state --full ONCE at the end (timeout 600000, tail of the log) to confirm ALL CHECKS PASSED; (c) for the cc cases claimed exact: recon/program/tools_cc_skel/score.sh --all and compare (also report the whole-function strict % from try_func.py recon/program/code/fearPlugin_cc.cpp consoleCallback 0x4afd38); (d) every header edit compiles for its swapped includers. Claims: ${JSON.stringify({ lead, cc_s1: s1, cc_s2: s2, cc_s3: s3, sx_show: show })}. Write ${root}/recon/notes/reports/ver155_${D}.md. Result: exact = confirmed claims, diff = refuted claims with the tool output line.`,
  { label: 'ver155', phase: 'Verify', schema: R, agentType: 'verifier' })
return { lead, cc_s1: s1, cc_s2: s2, cc_s3: s3, sx_show: show, verify: ver }
