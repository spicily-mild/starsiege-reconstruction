# Status (read first; about 60 lines; target 8,000 bytes, limit 9,000; "Next" holds OPEN work only; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-30, 128th: item C, two PlayerManager functions in as parts p0b/p0c, team-limit names fixed in guiServerInfo; 127th: tools T1 to T3 done (part_move.py, record_run --not-run, standin_sweep --second), no recon change; 126th: GuiPopUpMenu whole file in, camera queries Orbit/Fly/Tank/Herc in; 1071 files, 63.468%; ALL CHECKS PASSED.)**
Records: `tables/workarounds.csv`, `placeholder_names.csv`.
**Session start:** first session of a day: `tools/check_full` with Bash run_in_background (no waiting loop; the hook refuses recon/ writes while it runs), then ONE command
(59 s; timeout 300000): `python3 -I scripts/session_start.py > work/session_start.log 2>&1`; read the WHOLE log. A "Continue" within 6 h: `session_start.py --quick` (23 lines) and the check only if its "full check" line says NEEDED.
File-loss risks come before tokens.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 1072 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-30 20:03, 1073 swapped files): PASS, identical outside .reloc
- from source: 1073 files: 1761636 B = 63.50% of game code, 242719 B = 57.95% of game data from source
- status table: functions: functional 69, lib 701, matching 11224, unstarted 4055
- status table: BYTES matching: 1762904 of 2774280 reconstructable (63.545%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-30): EXACT 4055 (688296 B), CALLS 254 (55560 B), DIFF 341 (197358 B), UNPLACED 648 (166064 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-30): recon files 159 functions, 42641 B; twins (same shape) 24 functions, 1359 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 169, same order as retail: 165
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 on.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (test deferred; new corruption 2026-11-25, N-014: memory test asked of the owner):** this PC flips bits. Copies count only after a read-back from disk; if `check_state` fails without a code change, run it once more. Backup after every commit.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
**START HERE (owner: start with the lead's recommendations: say them, then work).** After every result ONE command: `python3 -I scripts/commit_both.py --check -m MSG -t LINE` (timeout 600000). Load the skill of the work.
T. **Tools of 2026-11-30 (127th), done:** `part_move.py DRAFT 0xADDR PART` (one exact function into a part; part, draft and swaps line in one call, only on a preflight PASS; HARNESS "Part move"), `record_run.py --not-run`, `standin_sweep.py --named --second`.
A. **S1 class runs are the main line again (item 1; 2026-11-30):** the manager-register rounds thinned out. Spellings are judged by strict `try_func.py` (no flag); before a part goes into swaps.txt: `scripts/swap_preflight.py SRC ADDR [DATA]`.
B. **Next S1:** `class_queue.py` top HercPlugin consoleCallback 0x4a5268 (15 KB): a fresh agent; 0x464c44-0x46545c waits on esDamage.cpp whole (not_class_runs.csv). Next queue row: GuiPlayerInfoController (`make_brief.py` prints its Tribes relatives: back-port or class run).
C. **Stand-in sweep (129th: 0x6c3b9c one name `versionString`; `standin_sweep.py` block rule fixed, 85 rows, `--second` now 0 rows: no second-tier function is held back by a name; onPlayerKilled, chooseTeam wait for E1b).** Next by open bytes: `sub_46fca4` as a class Obj604 member = Vehicle::sub_46fca4 (4 functions, 6,196 B, vehicle_p.h), `sub_4885a8` in class ESNavMarker = the free function (2, 5,372 B), teamMask 0x71e074 = hostileMask (7). `--named`: retail decides which name is right. Per row: `sources.py NAME`, placeholder_names.csv, strict `try_func.py`.
**Left open in the files of 2026-11-29, and the pins:** `docs/WORK_PACKAGES.md` PK "Waiting notes" (moved whole, 2026-11-30); stop-rule rows: `tables/blockers.csv`.
0. **X1 requests of the other three** (open ones: `session_start.py`). **R-050 open: the missing names, the archive's primary goal (owner, 2026-11-24): `docs/NAMES_WANTED.md`, `scripts/debug_scan.py`; answer each pick at once.**
   V12 tree: `fork_names.py --dir data/tribes2_engine/engine`.
   L-007 comes with the class runs. Ours: why a shortened Tank record is created and a shortened Herc record is not (§14).
1a. **TOP MULTIPLIER (owner: do not underestimate): Dynamix's MSVC debug build of the engine, June 1999** (`data/tribes_initial_80988cf/`).
   `scripts/probes/msvc1999_check.py`: `locals OBJ WORD` BEFORE work on any engine function, `type PDB CLASS` before any engine header, `sizes`: 205 of 206 classes have a
   retail-size version (older headers: `dmterr.pdb`, the exporter's `vc50.pdb`). To do: its types into Ghidra (980 names: 17 placed, N-025).
   **Tribes files first** (owner, 2026-11-23). Skill `backport`; one `matcher` per file. Tribes files open: `next_targets.py` hides none now (simVolumetric, main.cpp; `port_file.py --init` finds only darkstar files: copy program/ files by hand); unplaced: `probes/makefile_holes.py`. At a stop rule: `blockers.csv`.
   **Game headers:** a third party's re-creation (AlexHuck fork; `data/tribes_forks/`). **Use their NAMES (owner: "HIGHLY informed"):** `scripts/fork_names.py --survey`; the brief prints the class.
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
**Exchange:** four members; `session_start.py` prints the open requests both ways. **Pending owner questions:** 1. run the memory test now (new corruption, N-014)? (later) 2. push the outside package (OUTSIDE_RUNS.md, Owner's steps; its runs are not worked here); its licence.
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG 2026-11-23):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; multi-agent run: opted in 2026-11-24 (START); guard hooks change only on his word; Tribes files before the class order (1a); the class order otherwise stays; IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill (claude.ai) **confirm R-050 to the archive yourself (you said you would)**; a patched Borland C++ 5.02 is the only other compiler that could matter (`TOOLCHAIN.md`);
