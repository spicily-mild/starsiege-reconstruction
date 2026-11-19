# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-18, end of the ninth session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state, re-run at handoff: ALL CHECKS PASSED, 223 files in
one relink, identical to retail outside `.reloc`. Both repos are committed, nothing is pushed. Nothing is in progress.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 223 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-18 21:22, 224 swapped files): PASS, identical outside .reloc
- from source: 224 files: 873983 B = 31.50% of game code, 89677 B = 21.41% of game data from source
- status table: functions: lib 701, matching 4893, unstarted 7782
- status table: BYTES matching: 866048 of 2774280 reconstructable (31.217%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 90, same order as retail: 90
<!-- figures:end -->
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a).

**Owner's standing instructions (also in `CLAUDE.md`).** Retail 1.000 is the only target. Small chunks (one result, full check,
commit). High-value targets first (`scripts/next_targets.py`). Class layouts are decided from retail evidence by the model.
Tribes is the main reference for developer intent (nothing from `tribes/` or `recon/` leaves the machine without the owner).
Fix tools and skills that caused friction before the handoff (handoff skill, step 0).
Guessed names (owner, 2026-11-18): mark them as guesses and log them; no owner question needed.

**What changed this session** (details: `PROGRESS_LOG.md`, ninth-session entries; `tables/differences_1999.csv`, 17 new rows).
- 15 files swapped in (208 -> 223; 28.57% -> 31.50% of game code). Layouts from retail: `SimGui::ScrollCtrl` 612 B (no thumb/
  line/page floats; private `simGuiScrollCtrl.h`), `SimStarField` +1 float. Then simGuiPersTags, simGuiComboBox, BayesChance,
  simCollideable, itrmetrics, simStarField (1999 init split in three), SSSimObjectPersTags, SimGuiTextFormat (`<y#>` code),
  simGuiTextEdit (paste filter), simGuiTSCtrl (1999 inline `TS::Camera` ctor), simCollisionImages, itrrender, simGuiPlugin,
  gfxPlugin (1999 console command/variable lists), simContainer (sets/clears the 0x6ed60e flag: confirms `isContainerRender`'s role).
- Quirk C11 (dead `jmp` after an if-branch whose switch declares locals without braces). Data/BSS placement: a vtable-only file
  takes the next file's data address; a BSS global only others use takes `_BSS=HEX` on its swaps line (new token form).
- Tools: `retdata.py` (new), `retdis.py` named in the skill, KEY=HEX tokens in check_state/swap_bisect/port_file/reloc_pages.
  `check_state --full` about 105 s -> 45 s (library placement cached in `work/cache/`; the rest is Python disassembly in the
  delinker, not Wine or RAM: WSL settings need no change). Caching the delinked library parts could halve it again (not done).

**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin, 51 of 53: quirk C10 (phantom stack space; depends on the code before the function).
- simCoordDB, 38 of 42: both `DimensionList::findIntersections` are another algorithm in 1999 (helper 0x57d484).
- simObjectPersTags: whole, waits on the 1999 `SimLight` layout (retail 352 B, ours 592: 240 B smaller).
- shellOpenPlugin (trap 17), not re-tried.
Recon copies not yet swapped (leads in PROGRESS_LOG): baseShadowRenderImage (an extra 1999 function 0x6615d8, needs the 1999
ts_shadow API), simVolumetric (frames 0x74 larger: probably a 1999 inline), scan (generated lexer).

**Next (in order).**
1. E1, the pilot on a Starsiege-only file (plan §0a M5b): about 53% of the code has no Tribes file and nothing of it has been
   tried. The owner's aim (the lost Starsiege-only files) makes this the most important open item.
2. ts_shadow (5 to fix), then baseShadowRenderImage (its extra 1999 function).
3. The top of `next_targets.py`: simVolumetric, simPlanet (6), fxRenderImage (1), simTelnetPlugin (1), simGuiTextList (1).
4. simGuiScrollCtrl.cpp (the 1999 int thumb code; layout done); the `SimLight` layout (unlocks simObjectPersTags).
5. tedwindow's layout (`SimTed`, retail 760 B, offsets 4 lower); simCoordDB's 1999 `findIntersections`.
6. The earlier 1999 differences (prose in `HANDOFF_MATCHING.md` §6) into `tables/differences_1999.csv`.

**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 936G free.
