# Status (keep this short; update at the end of every task; figures from `python3 -I scripts/status_figures.py`)

**OWNER'S DECISION (2026-11-18, seventh session): retail 1.000 is the only target.** Every other build (1.003, 1.004, the
unpatched Action Pack exe of Aug 13 1999, demos, pre-releases, tools) is reference only. Recorded in `CLAUDE.md`, plan §0.1 (M8 not
planned), the matcher agent and the backport skill; `scripts/func_summary.py` now reads the retail exe; retail RTTI sizes are
committed as `tables/rtti_classes_retail.csv`. Owner also said: continue in small chunks.

**ESCALATIONS (WORK_PACKAGES rule 4; owner or a stronger model decides; nothing was guessed or changed for them).** Five B2 files
differ from retail only by member offsets, so each needs a 1999 class layout in a shared header (evidence: PROGRESS_LOG, B2 entry):
1. ~~`TS::ShapeInstance`~~ **resolved (seventh session)**: one `bool unk_9c` before `fUseAnimation`; ts_partInstance swapped in.
2. ~~`SimTerrain`~~ **resolved (seventh session)**: RenderImage without myTerrain/terrainFile, `SimSky *sky` at +0x69c; simdebris swapped.
3. `SimGui::ScrollCtrl` (simGuiComboBox, 1 function): retail 612 B (`push 0x264` at 0x5cd5e8), compiled 644; members at
   +0x254/+0x258/+0x260 (compiled +0x274/+0x278/+0x281). The file also has a shared-string `_DATA`.
4. The class whose members `TedWindow` reads (tedwindow, 6 functions; probably `SimTed`, retail 760 B, compiled size not probed): every
   difference is a member offset 4 lower in retail (lowest: +0x269 against compiled +0x26d); its `_DATA` does not occur whole either.

5. ~~C1 calibration~~ **resolved (seventh session, owner said yes)**: the tools were built with the Tribes makefile's debug flags
   plus `-r-` (`DEBUG_FLAGS` in `scripts/tool_compare.py`); blkstrm 17 of 21 functions found whole in VT.EXE. PROGRESS_LOG C1b.

**Handoff (2026-11-18, end of the sixth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
All packages of `docs/WORK_PACKAGES.md` meant for the cheaper model are done (A3, B1, B2, C1 with result no-go, C2, D1, D2, D3), each
with its gate output in `PROGRESS_LOG.md` and its own commit. `tools/check_state --full` on the committed state, re-run in the seventh session after ts_partInstance: ALL CHECKS PASSED, 180 files.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 185 active, 29 parked | swaps_batch_wip.txt: 185 active, 29 parked
- last relink (2026-11-18 16:16, 186 swapped files): PASS, identical outside .reloc
- from source: 186 files: 697893 B = 25.15% of game code, 67229 B = 16.05% of game data from source
- status table: functions: lib 701, matching 3901, unstarted 8774
- status table: BYTES matching: 661458 of 2774280 reconstructable (23.843%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 68, same order as retail: 68
<!-- figures:end -->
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

**Next (in order). Owner, seventh session: high-value targets first (most exact bytes, fewest differing functions).**
0. High-value queue (`scripts/next_targets.py` prints the ranking): simContainer (5 to fix), simCoordDB (4,
   1999 findIntersections rewrite); then the near misses: simTerrain (61 of 62, calcIntensity), MissionEditor (69 of 71), toolPlugin (C10).
1. Escalations 2-4 (layouts): decide from retail evidence (a stronger model may; owner need not), using the tools (item 3) where they help.
2. B3 with the answered layouts: SimPlaceContainer and simdebris (`SimTerrain`), simGuiComboBox
   (`SimGui::ScrollCtrl`), tedwindow; simPalette (one message text); then gsdevice, simGuiTextEdit, ... (`WORK_PACKAGES.md` B3).
3. Tool binaries: indexed (`tables/tool_index.csv`): core, graphics and interior files only, no terrain/GUI/editor code, so no
   help for escalations 3-4; a reference for persist and the itr* back-ports. E2 (shared-string `_DATA`) now blocks 12 files
   whose code is exact (about 30 KB, `scripts/next_targets.py`): the most valuable open question.
4. E1: pilot on one Starsiege-only file (plan §0a M5b; event classes at 0x420fa8-0x422764; decompiled code in the Ghidra export).
5. E2: why 17 files have no copy of a shared-header string (the code of those files never references it) and what kept
   unreferenced code in the 1999 link (quirks O3, L3).
6. The items of `WORK_PACKAGES.md` §4 (agent definitions, `tables/differences_1999.csv`, handoff-doc overlap).

**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj` (1.004), `ghidra/proj_retail` (retail), listings in `data/archive_lists/`. Old machines: Linux PC
192.168.1.127 (`python3 -m http.server 8000`, owner starts it), Windows PC `\\192.168.1.107\claude` (owner types the password in a
`net use` window opened from WSL; never store it). Neither holds source, maps, objects or debug info.

**Pending owner questions:** escalations 2-4 above (layouts; a stronger model may decide them); commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is
on this one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 936 GB free.
