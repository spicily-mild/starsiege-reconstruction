# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Eighth session (2026-11-18), in progress.** Done and committed: E2 solved as quirk O3 (retail has no `_DATA` for an object whose
`_DATA` nothing references; the relink leaves it out, owner's decision), 15 files in (186 -> 201); ILINK32 record limit found and
avoided (quirk L8). `check_state --full` ALL CHECKS PASSED on the committed state. Owner's rule change on Tribes quotes is in
`CLAUDE.md`. Before that: **Handoff (2026-11-18, end of the seventh session).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state, re-run at handoff: ALL CHECKS PASSED, 186 files in
one relink, identical to retail outside `.reloc`. Both repos are committed, nothing is pushed. Nothing is in progress.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 200 active, 14 parked | swaps_batch_wip.txt: 200 active, 14 parked
- last relink (2026-11-18 18:47, 201 swapped files): PASS, identical outside .reloc
- from source: 201 files: 722306 B = 26.03% of game code, 69849 B = 16.68% of game data from source
- status table: functions: lib 701, matching 4085, unstarted 8590
- status table: BYTES matching: 683134 of 2774280 reconstructable (24.624%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 71, same order as retail: 71
<!-- figures:end -->
Milestones: M0, M2, M4 met; **M5 in progress** (plan `MATCHING_BUILD_PLAN.md` §0a).

**Owner's standing instructions (seventh session; also in `CLAUDE.md`).** Retail 1.000 is the only target; every other build
is reference only. Work in small chunks (one result, full check, commit). High-value targets first
(`scripts/next_targets.py`). Class layouts are decided from retail evidence by the model; they need no owner answer.

**What changed this session** (details: `PROGRESS_LOG.md`, entries dated seventh session; `tables/differences_1999.csv`).
- Seven files swapped in (179 -> 186): ts_partInstance, simMovement, SimPartDebris, LSEditor, ts_shapeInst (iterative node
  animate/render with a static stack, translation push in `TransformStack`), simdebris, volstrm (1999 `" VOL"` volume format).
- 1999 layouts in private headers: `TS::ShapeInstance` (one more flag byte), `SimTerrain` (RenderImage without two pointers,
  a sky pointer at +0x69c), `LandScape::parseScript` (one argument). Old escalations 1, 2 and 5 are closed.
- The Dynamix tool binaries are debug builds (makefile `dbCPPFLAGS` + `-r-`); indexed in `tables/tool_index.csv`: core,
  graphics and interior files only, so no help for GUI, terrain or editor code.
- Tools: `next_targets.py`, `vtable_check.py`, `funcdiff.py -s/-S/--slots`, `xref.py`, `objdis.py`, `status_update.py`,
  `tool_index.py`, multi-file `try_variants.py` (`docs/HARNESS.md`, last section). Backport and handoff skills rewritten for them.

**Parked near misses** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`).
- simTerrain, 61 of 62: `calcIntensity` 0x570d58. `funcdiff.py work/m4/simTerrain.obj calcIntensity --slots`: retail has one
  more 4-byte local at ebp-0x54 (stored at 0x57103e) and two different expressions. Tried and reverted: the declaration
  orders of `directional`/`end`/`vec`.
- MissionEditor, 69 of 71: `RenderImage::render` 0x69d334, `onCommand` 0x69dbfc; `vtable_check.py MissionEditor`: 201 slots
  compiled, 178 in retail (look at the base classes first).
- toolPlugin, 51 of 53: quirk C10 (phantom stack space; depends on the code before the function). No effect: const/sized/
  reordered `seps`, removing statements, comment padding, file name, the macro's literal concatenation.
- simCoordDB, 38 of 42: both `DimensionList::findIntersections` are another algorithm in 1999 (helper 0x57d484).
- SimPlaceContainer: code 10 of 10, `_DATA` is the shared-string case.

**Open layouts** (evidence: PROGRESS_LOG, B2 entry): `SimGui::ScrollCtrl` (simGuiComboBox: retail 612 B, compiled 644) and the
class `TedWindow` reads (tedwindow, probably `SimTed`, retail 760 B; every offset 4 lower in retail). Method: `port_file.py
NAME --disp-all`, then `xref.py --member`.

**Next (in order).**
1. DONE this session: O3 (PROGRESS_LOG, eighth session). Left of that family: redbook, grdHRLM, simInteriorGrouping (their `_DATA`
   is referenced but overlaps the previous file's in retail: not O3, not examined).
2. simTerrain `calcIntensity` (about 24 KB once the file is whole).
3. MissionEditor (vtable difference, then the two functions).
4. simContainer (5 to fix), then the top of `next_targets.py`; simCoordDB's 1999 `findIntersections`.
5. The two open layouts above (simGuiComboBox, tedwindow).
6. Move the earlier 1999 differences (prose in `HANDOFF_MATCHING.md` §6 and PROGRESS_LOG) into `tables/differences_1999.csv`;
   E1 (pilot on a Starsiege-only file, plan §0a M5b); `WORK_PACKAGES.md` §4.

**Where things are** (all git-ignored): `data/builds` (15 game builds), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** Commit/push policy and a backup (nothing is pushed; `recon/` has no remote; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists).
**Disk:** 936G free.
