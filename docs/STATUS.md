# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Eleventh session (2026-11-19):** E1b `PlayerManager_wpma.cpp` (12 more functional members; PROGRESS_LOG); `--full` PASSED.
**Handoff (2026-11-19, end of the tenth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state at handoff: ALL CHECKS PASSED, 250 swap lines in one
relink, identical to retail outside `.reloc`. Both repos committed, nothing pushed; bundles in `/mnt/c/starsiege_backup`. Nothing in progress.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 249 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-19 06:28, 250 swapped files): PASS, identical outside .reloc
- from source: 250 files: 1005115 B = 36.23% of game code, 106343 B = 25.39% of game data from source
- status table: functions: functional 35, lib 701, matching 5523, unstarted 7117
- status table: BYTES matching: 995768 of 2774280 reconstructable (35.893%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 112, same order as retail: 112
<!-- figures:end -->
Milestones: M0, M2, M4 met; M5 in progress; **M5b (Starsiege-only pilot) met** (E1, PROGRESS_LOG).

**Owner's standing instructions (also in `CLAUDE.md`).** Retail 1.000 is the only target; 1.004 work is paused until 1.000 is
complete. Small chunks (one result, full check, commit). High-value targets first (`scripts/next_targets.py`); when the owner asks
for cheap work, the list in `WORK_PACKAGES.md` §4a. Layouts from retail evidence; guessed names marked and logged. Tribes is the
main reference for intent (nothing from `tribes/` or `recon/` leaves the machine). Multi-agent runs only on the owner's opt-in
(skill `parallel-run`); the owner's account has a usage limit that stopped one run.

**This session (tenth; details: `PROGRESS_LOG.md`, entries dated 2026-11-18/19).** Matching 832,430 -> 995,768 B (30.0% -> 35.9%).
Plan reviewed (WORK_PACKAGES rewritten); partial files (F1); the Starsiege-only pilot (E1, 38 PlayerManager event functions
first); a 19-agent run (+12 files); then solo: ts_shadow, baseShadowRenderImage, simGame, simWorld, simInputPlugin, simSky,
simPlanet, simGuiCanvas, simInput, gwBase, LS_Math, simInputDevice and others. 35 PlayerManager members are `functional`
(byte-equal, waiting for the whole file). New tools: parallel_wrap, variant_sim, blockmap, retail_tables, class_history,
split_verified, diff_1004; fixes to funcdiff (fixup operands), xref (callers), port_file. Quirks C12-C16.

**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin (quirk C10), simCoordDB (`DimensionList::findIntersections` another algorithm, helper 0x57d484),
  simObjectPersTags (1999 `SimLight` 352 B), shellOpenPlugin (trap 17), PlayerManager_wip (functional, waits for the whole file).

**Next (in order).**
1. E1b: the whole Starsiege `PlayerManager` file (`WORK_PACKAGES.md` E1b; map `docs/E1B_PLAYERMANAGER_MAP.md`). Eleventh session:
   0x41b64c-0x41bec4 done in `PlayerManager_wpma.cpp` (12 functional, `setMapViewOffset` 0x41b9e8 at 99.5% -S). Open: 0x41c2f8,
   0x41cac8 (91%), 0x41ccc0, 0x41d9c0, 0x41dcdc, `processEvent` 0x41e00c (6.6 KB), 0x41fa10 (2 KB), 0x420778, 0x4209e4, 0x420a18,
   0x4214d8, 0x421608; the static initializer; then merge the partial and member files into one PlayerManager.cpp/.h.
2. simVolumetric (35/40: the five functions with a `BitSet16` by value have a 0x74 phantom frame in retail; PROGRESS_LOG).
3. `scripts/next_targets.py` top: simCoordDB, tedwindow (`SimTed` layout), scan, simTed (71/136), gOGLTx (needs OpenGL 1.1 declarations).
4. Review the 51 names and 67 difference rows the parallel run recorded unreviewed; merge `PlayerManager_e*.h` into one header.
5. Cheap list (§4a) when asked: e.g. the ~780 rows `blockmap.py` marks `MORE STARTS?`.
6. Patch notes (P1) once the owner provides the README text.

**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** (1) the official patch notes (README_1..3 inside the patches; `WORK_PACKAGES.md` P1): copy them from
an installed patched game, run the patches on a scratch 1.000 install, or give public copies. (2) Commit/push policy (nothing is pushed; `recon/` has no remote; local bundles in `/mnt/c/starsiege_backup` are on the same physical disk; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 935G free.
