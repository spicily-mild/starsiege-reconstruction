# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-18, tenth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state, re-run after the parallel run (23:47): ALL CHECKS PASSED, 245 swap lines in
one relink, identical to retail outside `.reloc`. Both repos are committed, nothing is pushed. Nothing is in progress.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 249 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-19 06:25, 250 swapped files): PASS, identical outside .reloc
- from source: 250 files: 1005115 B = 36.23% of game code, 106343 B = 25.39% of game data from source
- status table: functions: functional 35, lib 701, matching 5523, unstarted 7117
- status table: BYTES matching: 995768 of 2774280 reconstructable (35.893%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 112, same order as retail: 112
<!-- figures:end -->
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a).

**Owner's standing instructions (also in `CLAUDE.md`).** Retail 1.000 is the only target. Small chunks (one result, full check,
commit). High-value targets first (`scripts/next_targets.py`); when the owner asks for cheap work, the list in
`WORK_PACKAGES.md` §4a. Class layouts are decided from retail evidence by the model.
Tribes is the main reference for developer intent (nothing from `tribes/` or `recon/` leaves the machine without the owner).
Fix tools and skills that caused friction before the handoff (handoff skill, step 0).
Guessed names (owner, 2026-11-18): mark them as guesses and log them; no owner question needed.

**What changed this session (tenth)** (details: `PROGRESS_LOG.md`, tenth-session entries; `differences_1999.csv`, 4 new rows).
- Plan reviewed and revised (`WORK_PACKAGES.md` rewritten to the open packages; plan §0a). Backup: `sh tools/backup_repos.sh`
  (git bundles of both repos in `/mnt/c/starsiege_backup`; also a handoff step).
- F1 done: **partial files** (a contiguous run of a 1999 file's functions) swap in; rules in `HARNESS.md`, last section (cut at
  function starts; the run's `_DATA` must end dword-aligned in retail). Status sync fix: the last function of a file whose code
  ended short of a dword was not counted (+125 functions, +33,442 B).
- E1 done: first **Starsiege-only code** in the relink, 36 functions of the `PlayerManager` file (events, three partial files);
  a 1,096 B function with no Tribes counterpart matched apart from one relocation (`PlayerManager_wip.cpp`, not swappable alone).
  Decision: Starsiege-only code is the main line. Quirks C12 (local placement changes register allocation), C13 (`strcmp` inline).
  The 1999 `.cs` scripts explain Starsiege-only code (owner's hint): search them for a function's strings first.
**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin, 51 of 53: quirk C10 (phantom stack space; depends on the code before the function).
- simCoordDB, 38 of 42: both `DimensionList::findIntersections` are another algorithm in 1999 (helper 0x57d484).
- simObjectPersTags: whole, waits on the 1999 `SimLight` layout (retail 352 B, ours 592: 240 B smaller).
- shellOpenPlugin (trap 17), not re-tried.
Recon copies not yet swapped (leads in PROGRESS_LOG): baseShadowRenderImage (an extra 1999 function 0x6615d8, needs the 1999
ts_shadow API), simVolumetric (frames 0x74 larger: probably a 1999 inline), scan (generated lexer).

**Parallel run (2026-11-18 late, 19 agents, 8 min; PROGRESS_LOG last entry).** +12 swap lines (the remaining PlayerManager event
classes as partial files, simGuiCanvas, simPlanet, simSky, simInput): matching 943,332 B = 34.003%. 29 more PlayerManager members
are byte-equal but wait for the whole file (`functional`), including the join (0x41cd88) and leave (0x41d61c) functions.
Reports: `recon/notes/parallel_run_2026-11-18_reports.json`. The method works: use it again for E1b.

**Next (in order).**
0. Clean-up after the parallel run: review the 67 difference rows and 51 guessed names the agents reported; make the header
   changes they could not (`simSky.h` `initialized` at +0xd1, the simGuiCanvas and 0x4203f0 leads) and remove the workarounds;
   merge `PlayerManager_e*.h`/`_pl.h` into `PlayerManagerEvents.h` and the `_w*.cpp` class declarations into one header.
1. E1b (`WORK_PACKAGES.md`): finish the Starsiege `PlayerManager` file whole (0x41b64c-~0x424090; start from the recon partial
   files and `PlayerManager_wip.cpp`), merge it into one `PlayerManager.cpp`, swap it in.
2. Plan §6a brief generator and size-sorted queue for Starsiege-only files (decompile, strings, callers, script hits, Tribes sibling).
3. G1 (`functional` status, checkable rule in WORK_PACKAGES), then B3 back-ports as filler (ts_shadow, baseShadowRenderImage,
   simVolumetric, simPlanet, ...), E2 (quirk L3).
**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** the official patch notes (README_1..3 inside the patches; `WORK_PACKAGES.md` P1): copy them from
an installed patched game, run the patches on a scratch 1.000 install, or give public copies. Commit/push policy (nothing is pushed; `recon/` has no remote; local bundles in `/mnt/c/starsiege_backup` are on the same physical disk; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 936G free.
