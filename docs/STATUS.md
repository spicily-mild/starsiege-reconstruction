# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-19, twelfth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state at handoff: ALL CHECKS PASSED, 250 swap lines in one
relink, identical to retail outside `.reloc` (log `work/check_full.log`). Both repos committed, nothing pushed; bundles in
`/mnt/c/starsiege_backup`. Nothing in progress (no uncommitted swaps line, no parked experiment).
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 249 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-19 08:41, 250 swapped files): PASS, identical outside .reloc
- from source: 250 files: 1005115 B = 36.23% of game code, 106343 B = 25.39% of game data from source
- status table: functions: functional 59, lib 701, matching 5523, unstarted 7093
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

**This session (twelfth; details: `PROGRESS_LOG.md`, "twelfth session").** Solo, E1b. `processEvent` 0x41e00c written whole
(`PlayerManager_wpmp.cpp`, all 36 cases): funcdiff -S 93.7% on the first build, 95.3% now; the 26 hunks left are register
allocation only (which locals get edi/ebp), with the probes tried listed in PROGRESS_LOG. Not functional yet; nothing swapped.
Then the merge: `PlayerManager.cpp`/`PlayerManager.h` whole, 131 of 133 functions EXACT/CALLS, `_DATA` whole; the swap is blocked
by processEvent and missionStart (now 95.3% raw, slots fixed, one register rotation left). The official patches are decoded
(`scripts/rtpatch.py`): patch notes in `data/patches/readmes/`, a new reference build `Starsiege_1002_patch.exe`, official 1.004 =
the Action Pack exe (PROGRESS_LOG, "twelfth session (2)"). (Eleventh session: every other member of the file functional, `PlayerManager_wpma..wpmh`; PROGRESS_LOG.)

**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin (quirk C10), simCoordDB (`DimensionList::findIntersections` another algorithm, helper 0x57d484),
  simObjectPersTags (1999 `SimLight` 352 B), shellOpenPlugin (trap 17), PlayerManager_wip (functional, waits for the whole file).

**Next (in order).**
1. E1b: either finish processEvent's register allocation (`PlayerManager_wpmp.cpp` header: what was tried) or go on to the
   merge with it as it is: one `PlayerManager.cpp` + header from the partial and member files (merge checklist in
   `docs/E1B_PLAYERMANAGER_MAP.md`: layouts, globals in `_DATA` order, name clashes), compiled whole so the compiler makes the
   5.9 KB after 0x422974; then `port_file.py PlayerManager --apply` and `--full`. The merged file may change the allocation
   again (other functions' inline expansions do not, but the class and headers do). This is what moves the headline (about 36 KB).
2. simVolumetric (35/40: the five functions with a `BitSet16` by value have a 0x74 phantom frame in retail; PROGRESS_LOG).
3. `scripts/next_targets.py` top: simCoordDB, tedwindow (`SimTed` layout), scan, simTed (71/136), gOGLTx (needs OpenGL 1.1 declarations).
4. Review the 51 names and 67 difference rows the parallel run recorded unreviewed; merge `PlayerManager_e*.h` into one header.
5. Cheap list (§4a) when asked: e.g. the ~780 rows `blockmap.py` marks `MORE STARTS?`.
6. Patch notes (P1): the text is recovered (`data/patches/readmes/`); fill `tables/patch_notes.csv` (cheap work).

**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** (1) Commit/push policy (nothing is pushed; `recon/` has no remote; local bundles in `/mnt/c/starsiege_backup` are on the same physical disk; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 935G free.
