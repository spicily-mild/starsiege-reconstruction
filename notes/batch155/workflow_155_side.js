export const meta = {
  name: 'starsiege-155-side',
  description: '155th side: exchange intake, Glide gap backport, ESMain::start/main.cpp, simVolumetric + its blind gap; no relink checks, PASS lines to the lead',
  phases: [
    { title: 'Side', detail: '4 independent agents' },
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
const base = (name) => `YOUR NAME: ${name}. Work in ${root}; in every shell command: cd ${root} && export SS_WORK=work/${name} && ... NEVER run tools/check_state, tools/check_full or scripts/swap_bisect.py (another chain runs the relink). Edit nothing in recon/include (requests instead, local stand-in/cast meanwhile) and no file that has a line in tools/swaps.txt; never touch recon/program/code/fearPlugin_cc.cpp, fearCC/, joinDelegate_*, vehCustController_*. Every name/signature starts with python3 -I scripts/sources.py WORD; before an engine function scripts/probes/msvc1999_check.py. Stop rule: two rounds of variants that do not move the first difference. Exact functions go into NEW part files; before returning a line run scripts/swap_preflight.py SRC ADDR [DATA] with SS_SWAPS=work/${name}/swaps.txt (a copy of tools/swaps.txt); return only PREFLIGHT PASS lines. CAP about 60 tool calls. Report ${root}/recon/notes/reports/${name}_${D}.md (rows address | name | VERDICT | note, plus a records block as earlier reports).`
const items = [
  ['x1_155', `Use the skill inbox-intake. READ AND RECORD ONLY: the unread drops listed by python3 -I scripts/session_start.py --quick (exchange section: scripting 1 EXCHANGE_NOTES.md, archive 1 EXCHANGE_NOTES.md, lab 3 SCRIPT_FACTS_FROM_RECON.md, EXCHANGE_NOTES.md, TOOL_INDEX.md) and our open requests R-015, R-050, R-047, R-054, R-056, R-058: what is new, what answers a request, what changes a name or a table of ours. Update docs/EXCHANGE_REQUESTS.md / docs/EXCHANGE_NOTES.md / tables as the skill says, mark read. Do not write into the other projects' folders (guard hook) except our own export as the skill says. No recon/ edits. swaps stays empty.`, 'general-purpose'],
  ['bp_glide', `Use the skill backport. BLIND range 0x62976c-0x62ad0c (3164 B, 4 functions, after class Surface+Glide::Surface, before glidein.cpp; work_coverage.py). Find which Tribes file it is (tribes/ gfx glide files: glidesfc.cpp, glidetx.cpp; an untracked Tribes copy may exist in recon: git -C recon status --short | grep -i glide), its strings (blockmap.py 0x62976c 0x62ad0c) and neighbours (grep -i glide tools/swaps.txt). Back-port the functions of that range into NEW part files (named <tribesfile>_bp1.cpp ...), strict try_func.py each.`, 'matcher'],
  ['bp_main', `Use the skill backport. Tribes main.cpp is CUT SHORT (1 named of 37). ESMain::start 0x4019c4 is drafted in recon esMain.cpp at -S 97.9% (spill slot; literals end mid-dword, so not swappable as is; PROGRESS_LOG wf_bp 2026-12-03, grep esMain). (1) take the spill slot with C34 forms (a value used again later stays on the stack) and scripts/cpp_permuter.py, strict try_func.py; (2) find where the literal block of the file can be cut on a dword (obj_data.py vs retdata.py), or which neighbouring functions of the main-program file (0x401000-0x403180, and the not-class-run block 0x403180-0x404460 of plugin inline dtors and type descriptors) must join the part so the data ends on a dword; (3) work the other unstarted functions of that file in address order. Do not edit esMain.cpp if it has a swaps line: copy to esMain_bp1.cpp etc.`, 'matcher'],
  ['bp_volum', `Use the skill backport. simVolumetric (Tribes simVolumetric.cpp; the last open Tribes file, STATUS Next 2) and the BLIND range just before it 0x65cfa4-0x65f690 (3260 B, 2 functions, one in blockers.csv; after class DisplayOptionsDlg). Read recon/notes/reports/wf_volum_${D}.md first (what failed and why), and the blockers.csv rows. Decide whether the BLIND range belongs to simVolumetric's file or DisplayOptionsDlg's (file_bounds.py, strings). Then the functions the report left, new parts simVolumetric_bp1.cpp ...`, 'matcher'],
]
phase('Side')
const res = await parallel(items.map(([n, t, ty]) => () =>
  agent(base(n) + ' TASK: ' + t, { label: n, phase: 'Side', schema: R, agentType: ty, model: ty === 'matcher' ? 'sonnet' : undefined }).then(r => ({ name: n, r }))))
const done = res.filter(Boolean)
const lines = done.flatMap(d => (d.r && d.r.swaps) || [])
phase('Verify')
let ver = null
if (lines.length) {
  ver = await agent(`YOUR NAME: ver155s. Work in ${root} (export SS_WORK=work/ver155s). READ-ONLY. Adversarially re-check each claimed swaps line with scripts/swap_preflight.py against a fresh copy of tools/swaps.txt (SS_SWAPS=work/ver155s/swaps.txt) and strict try_func.py per function; default NOT CONFIRMED. Do not run check_state. Lines: ${JSON.stringify(lines)}. Claims: ${JSON.stringify(done)}. Report ${root}/recon/notes/reports/ver155s_${D}.md.`,
    { label: 'ver155s', phase: 'Verify', schema: R, agentType: 'verifier' })
} else log('no swaps lines claimed; verify skipped')
return { side: done, verify: ver }
