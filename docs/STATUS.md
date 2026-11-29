# Status (read first; about 60 lines; target 8,000 bytes, limit 9,000; "Next" holds OPEN work only; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-29, 108th: ecmthermal: ECM + thermal-diffuser files whole (ecm_p2, thermalDiffuser_p2, 6 exact), 1021 files, 62.050%; vehsys40d5 (Sonnet matcher): three of the four Vehicle subsystem files of 0x40d560-0x40e550 swapped (file 2 part, 3 and 4 whole; 23 functions), 1019 files, 61.979%; 107th: FadeEvent::unpack EXACT (inline getFadeTarget(), guess); p8/tail go in only with the whole ActionCoordinator file (its TaggedClass records sit at the file's data start 0x6baad0); 106th: W-052 resolved (SceneState/sceneOf/cameraFill/ShakeObj/ClientScene = ActionCoordinator; getFade(SimCameraInfo *) from retail); getFade EXACT as actionCoordinator_p8, parked (p6 SimInputEvent vtable communal order); 105th: N-053 to scripting (old extract_vol.py); cheap row TrainingMission/IRCChannel closed (nothing to rename; make_brief prints script field names); 1016 files, 61.899%: the 8 unstarted lone helper A copies in (HELPERSET_A); each lone A opens a file (5 follow a file-end EXIT anchor: inputconfigp bounds corrected); why: bcc32 never emits an unused inline, but does emit a non-inline file-local definition (probes/inline_emit.py, W-054). 104th: all parked helper sets in; 103rd: header helper set in 109 files, lab answers R-054 to R-059; ALL CHECKS PASSED.)**
Records: `tables/workarounds.csv`, `placeholder_names.csv`.
**Session start:** `tools/check_full` with Bash run_in_background (no waiting loop; the hook refuses recon/ writes while it runs), then ONE command
(41 s; timeout 300000): `python3 -I scripts/session_start.py > work/session_start.log 2>&1`; read the WHOLE log.
File-loss risks come before tokens.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 1020 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-29 09:29, 1021 swapped files): PASS, identical outside .reloc
- from source: 1021 files: 1720232 B = 62.00% of game code, 236075 B = 56.36% of game data from source
- status table: functions: functional 68, lib 701, matching 11004, unstarted 4269
- status table: BYTES matching: 1721428 of 2774280 reconstructable (62.050%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-28): EXACT 4055 (688296 B), CALLS 254 (55560 B), DIFF 341 (197358 B), UNPLACED 648 (166064 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-29): recon files 152 functions, 40948 B; twins (same shape) 28 functions, 1649 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 169, same order as retail: 165
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 on.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (test deferred; new corruption 2026-11-25, N-014: memory test asked of the owner):** this PC flips bits. Copies count only after a read-back from disk; if `check_state` fails without a code change, run it once more. Backup after every commit.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
**START HERE (owner: start with the lead's recommendations: say them, then work).** 1. Next class run: file C 0x40eec8-0x40f14c (after helperSet_40eeb0; inputconfigp report). Headers request (W-055): ProbeA/ToggledSystem::tick members, ProjDef layout. vehsys40d5 file 1 (vehsys40d560.cpp, 0x40d560-0x40da84) waits on headers: esDamage.h DamageSink = vehicle_p.h C44 (one class), 0x40d7ec returns float, Damage::transfer signature, ToggleB/C0af8/PartBC pads (report requests; overlays in vehsys40d5_p.h); 0x40d570 DIFF (regalloc, blockers.csv). **Outside runs: the package waits for the owner's push (`docs/OUTSIDE_RUNS.md`); its five runs (`outside_runs.csv`) are not worked here meanwhile.**
Pins: aiManeuver_p11 setSize 0x4025e8; p12 +20 B. ActionCoordinator p8 + tail: whole file only (blockers.csv). Also: FearDynamicDataPlugin (waits on readObject); vehCust p4b, glidesfc 0x626600, simCameraOrbit 0x404dec.
0. **X1 requests of the other three** (open ones: `session_start.py`). **R-050 open: the missing names, the archive's primary goal (owner, 2026-11-24): `docs/NAMES_WANTED.md`, `scripts/debug_scan.py`; answer each pick at once.**
   V12 tree: `fork_names.py --dir data/tribes2_engine/engine`.
   L-007 comes with the class runs. Ours: why a shortened Tank record is created and a shortened Herc record is not (§14).
1a. **TOP MULTIPLIER (owner: do not underestimate): Dynamix's MSVC debug build of the engine, June 1999** (`data/tribes_initial_80988cf/`).
   `scripts/probes/msvc1999_check.py`: `locals OBJ WORD` BEFORE work on any engine function, `type PDB CLASS` before any engine header, `sizes`: 205 of 206 classes have a
   retail-size version (older headers: `dmterr.pdb`, the exporter's `vc50.pdb`). To do: its types into Ghidra (980 names: 17 placed, N-025).
   **Tribes files first** (owner, 2026-11-23). Skill `backport`; one `matcher` per file. Tribes files open: `next_targets.py` hides none now (simVolumetric, main.cpp; `port_file.py --init` finds only darkstar files: copy program/ files by hand); unplaced: `probes/makefile_holes.py`. At a stop rule: `blockers.csv`.
   **Game headers:** a third party's re-creation (AlexHuck fork; `data/tribes_forks/`). **Use their NAMES (owner: "HIGHLY informed"):** `scripts/fork_names.py --survey`
   (19 retail classes of the same name, 209 KB unstarted: Vehicle, Tank, Projectile, Turret, StaticShape; 48 similar); the brief prints the class.
1. **S1 Starsiege-only main line** (skill `starsiege-only`, steps incl. 2a "Tribes relatives"; parallel: skill `parallel-run` §7, waves of five allowed; cost: `swarm_cost.py`).
   Waves all Sonnet (pilot closed; mind the cap).
   Done per file: `tables/class_runs.csv` (no row = still queued: `work_coverage.py --reports`); waiting: `tables/blockers.csv`.
   Order: the corrected queue (`class_queue.py`); "Redbook" = an AI file. GuiIRCListBox waits on onRender, ActionCoordinator's
   middle on a `VehicleCreateRequestEvent` ctor in `PlayerManager.h` (headers). Later or blocked: Herc float file 0x49c4c4-0x4a1bfc; TD block 0x4c5d2c-0x4cac64 (not code).
2. **PK blockers** by `tables/blockers.csv`. From the waves: the navm renames in vehicle_m5 (`recon/notes/lead_after_wave2_2026-11-22.md` item 5). Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them.
6. **Z1 end state** when the owner says so.

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked Tribes copies in recon:dnet NullNet, gfx glidesfc and glidetx, terrain grdRender, simgui simGuiScrollCtrl.
**Where things are** (git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects' folders: `COLLABORATION.md` §1 (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).
**Exchange:** four members; `session_start.py` prints the open requests both ways. **Pending owner questions:** 1. run the memory test now (new corruption, N-014)? (later) 2. push the outside package (OUTSIDE_RUNS.md, Owner's steps); its licence.
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG 2026-11-23):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; multi-agent run: opted in 2026-11-24 (START); guard hooks change only on his word; Tribes files before the class order (1a); the class order otherwise stays; IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill (claude.ai) **confirm R-050 to the archive yourself (you said you would)**; Borland `.tds`/`.map`: `github.com/earthsiege2/ghidra-borland-demangler`; a patched Borland C++ 5.02 is the only other compiler that could matter (`TOOLCHAIN.md`);
