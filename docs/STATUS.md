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

**Handoff (2026-11-18, end of the sixth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
All packages of `docs/WORK_PACKAGES.md` meant for the cheaper model are done (A3, B1, B2, C1 with result no-go, C2, D1, D2, D3), each
with its gate output in `PROGRESS_LOG.md` and its own commit. `tools/check_state --full` on the committed state, re-run at handoff: ALL CHECKS PASSED (1m42s).
Figures (`python3 -I scripts/status_figures.py`):
- swaps.txt: 178 active lines + `m_matf.asm` = **179 files in ONE relink, identical outside `.reloc`** (169 at the start of the session); 26 parked, each with its reason.
- from source: 597,467 B = **21.54% of game code**, 62,685 B = 14.97% of game data; all 51 `.reloc` pages fully inside recon files are in retail order.
- status table (synced from the relink): 3,495 functions matching, 562,114 of 2,774,280 B = 20.262%.
- tu_report (`tables/tu_report.csv` as regenerated in B1, before B2's edits): EXACT 4,025 (686,804 B), CALLS 235, DIFF 270 (149,368 B), UNPLACED 768; 307 of 372 Tribes files compile.
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a).

**What changed this session** (details: `PROGRESS_LOG.md`, the eight entries dated sixth session).
- A3: Ghidra retail export `data/ghidra_export_retail/` has 13,918 functions (12,316 of 13,376 table rows = 92.08%; the rest are 741
  type descriptors, 316 thunks, 3 rows that are not function starts: `scripts/export_gaps.py`, `tables/export_gaps.csv`).
- B1: 8 all-exact files swapped in (a zero `_DATA` is placed from the object's fixups when the swaps line gives no address), 12 parked.
- B2: simGuiEditCtrl (two 1999 differences) and simGuiDelegate swapped in; five files need 1999 class layouts (escalations above).
- C1: `scripts/tool_compare.py`; no function of three calibration files is found in the tool binaries (debug-configuration builds).
- C2: everything in `data/archive` examined or accounted for (`RELEASE_BUILDS.md`); `data/extract/`; 15 game builds in `data/builds`;
  `tables/evidence_builds.csv` has 107 distinct exes/dlls; no debug information, no source, map, object or library files.
- D1-D3: `check_state` compiles 4 at a time and skips unchanged files (`rm work/m4/*.key` forces all); the guard hook blocks only
  real writes (`sh scripts/hook_test.sh` must print 10 of 10); `--prep-only` fails shared-string `_DATA` placements (14 of 17 parked).

**In progress:** nothing. `tools/swaps.txt` equals the last commit and `tools/swaps_batch_wip.txt`.

**Next (in order; none of it is for the cheaper model without the owner's answers above).**
1. Owner: answer the five escalation questions and the 1.004 question at the top. Claude's suggestion (not a decision): yes to
   question 1 (one flag byte, clear evidence) and question 5 (one calibration run); both are small and give a clear result.
2. B3 with the answered layouts: ts_partInstance (one flag byte), SimPlaceContainer and simdebris (`SimTerrain`), simGuiComboBox
   (`SimGui::ScrollCtrl`), tedwindow; simPalette (one message text); then gsdevice, simGuiTextEdit, ... (`WORK_PACKAGES.md` B3).
3. E1: pilot on one Starsiege-only file (plan §0a M5b; event classes at 0x420fa8-0x422764; decompiled code in the Ghidra export).
4. E2: why 17 files have no copy of a shared-header string (the code of those files never references it) and what kept
   unreferenced code in the 1999 link (quirks O3, L3).
5. The items of `WORK_PACKAGES.md` §4 (agent definitions, `tables/differences_1999.csv`, handoff-doc overlap).

**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj` (1.004), `ghidra/proj_retail` (retail), listings in `data/archive_lists/`. Old machines: Linux PC
192.168.1.127 (`python3 -m http.server 8000`, owner starts it), Windows PC `\\192.168.1.107\claude` (owner types the password in a
`net use` window opened from WSL; never store it). Neither holds source, maps, objects or debug info.

**Pending owner questions:** the six above; commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is
on this one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 936 GB free.
