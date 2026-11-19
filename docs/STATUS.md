# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Ninth session (2026-11-18), in progress.** 1999 `SimGui::ScrollCtrl` layout decided (612 B, PROGRESS_LOG ninth session);
simGuiPersTags swapped in (209 files, `--full` ALL CHECKS PASSED). Previous: **handoff of the eighth session.** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state, re-run at handoff: ALL CHECKS PASSED, 208 files in
one relink, identical to retail outside `.reloc`.
Both repos are committed, nothing is pushed. Nothing is in progress.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 210 active, 6 parked | swaps_batch_wip.txt: 210 active, 6 parked
- last relink (2026-11-18 19:42, 211 swapped files): PASS, identical outside .reloc
- from source: 211 files: 806328 B = 29.06% of game code, 82421 B = 19.68% of game data from source
- status table: functions: lib 701, matching 4531, unstarted 8144
- status table: BYTES matching: 766274 of 2774280 reconstructable (27.621%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 84, same order as retail: 84
<!-- figures:end -->
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a).

**Owner's standing instructions (also in `CLAUDE.md`).** Retail 1.000 is the only target. Small chunks (one result, full check,
commit). High-value targets first (`scripts/next_targets.py`). Class layouts are decided from retail evidence by the model.
New this session: Tribes is the main reference for developer intent and may be quoted in local docs (nothing from `tribes/` or
`recon/` leaves the machine without the owner); the relink may leave out a swapped object's unreferenced `_DATA` (quirk O3).
Practice the owner asked for this session: fix tools and skills that caused friction before the handoff (handoff skill, step 0).

**What changed this session** (details: `PROGRESS_LOG.md`, entries dated eighth session; `tables/differences_1999.csv`).
- 22 files swapped in (186 -> 208). O3: 15 files whose only data was an unused header literal, then redbook, grdHRLM and
  simInteriorGrouping (blocked by wrongly placed O3 neighbours). simTerrain (the original `findObject` line; no
  `gRenderSimTerrain`), simPalette (1999 message text), MissionEditor (a third `SimGame` static flag at 0x6ed60e, declared as
  `isContainerRender` in a private `simGame.h`: the name is a guess; `typeid` class name in `onCommand`), polyBSPClip.
- Quirks: O3 solved and modelled (`omf_communal.strip_unreferenced_data`); L8 new (ILINK32 fails on a record of 32768 B or more;
  the delinker splits EXTDEF/PUBDEF).
- Tools (`docs/HARNESS.md`, last section): `port_file.py` explains a data mismatch and has `--apply`; `swap_bisect.py`;
  `relink_triage.py` knows the two ILINK32 errors and lists bytes differing inside swapped files; `vtable_check.py` compares
  every sub-table; `obj_data.py`; `delink_retail.py` refuses import. Backport skill and `traps.md` updated.

**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin, 51 of 53: quirk C10 (phantom stack space; depends on the code before the function). No effect: const/sized/
  reordered `seps`, removing statements, comment padding, file name, the macro's literal concatenation.
- simCoordDB, 38 of 42: both `DimensionList::findIntersections` are another algorithm in 1999 (helper 0x57d484).
- Not re-tried since the tools changed: simCollideable (no data address: give the next file's data address, as BayesChance; as
  for the O3 files), SSSimObjectPersTags, itrmetrics, simObjectPersTags ("placement fails"), shellOpenPlugin (trap 17).

**Open layouts** (evidence: PROGRESS_LOG, B2 entry and eighth session): `SimGui::ScrollCtrl` done (ninth session); simGuiComboBox
and simGuiScrollCtrl.cpp (1999 int thumb code) can now be tried. The class `TedWindow` reads (tedwindow, probably
`SimTed`, retail 760 B; every offset 4 lower in retail). Method: `port_file.py NAME --disp-all`, then `xref.py --member`.

**Next (in order).**
1. Cheap first: re-try the six parked files of the last "Parked" line with `port_file.py NAME --apply`, then
   `swap_bisect.py --auto` and `relink_triage.py --dir work/m4/bisect` (polyBSPClip came in that way).
2. Done (ninth session): the 1999 `SimGui::ScrollCtrl` layout; simGuiPersTags in. Next: simGuiComboBox, then simGuiScrollCtrl.cpp.
3. simContainer (5 to fix; its render-context function 0x57b2c4 sets `SimGame::isContainerRender`, which explains one of them).
4. E1, the pilot on a Starsiege-only file (plan §0a M5b): about 53% of the code has no Tribes file and nothing of it has been
   tried. The owner's aim (the lost Starsiege-only files) makes this more important than its place in the old list.
5. The top of `next_targets.py` (SimGuiTextFormat, simGuiTextEdit, simVolumetric, ...); simCoordDB's 1999 `findIntersections`.
6. tedwindow's layout; the earlier 1999 differences (prose in `HANDOFF_MATCHING.md` §6) into `tables/differences_1999.csv`.

**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists). Is `isContainerRender` an acceptable guessed name, or does the owner know it?
**Disk:** 936G free.
