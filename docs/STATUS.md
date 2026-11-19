# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-19, end of the twelfth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state: ALL CHECKS PASSED, 250 swap lines, identical to retail
outside `.reloc` (log `work/check_full.log`). Both repos committed, nothing pushed; bundles in `/mnt/c/starsiege_backup`. Nothing
in progress (no uncommitted swaps line, no parked experiment).
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 258 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-19 10:12, 259 swapped files): PASS, identical outside .reloc
- from source: 259 files: 1088254 B = 39.22% of game code, 132047 B = 31.53% of game data from source
- status table: functions: functional 59, lib 701, matching 5836, unstarted 6780
- status table: BYTES matching: 1072472 of 2774280 reconstructable (38.658%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 127, same order as retail: 126
<!-- figures:end -->
Milestones: M0, M2, M4 met; M5 in progress; **M5b (Starsiege-only pilot) met** (E1, PROGRESS_LOG).

**Owner's standing instructions (also in `CLAUDE.md`).** Retail 1.000 is the only target; 1.004 work is paused until 1.000 is
complete. Small chunks (one result, full check, commit). High-value targets first (`scripts/next_targets.py`); when the owner asks
for cheap work, the list in `WORK_PACKAGES.md` §4a. Layouts from retail evidence; guessed names marked and logged. Tribes is the
main reference for intent (nothing from `tribes/` or `recon/` leaves the machine). Multi-agent runs only on the owner's opt-in
(skill `parallel-run`); the owner's account has a usage limit that stopped one run.

**This session (twelfth; details: `PROGRESS_LOG.md`, "twelfth session" (1) and (2)).** E1b: processEvent written whole, then the
whole file merged into `recon/program/code/PlayerManager.cpp` + `recon/include/PlayerManager.h` (133 functions, 131 EXACT/CALLS,
`_DATA` whole at 0x6b764c; onPlayerKilled became byte-equal). The swap is blocked by two functions: **processEvent 0x41e00c**
(funcdiff -S 97.1% after the `ebp` fix to -S; register allocation only) and **missionStart 0x41cac8** (raw 95.3%; slots fixed with
`char buf[10]`; one register rotation in an inline SimEvent ctor). The member/partial files stay as they were (the 11 event
partial files are still the swapped ones). Official patches decoded with the new `scripts/rtpatch.py`: patch notes in
`data/patches/readmes/`, reference build `data/builds/Starsiege_1002_patch.exe`; official 1.004 = the Action Pack exe.

**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin (quirk C10), simCoordDB (`DimensionList::findIntersections` another algorithm, helper 0x57d484),
  simObjectPersTags (1999 `SimLight` 352 B), shellOpenPlugin (trap 17), PlayerManager_wip (functional, waits for the whole file).

**Next (in order).**
1. E1b (thirteenth session: the rule behind it is quirk C25, a ~30-candidate register cap ranked by weighted uses; probes
   and the next test in PROGRESS_LOG "thirteenth session"), in the main thread: processEvent's register allocation in `PlayerManager.cpp` (what was probed:
   the function's header comment in `PlayerManager_wpmp.cpp` and PROGRESS_LOG "twelfth session"; measure with
   `.venv/bin/python -I scripts/funcdiff.py work/m4/PlayerManager.obj processEvent 0x41e00c 6660 -S`), and missionStart's
   rotation. Build with `port_file.py PlayerManager`. When both are exact: trial swap (`SS_SWAPS` copy with
   `recon/program/code/PlayerManager.cpp 41b64c 6b764c`, the p1..p3/e1..e7/pl lines commented), `scripts/find_pins.py
   PlayerManager`, then `--full`. This moves the headline by about 36 KB.
2. P1 DONE (thirteenth session, Sonnet agent): `tables/patch_notes.csv`, 51 notes, 35 with retail leads; step 3 (functions changed
   per patch) open: the rebuilt 1.002 exe needs pairing as in `scripts/diff_1004.py`.
3. simVolumetric (35/40: the five `BitSet16`-by-value functions have a 0x74 phantom frame in retail; PROGRESS_LOG).
4. `scripts/next_targets.py` top: simCoordDB, tedwindow (`SimTed` layout), scan, simTed (71/136), gOGLTx.
5. Review the 51 names and 67 difference rows the parallel run recorded unreviewed.
6. Cheap list (WORK_PACKAGES §4a) when asked.

**Where things are** (all git-ignored): `data/builds` (16 game builds incl. the rebuilt 1.002), `data/patches` (official patches, readmes, rebuilt exes in `out/`), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** (1) Commit/push policy (nothing is pushed; `recon/` has no remote; local bundles in `/mnt/c/starsiege_backup` are on the same physical disk; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 935G free.
