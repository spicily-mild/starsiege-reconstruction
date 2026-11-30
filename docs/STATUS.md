# Status (read first; about 60 lines; target 8,000 bytes, limit 9,000; "Next" holds OPEN work only; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-30, 115th: blocker row 15 solved by source spellings (quirk C98): vehicle_m5e (setCloaked, setPowered) and vehicle_m5f (sub_4693b8) swapped, 1040 files, 62.445%; earlier: PROGRESS_LOG; ALL CHECKS PASSED.)**
Records: `tables/workarounds.csv`, `placeholder_names.csv`.
**Session start:** `tools/check_full` with Bash run_in_background (no waiting loop; the hook refuses recon/ writes while it runs), then ONE command
(41 s; timeout 300000): `python3 -I scripts/session_start.py > work/session_start.log 2>&1`; read the WHOLE log.
File-loss risks come before tokens.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 1039 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-29 21:53, 1040 swapped files): PASS, identical outside .reloc
- from source: 1040 files: 1731160 B = 62.40% of game code, 238559 B = 56.96% of game data from source
- status table: functions: functional 70, lib 701, matching 11070, unstarted 4205
- status table: BYTES matching: 1732392 of 2774280 reconstructable (62.445%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-28): EXACT 4055 (688296 B), CALLS 254 (55560 B), DIFF 341 (197358 B), UNPLACED 648 (166064 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-29): recon files 152 functions, 40948 B; twins (same shape) 27 functions, 1518 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 169, same order as retail: 165
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 on.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (test deferred; new corruption 2026-11-25, N-014: memory test asked of the owner):** this PC flips bits. Copies count only after a read-back from disk; if `check_state` fails without a code change, run it once more. Backup after every commit.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
**START HERE (owner: start with the lead's recommendations: say them, then work).** 1. DatPlugin file is 0x40fe24-0x41922c (datplugin report): p1 (echo, init) swapped after a delinker fix. p1b (0x4108a0) in; the six static lists ~DatPlugin clears are external now (armorRecs, toggleRecs, partRecs, aeRecs, engineRecs, cloakRecs; gate passes). p2 (~DatPlugin, ~VehicleDefinition 0x4188d4) accepted 2026-11-29 (accept_run 100%); rest of part 2 0x418c7c-0x41922c is communals, blocked until consoleCallback/ctor (blockers.csv). compType file 0x419204-0x4193d0 accepted 2026-11-29 (compType_p1 4 exact swapped; p2 2 functional). teamHost_p1 0x4193d0 (14 exact) swapped 2026-11-29; p3 printHostilities 0x41977c swapped after a delinker fix (a carried keep reference must not land in its own target, trap 17), p2 inspectReadTeam 0x419748 DIFF (stop rule) (own data 0x6b72e0; analysis in `recon/notes/reports/comptype_2026-11-29.md`); header requests there: MountableDefinition +4 name, vehicle_p.h CompRec vs MountableDefinition, vehicle_p1* `sub_419278` takes only the mask. (dtors, TD blocks, Vector<T> at 0x418dfc-0x418f30, startFrame/endFrame); ctor 0x40fe24 waits (C30). PPSC file 0x419840-0x41b4a8: p0a, p0b, p6, p1b, p2b, p2c in (lesson: a member copied to esi/edi before a call = an inline finder's parameter); left onTimeEvent 0x41a014 (stop rule), sub_41a498, beginRecording, scope fn 61%, generated tail; vehicle_m5 (row 15 solved 2026-11-30, C98): NEXT cut onRemove 0x46a4fc + onGroupAdd 0x46a654 (both exact in the draft) as vehicle_m5g with the mid-dword data run 0x6c5c82-0x6c5cb8 (check which literals onGroupAdd owns first); then the same C98 spellings on the other "manager in a register" DIFFs (blockers.csv). W-058: esNavMarker_p.h should include the real Vehicle/HudManager headers. Vehicle subsystem files 0x40d560-0x40fd30 done (headers109); left there: 0x40d560/0x40d570 stop rule, W-055/W-056, tank_p.h/herc_p.h unk388. **Outside runs: the package waits for the owner's push (`docs/OUTSIDE_RUNS.md`); its runs are not worked here.**
Pins: aiManeuver_p11 setSize 0x4025e8; p12 +20 B. ActionCoordinator p8 + tail: whole file only (blockers.csv). Also: FearDynamicDataPlugin (waits on readObject); vehCust p4b, glidesfc 0x626600, simCameraOrbit 0x404dec.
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
**Exchange:** four members; `session_start.py` prints the open requests both ways. **Pending owner questions:** 1. run the memory test now (new corruption, N-014)? (later) 2. push the outside package (OUTSIDE_RUNS.md, Owner's steps); its licence.
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG 2026-11-23):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; multi-agent run: opted in 2026-11-24 (START); guard hooks change only on his word; Tribes files before the class order (1a); the class order otherwise stays; IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill (claude.ai) **confirm R-050 to the archive yourself (you said you would)**; Borland `.tds`/`.map`: `github.com/earthsiege2/ghidra-borland-demangler`; a patched Borland C++ 5.02 is the only other compiler that could matter (`TOOLCHAIN.md`);
