# funcdiff_reloc.py (2026-12-06): retail fixups from the .reloc table

Tool: `scripts/funcdiff_reloc.py` (full copy of funcdiff.py; lead replaces funcdiff.py after the gate). Same usage and flags as funcdiff.py.
Change: the range guess (6+ digit hex in 0x400000..0xffff0000 -> "A", both sides) is removed. Retail instructions get fixup kind
false/disp/imm/both from the base relocation entries inside them (`retail_relocs`, decodes only the .reloc blocks of the pages the function
touches; delink.PE would cost 24 ms of 74 ms per call). A constant is an address only under a fixup or a relocation. `--json` retail rows now carry the kind.
Extra rule needed (round 1 regression): `selfrel_pass`, a rel32 fixup inside a misdecoded (data/padding) instruction is paired by mnemonic.

## Gate (round 2; round 1 had 1 regression)
Command: `SS_WORK=work/t190/funcdiff_reloc .venv/bin/python -I scripts/probes/funcdiff_reloc_gate.py` (old = funcdiff.py working tree, with --json).
- Truth 1 (tu_report.csv EXACT, 2,000 picked): 1,991 identical both, 9 old false-DIFF now identical, **0 regressions**.
- Truth 2 (DIFF rows, 327 with object+address): 322 unchanged, 5 up (94.2/83.5/98.7 % etc.), 0 down; all 5 one cause (`mov dword ptr [global], imm32`).
- Truth 3 (`--blind`): SetFillMode (1.0f -> 2.0f), GFXSoftwareDevice::startup (0.5f -> 0.25f), SimMagnet ctor (force 1 -> 2): old IDENTICAL and try_func SAME-SHAPE; new shows the row (50.0, 90.0, 88.9 %). 3 of 3.
- Time, 200 calls: old 15.4 s, new 15.7 s (+1.7 %). Gate PASSED.
Left out (last line of the gate): 24 EXACT/DIFF rows without address/size/object, 2,045 EXACT rows not picked, 0 DIFF beyond N.

## Findings
1. Old funcdiff showed a false difference for `mov dword ptr [global], imm32` (compiled: disp fixup, imm kept; retail: both -> "A"): 9 of 2,000 EXACT rows read 94.7-99.8 % (e.g. SimManager::preLoad 97.1, ITRLighting::getCheckVal 96.3), 5 of 327 DIFF rows read low. Shows with: `funcdiff.py work/m4/itrlighting.obj '@ITRLighting@getCheckVal$xqqrv' 0x5fc374 209` vs the new one.
2. The blind spot is real: try_func.py printed SAME-SHAPE for all three float-constant drafts (`scripts/try_func.py work/t190/funcdiff_reloc/blind/a/code/gOGLFn.cpp SetFillMode 0x631058`, objects in work/t190/funcdiff_reloc/tf/).
3. Verdict flips identical -> different (`--flips`, log work/t190/funcdiff_reloc/flips.log): **none**. (a) twins SAME-SHAPE and source twin: 13 rows, 12 compared, 12 unchanged, 1 no symbol (0x4c4fb0 HostilitiesChangedEvent::unpack). (b) draft_same_shape with .cpp: 155 rows, 142 compared, 142 unchanged, 9 no object (Turret x4, Herc::initialize, HudMapView x4: compile error or file missing), 4 no symbol mapping (0x457518, 0x457570, 0x4f0aac, 0x4f9ee0). (c) functional at -S: 93 rows, 71 compared, 71 unchanged, 16 no name in function_names_retail.csv, 6 no symbol mapping. Skipped rows listed as SKIP lines in the log. "Unchanged" = same similarity and identical-verdict old vs new.
4. polyBSPClip `@PolyBSPClip@intersect` (0x602150): data/padding before the code after `ret 4` decodes out of step; a rel32 call lands inside `add eax, imm32`. Needs selfrel_pass; other tools reading --json rows see that row as different.

## Friction
- tu_report.py writes tables/tu_report.csv when run, so funcdiff without RETAIL_ADDR is unsafe in a sweep (I never ran it).
- No address-to-mangled-symbol table: the flips mode builds the mangled prefix from function_names_retail.csv names (misses odd names, 29 rows).
- Gate timing is noisy when other builders run; the first timing run read +17 %.
