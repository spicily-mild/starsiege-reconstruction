export const meta = {
  name: 'starsiege-161-plugins-bigfn',
  description: '161st: DatPlugin consoleCallback (skeleton, case batches, integration), fearPlugin missing case bodies + integration, PlayerManager rest, and one matcher per class area on the large unreached functions',
  phases: [
    { title: 'DatPlugin', detail: 'dc_skel (sonnet), then case batches (sonnet), then dc_int' },
    { title: 'Fear', detail: 'five sonnet agents on the missing/partial case bodies, then fc_int' },
    { title: 'PlayerManager', detail: 'missionStart, chooseTeam, processEvent (C25)' },
    { title: 'BigFn', detail: 'one sonnet matcher per class area, largest functions first', model: 'sonnet' },
  ],
}
const root = '/home/olli/claude/transfer/linux_kit/starsiege'
const DAY = '2026-12-03'
const CASES = {
  type: 'object',
  properties: {
    cases_exact: { type: 'array', items: { type: 'string' } },
    cases_regs_only: { type: 'array', items: { type: 'string' } },
    cases_diff: { type: 'array', items: { type: 'string' }, description: 'order:name | first difference' },
    cases_not_worked: { type: 'array', items: { type: 'string' } },
    requests: { type: 'array', items: { type: 'string' } },
    swaps: { type: 'array', items: { type: 'string' } },
    new_files: { type: 'array', items: { type: 'string' } },
    report: { type: 'string' },
    summary: { type: 'string' },
  },
  required: ['cases_exact', 'cases_diff', 'cases_not_worked', 'requests', 'report', 'summary'],
}
const SKEL = {
  type: 'object',
  properties: {
    ...CASES.properties,
    batches: { type: 'array', items: { type: 'object', properties: { tag: { type: 'string' }, bytes: { type: 'integer' }, cases: { type: 'string' } }, required: ['tag', 'bytes', 'cases'] },
      description: 'the stub cases split into at most 6 batches of about 5 KB, in source order; cases: "order N id I name at 0xADDR (S B); ..."; tags dc01..dc06' },
  },
  required: ['cases_exact', 'cases_diff', 'cases_not_worked', 'requests', 'report', 'summary', 'batches'],
}
const FN = {
  type: 'object',
  properties: {
    swaps: { type: 'array', items: { type: 'string' }, description: 'swaps lines with PREFLIGHT PASS, exactly as they go into tools/swaps.txt' },
    new_files: { type: 'array', items: { type: 'string' } },
    exact: { type: 'integer' }, functional: { type: 'integer' }, diff: { type: 'integer' }, not_worked: { type: 'integer' },
    requests: { type: 'array', items: { type: 'string' } },
    report: { type: 'string' },
    summary: { type: 'string', description: 'at most 4 lines' },
  },
  required: ['swaps', 'report', 'summary'],
}
const rules = (name, cap, own) => `YOUR NAME: ${name}. Work in ${root}; in every shell command: cd ${root} && export SS_WORK=work/${name} && ... NEVER run tools/check_state, tools/check_full or scripts/swap_bisect.py. Files you may edit: ${own}; every other recon file is read-only for you; a shared-header change is a request in your result (use a local declaration or cast meanwhile, marked STAND-IN). If a write into recon/ is refused by a hook (the lead's relink check is running), do work in work/${name} and try again later. Every name, signature and layout starts with python3 -I scripts/sources.py WORD; names that are not verified are guesses with a confidence number in the comment. Strict scoring: scripts/try_func.py with no flag (or switch_cases.py for switch cases). Stop rule per function or case: two rounds of variants that do not move the first difference. CAP about ${cap} tool calls, then leave everything compiling and report. Write your report to ${root}/recon/notes/reports/${name}_${DAY}.md and end it with the \`\`\`records block that scripts/record_run.py reads (its docstring gives the format).`

// ---------- DatPlugin consoleCallback chain ----------
async function dcChain() {
  const MAP = `${root}/recon/notes/switch_maps_2026-11-30/DatPlugin_0x41092c.txt`
  const sk = await agent(rules('dc_skel', 80, 'new files only: recon/program/code/DatPlugin_cc.cpp, recon/program/code/datCC/*, recon/notes/datplug_cases_2026-12-03.csv, recon/program/tools_dc_skel/*') +
    ` TASK: DatPlugin::consoleCallback, retail 0x41092c-0x4188d4 (32,680 B, ONE function, 117 addCommand ids, jump table 0x410950 with 121 entries, default 0x418881, head 520 B). Follow exactly the recipe that worked for ESBasePlugin::consoleCallback: read ${root}/recon/notes/fearplug_scout_2026-12-03.md (the scout), ${root}/recon/program/code/fearCC/README.txt and ${root}/recon/notes/reports/cc_skel_2026-12-03.md, and reuse its tools (recon/program/tools_cc_skel/: gen_skel.py, case.py, score.sh; recon/program/tools_wf_fear/cases_csv.py) by copying them into recon/program/tools_dc_skel/ and adapting. Inputs: the value-order map ${MAP}; the ids and init in recon/program/code/DatPlugin_p1.cpp (read, do not edit); recon/notes/reports/datplugin_2026-11-29.md; the 1999 data scripts that call these commands (newHerc, hercBase, hercPos, TankBase ... in the vol .cs data files under data/extract and data/install1000: grep -rl newHerc, they give the meaning of each argument). (1) Make recon/notes/datplug_cases_2026-12-03.csv: one row per case body with source order (= address order), ids, name, retail start, size, strings. (2) Create recon/program/code/DatPlugin_cc.cpp (DatPlugin::consoleCallback only: head with retail's frame order, switch (id) with ALL case labels in SOURCE order, shared bodies as shared labels, each body #include "code/datCC/NNN_name.inc") and recon/program/code/datCC/ with one .inc per case: write the cases under 150 B for real (many are tiny setters like hercRot 89 B; the newHerc/newTank/newDrone/newFlyer family is a set of near-twins, write ONE of them for real too), every other .inc a stub (break;) with "// stub: order NNN, retail START, N B". (3) Prove the jump table pairs with scripts/switch_cases.py --frame --regs against 0x41092c and score every written case. (4) Write recon/program/code/datCC/README.txt the way fearCC/README.txt is written (exact commands to compile and score one case, which file each batch edits, what the head is). (5) Return the stub cases as at most 6 batches of about 5 KB (near-twin families in one batch).`,
    { label: 'dc_skel', phase: 'DatPlugin', schema: SKEL, agentType: 'matcher', model: 'sonnet' })
  log(`dc_skel: ${sk ? sk.summary : 'no result'}`)
  if (!sk || !sk.batches || !sk.batches.length) return { sk, batches: [], int: null }
  const bs = await parallel(sk.batches.slice(0, 6).map(b => () =>
    agent(rules(b.tag, 60, `only the .inc files of your cases in recon/program/code/datCC/, and new files in recon/program/tools_${b.tag}/`) +
      ` TASK: DatPlugin::consoleCallback 0x41092c case bodies. First read recon/program/code/datCC/README.txt (by dc_skel, whose result was: ${JSON.stringify({ summary: sk.summary, requests: sk.requests })}) and recon/notes/datplug_cases_2026-12-03.csv. Your cases (${b.bytes} B): ${b.cases}. Other agents edit other .inc files at the same time, so the frame and registers of the whole function move under you: score each case by its body shape (switch_cases.py --frame --regs); a register-only or frame-offset-only difference goes in cases_regs_only, not DIFF. Literal text must be exactly retail's (scripts/retdata.py). The 1999 data .cs files that call your commands give the argument meanings.`,
      { label: b.tag, phase: 'DatPlugin', schema: CASES, agentType: 'matcher', model: 'sonnet' }).then(r => ({ tag: b.tag, r }))))
  const done = bs.filter(Boolean)
  const it = await agent(rules('dc_int', 90, 'recon/program/code/DatPlugin_cc.cpp, recon/program/code/datCC/*, new files in recon/program/tools_dc_int/') +
    ` TASK: integrate DatPlugin::consoleCallback 0x41092c the way recon/notes/reports/cc_int_2026-12-03.md did for ESBasePlugin (read it first, and recon/program/code/datCC/README.txt). Batch results: ${JSON.stringify(done.map(d => ({ tag: d.tag, summary: d.r && d.r.summary, diff: d.r && d.r.cases_diff, nw: d.r && d.r.cases_not_worked, requests: d.r && d.r.requests })))}. Make the whole function compile; per-case table (switch_cases.py); whole-function try_func.py strict; ordered literal diff against retail; frame size and head locals; the ranking of what holds bytes back. Fill stubs the batches left if calls remain, smallest first. Swap only if the whole function is exact and swap_preflight.py PASSes (the ctor 0x40fe24 waits on this function's vtable: C30).`,
    { label: 'dc_int', phase: 'DatPlugin', schema: CASES, agentType: 'matcher' })
  log(`dc_int: ${it ? it.summary : 'no result'}`)
  return { sk, batches: done, int: it }
}

// ---------- fearPlugin missing bodies chain ----------
async function fcChain() {
  const rs = await parallel(args.fear.map(f => () =>
    agent(rules(f.tag, 60, `only the .inc files in recon/program/code/fearCC/ of your cases, and new files in recon/program/tools_${f.tag}/`) +
      ` TASK: ESBasePlugin::consoleCallback 0x4afd38 (fearPlugin_cc.cpp). Read recon/program/code/fearCC/README.txt and recon/notes/reports/cc_int_2026-12-03.md first (the whole function compiles; these bodies are missing or partial). Your cases: ${f.cases}. Find each one's .inc by name in recon/program/code/fearCC/ and its retail range in recon/notes/fearplug_cases_2026-12-03.csv. Write the full body from retail (retdis.py / gfn.py data/ghidra_export_retail ADDR); a callee with no declaration gets a local declaration marked STAND-IN plus a request. Score with switch_cases.py --frame --regs as the README says; register-only differences are cases_regs_only. Literal text and order exactly retail's (the literal order is first use in source order).`,
      { label: f.tag, phase: 'Fear', schema: CASES, agentType: 'matcher', model: 'sonnet' }).then(r => ({ tag: f.tag, r }))))
  const done = rs.filter(Boolean)
  const it = await agent(rules('fc_int2', 90, 'recon/program/code/fearPlugin_cc.cpp, recon/program/code/fearCC/*, new files in recon/program/tools_fc_int2/') +
    ` TASK: second integration of ESBasePlugin::consoleCallback 0x4afd38. Read recon/notes/reports/cc_int_2026-12-03.md (the first integration, its ranking) and fearCC/README.txt. The missing/partial bodies were just written by: ${JSON.stringify(done.map(d => ({ tag: d.tag, summary: d.r && d.r.summary, exact: d.r && d.r.cases_exact, diff: d.r && d.r.cases_diff, requests: d.r && d.r.requests })))}. Rebuild the whole function; new per-case table; whole-function try_func.py strict; ordered literal diff (recon/program/tools_cc_int/litdiff.py); then begin the register ranking the first integration deferred (BORLAND_QUIRKS C25: retail keeps this/con/id and argc/argv in memory, ours enregisters; rank spellings by how many cases they move, record each tried spelling and its whole-function figure). Swap only if the whole function is exact and swap_preflight.py PASSes.`,
    { label: 'fc_int2', phase: 'Fear', schema: CASES, agentType: 'matcher' })
  log(`fc_int2: ${it ? it.summary : 'no result'}`)
  return { batches: done, int: it }
}

// ---------- PlayerManager ----------
function pmAgent() {
  return agent(rules('pm_rest', 90, 'recon/program/code/PlayerManager.cpp (the draft), new files recon/program/code/PlayerManager_v*.cpp / .h, recon/program/tools_pm_rest/*') +
    ` TASK: the three PlayerManager functions still in the draft: missionStart 0x41cac8 (register rotation, at its stop rule once), chooseTeam 0x41ccc0 (its int count[4]={0} template sits at 0x6b76e0 after the globals: it can only join with the whole file), processEvent 0x41e00c (needs a model of quirk C25 first). Read first: grep -n 'PlayerManager' docs/PROGRESS_LOG.md | tail -20 (the 159th/160th entries: PlayerManager_pa/_pb, the Borland data order: globals, then every function static of the file, then literals), recon/notes/reports/pmleft_2026-12-03.md, docs/BORLAND_QUIRKS.md row C25, and the swapped parts PlayerManager_p*.cpp / _pa / _pb (read only). Deliverables: (1) processEvent: a written model of what C25 does here (which locals Borland keeps in memory and why: address taken, try/catch, pressure) tested by variants, and the best strict try_func figure; (2) missionStart: new spellings beyond the earlier stop rule only if the C25 model suggests one; (3) chooseTeam: exact as a function (try_func), with a note on what a whole-file swap needs. Swap lines only with PREFLIGHT PASS.`,
    { label: 'pm_rest', phase: 'PlayerManager', schema: FN, agentType: 'matcher' })
}

// ---------- big-function wave ----------
function bigWave() {
  return parallel(args.big.map(it => () =>
    agent(`YOUR NAME (AGENT): ${it.name}. CAP: about 70 tool calls. Read ${root}/recon/notes/batch152/brief_common.txt, then ${root}/recon/notes/batch152/brief_area.txt, and follow them with the values below (the 161st run; the briefs hold). In every shell command: cd ${root} && export SS_WORK=work/${it.name} && ... NEVER run tools/check_state, tools/check_full or scripts/swap_bisect.py; edit no existing recon file. If a write into recon/ is refused by a hook, work in work/${it.name} and try again later. ORDER (replaces brief_area item 3): your functions are exactly this list, worked in the order given (large ones first; earlier passes went smallest-first and never reached them): ${it.fns}. Write each as its own part (or as a draft when it cannot be cut), get it as close as strict try_func.py allows, and report the figure per function; a DIFF draft at its stop rule is a result too. PART NAMING (replaces brief_area item 6): your part files are PART1.cpp, PART2.cpp, ... with PART = ${it.part}; no other agent's stem starts with yours. CLASS = ${it.cls}; PREV = ${it.prev}. Your final answer is the structured result: the PASS swaps lines, every new file, the counts, the requests to the lead and the report path.`,
      { label: it.name, phase: 'BigFn', schema: FN, agentType: 'matcher', model: 'sonnet' }).then(r => ({ name: it.name, result: r }))))
}

const dcP = dcChain()
const fcP = fcChain()
const pmP = pmAgent()
const bigP = bigWave()
const [dc, fc, pm, big] = await Promise.all([dcP, fcP, pmP, bigP])
const bigDone = (big || []).filter(Boolean)
log(`big: ${bigDone.length} of ${args.big.length} returned; ${bigDone.reduce((n, r) => n + ((r.result && r.result.swaps) ? r.result.swaps.length : 0), 0)} PASS lines`)
return { dc, fc, pm, big: bigDone }
