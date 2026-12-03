export const meta = {
  name: 'starsiege-155-side2',
  description: '155th side 2: second-tier integration scout, blind leftovers in swapped files (netCSDelegate, dlgIRCChat, snowfall), Box3F copy-temp register study; no relink checks',
  phases: [
    { title: 'Side2', detail: '3 independent agents' },
    { title: 'Verify', detail: 'preflight re-check of every claimed line' },
  ],
}
const root = '/home/olli/claude/transfer/linux_kit/starsiege'
const D = '2026-12-03'
const R = {
  type: 'object',
  properties: {
    exact: { type: 'array', items: { type: 'string' } },
    regs_only: { type: 'array', items: { type: 'string' } },
    diff: { type: 'array', items: { type: 'string' } },
    not_worked: { type: 'array', items: { type: 'string' } },
    requests: { type: 'array', items: { type: 'string' } },
    swaps: { type: 'array', items: { type: 'string' }, description: 'lines with PREFLIGHT PASS only' },
    files_changed: { type: 'array', items: { type: 'string' } },
    report: { type: 'string' },
    summary: { type: 'string' },
  },
  required: ['exact', 'diff', 'not_worked', 'requests', 'swaps', 'report', 'summary'],
}
const base = (name) => `YOUR NAME: ${name}. Work in ${root}; in every shell command: cd ${root} && export SS_WORK=work/${name} && ... NEVER run tools/check_state, tools/check_full or scripts/swap_bisect.py (another chain runs the relink). Edit nothing in recon/include (requests instead) and no file that has a line in tools/swaps.txt; never touch fearPlugin_cc.cpp, fearCC/, joinDelegate_*, vehCustController_*, simVolumetric_*, glidetx_*, esMain*. Every name/signature starts with python3 -I scripts/sources.py WORD. Stop rule: two rounds of variants that do not move the first difference. Exact functions go into NEW part files; before returning a line run scripts/swap_preflight.py SRC ADDR [DATA] with SS_SWAPS=work/${name}/swaps.txt (a copy of tools/swaps.txt); return only PREFLIGHT PASS lines. CAP about 60 tool calls. Report ${root}/recon/notes/reports/${name}_${D}.md.`
const items = [
  ['st_int', `Use the skill starsiege-only. SECOND TIER INTEGRATION: .venv/bin/python -I scripts/second_tier.py (table tables/second_tier.csv) lists 143 function-exact recon functions (36,939 B) NOT in the relink, plus 15 twins. Rank them by bytes; for the largest, find why each is out (placement: literals not ending on a dword, neighbours of the same file not exact, owner overlap, unresolved externals: swap_preflight.py says which) and make every cut that passes: a NEW part file holding the exact function(s) copied from the draft (scripts/part_move.py only if its draft has no swaps line), preflight PASS. Group functions whose blocker is the same (one neighbour, one data range) and say which single function would free the most bytes. Skip the files named in the exclusions.`, 'matcher'],
  ['bl_left', `Use the skill backport (Tribes file) or starsiege-only (no Tribes file). BLIND leftovers inside the named ranges of swapped files (scripts/work_coverage.py BLIND list): 0x66bea0-0x66dac4 netCSDelegate (1476 B, 1 fn, in blockers.csv), 0x52b71c-0x52c41c dlgIRCChat (1376 B, 1 fn, blocker), 0x54b440-0x54c618 snowfall (1212 B, 3 fn, 2 blockers) and 0x54c618-0x54c724 (268 B, 4 fn after snowfall), 0x66dac4-0x66dda0 (620 B, 8 fn after netCSDelegate). Read the blockers.csv rows and the reports they name first; Tribes netCSDelegate/snowfall exist (tribes/). Work largest first, NEW parts named <file>_bl1.cpp ...`, 'matcher'],
  ['box3f', `RESEARCH + ONE FIX. Two functions in recon/program/code/esMain_bp1.cpp (the bp_main agent's draft; read recon/notes/reports/bp_main_${D}.md) are at the stop rule on ONE difference: a Box3F copy uses temp register edx where retail uses ecx (ESMain::start 0x4019c4) / eax (setupServerManager 0x402004). Do not edit esMain_bp1.cpp: copy to work/box3f/. Find how Box3F (and Point3F) copy/assignment is declared in the 1999 headers: Tribes m_box.h/m_point.h (tribes/), the June 1999 debug build (scripts/probes/msvc1999_check.py type PDB Box3F), recon/include copies, and which matched functions elsewhere copy a Box3F with which register (grep matched recon code for Box3F copies and compare objdis with retdis). Try: compiler-generated vs user operator=, a copy constructor in the class, by-value parameter, struct copy through a reference, member-wise. Strict .venv/bin/python -I scripts/try_func.py on each. If one closes both: write esMain_bx1.cpp (new part(s)) and preflight; the bp_main report says start's data 0x6b4870 ends mid-dword and that netStats_p1..p6 own the rest of the file: report what the cut needs. A header difference goes to requests.`, 'matcher'],
]
phase('Side2')
const res = await parallel(items.map(([n, t, ty]) => () =>
  agent(base(n) + ' TASK: ' + t, { label: n, phase: 'Side2', schema: R, agentType: ty, model: 'sonnet' }).then(r => ({ name: n, r }))))
const done = res.filter(Boolean)
const lines = done.flatMap(d => (d.r && d.r.swaps) || [])
phase('Verify')
let ver = null
if (lines.length) {
  ver = await agent(`YOUR NAME: ver155t. Work in ${root} (export SS_WORK=work/ver155t). READ-ONLY. Adversarially re-check each claimed swaps line with scripts/swap_preflight.py against a fresh copy of tools/swaps.txt (SS_SWAPS=work/ver155t/swaps.txt) and strict try_func.py per function; default NOT CONFIRMED. Do not run check_state. Lines: ${JSON.stringify(lines)}. Claims: ${JSON.stringify(done)}.`,
    { label: 'ver155t', phase: 'Verify', schema: R, agentType: 'verifier' })
} else log('no swaps lines claimed; verify skipped')
return { side2: done, verify: ver }
