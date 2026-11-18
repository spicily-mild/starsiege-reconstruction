# Status (keep this short; update at the end of every task; figures from `python3 -I scripts/status_figures.py`)

**FINDING THAT CHANGES A PREMISE (C2, 2026-11-18).** The Action Pack disc image holds a `Starsiege.exe` built Aug 13 1999 that is
byte-identical to the project's 1.004 exe **except 46 bytes** (the import name `wglGetDefaultProcAddress` renamed to
`glGetTexLevelParameteriv` in two places). So an unpatched build of that date is on hand
(`data/builds/Starsiege_1004_19990813_actionpack.exe`), and the statement in `CLAUDE.md` and `MATCHING_BUILD_PLAN.md` that 1.004
"cannot be matched" because it is community-patched no longer holds for that file. Nothing was changed in the plan or in
`CLAUDE.md`: owner's decision whether this becomes a second target after retail. Evidence: PROGRESS_LOG, C2 entry.

**ESCALATIONS (WORK_PACKAGES rule 4; owner or a stronger model decides; nothing was guessed or changed for them).** Five B2 files
differ from retail only by member offsets, so each needs a 1999 class layout in a shared header (evidence: PROGRESS_LOG, B2 entry):
1. `TS::ShapeInstance` (ts_partInstance, 1 function): retail has **four** byte flags at 0x9c-0x9f where Tribes has three at 0x9c-0x9e
   (retail 0x61deac-0x61deba sets 0x9d, 0x9e, 0x9c to 1; 0x61dcf6 clears 0x9f; `PartInstance::init` 0x620d0f clears 0x9d, 0x9e). Class
   size is equal (264). Question: add one `bool` before `fUseAnimation` in a private copy of `ts_shapeInst.h`? Its name is unknown.
2. `SimTerrain` / `GridRender` (SimPlaceContainer 1 function, simdebris 1 function): retail `SimTerrain` is 1,744 B, compiled 1,748;
   retail reads `visibleDistance` at +0x2dc (compiled +0x2e0) and members at +0x580/+0x584/+0x5b8 (compiled +0x588/+0x58c/+0x5c0).
3. `SimGui::ScrollCtrl` (simGuiComboBox, 1 function): retail 612 B (`push 0x264` at 0x5cd5e8), compiled 644; members at
   +0x254/+0x258/+0x260 (compiled +0x274/+0x278/+0x281). The file also has a shared-string `_DATA`.
4. The class whose members `TedWindow` reads (tedwindow, 6 functions; probably `SimTed`, retail 760 B, compiled size not probed): every
   difference is a member offset 4 lower in retail (lowest: +0x269 against compiled +0x26d); its `_DATA` does not occur whole either.

5. C1 (tool binaries) ended **no-go** under its stop rule: 0 functions of filrstrm, blkstrm, g_pal are found in four tools with the
   calibrated flags, with or without `-DDEBUG`, or with `-v`. The tools are debug-configuration builds (stack frames, stack
   arguments, exception handling, no optimisation; `mpMerger.exe` 0x40ddd8). Question: allow one more calibration with a debug flag
   set (no `-pr`, `-k`, `-x`, `-Od`, `-DDEBUG`)? `scripts/tool_compare.py` is ready for it.

**Handoff (2026-11-18, sixth session; packages A3, B1, B2, C1, C2 done).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
`tools/check_state --full`: ALL CHECKS PASSED (3 min). Figures (`python3 -I scripts/status_figures.py`):
- swaps.txt: 178 active lines + `m_matf.asm` = **179 files in ONE relink, identical outside `.reloc`**; 26 parked (each with its reason).
- from source: 597,467 B = **21.54% of game code**, 62,685 B = 14.97% of game data; all 51 `.reloc` pages fully inside recon files are in retail order.
- status table (synced from the relink): 3,495 functions matching, 562,114 of 2,774,280 B = 20.262%.
- tu_report (all Tribes files that compile; `tables/tu_report.csv` as regenerated in B1, before B2's edits): EXACT 4,025 (686,804 B), CALLS 235, DIFF 270 (149,368 B), UNPLACED 768; 307 of 372 Tribes files compile.
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a for the current order).

**This session (sixth).** A3: the Ghidra retail export now has 13,918 functions (see below). B1: of the 20 Tribes files whose functions
are all exact, **8 are swapped in** (169 -> 177: RVecAlloc, g_surfac, gdmanag, gwDialog, gwtool, inspect, p_edge, ts_light; their zero
or tiny `_DATA` is placed by the delinker from the object's own fixups when the swaps line gives no `_DATA` address), **11 are parked as
shared-string `_DATA`** (F3: `.sae`, `.dtb`, `.bay` strings with no copy of their own in retail) and **simPalette is parked** because one
131-character message string of the Tribes file does not occur in retail (a 1999 text difference; B3 list). B2: **2 more swapped in**
(177 -> 179): simGuiEditCtrl (two 1999 differences found: `typeid(*ctrl).name()` in `inspectControl`, and the clipboard file name
without a folder) and simGuiDelegate (7 tiny functions, found whole); 5 files are escalations (above); simGuiArrayCtrl stays parked.
C1: `scripts/tool_compare.py`; calibration against four tool binaries found nothing (no-go, question 5 above).
C2: installers and discs unpacked into `data/extract/`, 107 distinct exes/dlls in `tables/evidence_builds.csv`, five builds added to
`data/builds` (ATR 1 Jan and Feb 1998, Jul 21 1998, Aug 3 1998 server pack, Action Pack Aug 13 1999); no debug info or source files.
Fifth session (tools `relink_triage.py`, `pe_triage.py`, `status_figures.py`, the skills, trap 19): `PROGRESS_LOG.md`.

**Inputs now on this machine** (all git-ignored): `data/ida/` (IDA function list `Starsiege_sourceAddresses.html`, two `.i64`, v3 `.idc`),
`ghidra/proj/` (1.004 Ghidra project from the old PC, not opened here), `ghidra/proj_retail/` (retail 1.000, analysed here), `ghidra/ss_names.tsv`, `data/archive/` (pre-release disc
archives, ATR 1/2 installers, official patches, vault with Dynamix tool binaries, installed game folder without media), `data/pick/`,
`data/iso/`; listings in `data/archive_lists/`. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it). Neither holds source,
maps, objects or debug info.

**Evidence found so far (PROGRESS_LOG, last entries):** 13 Dynamix tool binaries built with Borland **with assertions on**, 1998-05 to
2000-01 (`TexTable.exe`, vault `Starsiege Tools/ZEDs/bin/*`: mpMerger 1999-02-17, zedLight, zedBuild, zedShape, VT, VMerge, `dBdgfx.dll` ...).
They name 73 `code\*.cpp` files with their assert texts, among them builds of streamio, stringTable, tagDictionary, ts_material,
resManager, persist, bitstream, m_qsort, g_ddraw and the itr* files; dev trees `D:\Phoenix`, `C:\work\ds`. TexTable's 33 classes shared with
retail all have retail's size. No debug-information files anywhere. Not yet compared function by function (no tool for it yet). Table of all 75 distinct exes/dlls on
hand: `tables/evidence_builds.csv` (`scripts/pe_triage.py`).

**Next:** `docs/WORK_PACKAGES.md` (written for a cheaper model: one package at a time, each with a gate and a stop rule). Order:
(A3, B1, B2, C2 done; C1 done with result no-go) D1 faster `check_state` -> D2 hook precision -> D3 placement
checks for shared-string `_DATA`. For a stronger model: larger back-ports (gsdevice, simGuiTextEdit, ...), the pilot on one
Starsiege-only file (plan §0a M5b; candidates: event classes at 0x420fa8-0x422764), the causes of the parked files (quirks O3, L3).
The share copy is complete and verified (1,161 of 1,164 files; 3 IDA working files were locked on the old PC).

**Ghidra retail export: done, A3 done (sixth session).** `data/ghidra_export_retail/` (13,918 functions, **retail addresses**, 3 min to
regenerate with `tools/ghidra_export`; Java 25 installed) covers 12,316 of the 13,376 function-table rows = 92.08%; the other 1,060 are
741 type descriptors, 316 thunks and 3 rows that are not function starts (`python3 -I scripts/export_gaps.py`, `tables/export_gaps.csv`).
Use `scripts/gfn.py data/ghidra_export_retail 0xADDR`; `data/ghidra_export` is the 1.004 one.

**Pending owner questions:** commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is on this one disk).
**Disk:** ~940 GB free.
