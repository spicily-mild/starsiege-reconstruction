# Status (the file a new session reads first; under 60 lines and under 9,000 bytes; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-27, 77th session: 5-agent swarm + missionBrief_p1: 804 files, 57.304%, ALL CHECKS PASSED.)**
Records: `tables/workarounds.csv`, `tables/placeholder_names.csv`. Nothing in progress.
**Session start:** `tools/check_full` with Bash run_in_background (no waiting loop; the hook refuses recon/ writes while it runs), then ONE command
(41 s; timeout 300000): `python3 -I scripts/session_start.py > work/session_start.log 2>&1`; read the WHOLE log.
File-loss risks come before tokens.
Context OVER 150k: tell the owner a `/clear` pays. One agent for a 30+ request job; never end a turn only to wait (§1.7).
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 803 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-27 00:25, 804 swapped files): PASS, identical outside .reloc
- from source: 804 files: 1588669 B = 57.26% of game code, 222153 B = 53.04% of game data from source
- status table: functions: functional 68, lib 701, matching 9146, unstarted 5011
- status table: BYTES matching: 1589780 of 2774280 reconstructable (57.304%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-27): recon files 213 functions, 58676 B; twins (same shape) 40 functions, 2065 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 166, same order as retail: 162
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (test deferred; new corruption 2026-11-25, N-014: memory test asked of the owner):** this PC flips bits. Copies count only after a read-back from disk; if `check_state` fails without a code change, run it once more. Backup after every commit.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
**START HERE (77th, after a /clear):** swarm leftovers: (a) `record_run.py button` REFUSED ("start 0x4d7530 exists"): record its rows by hand; (b) SaveGameRest_p1 (0x555634, 4.6 KB) breaks M4+ (data 8 B late; p2a/p2b/p3 are in): its mid-dword _DATA 0x6e8691; agent's renames request (vehicle_p2ha PilotTable::find = SaveGame::findPilot, _pilotTable = gSaveGame) in recon/notes/reports/savegame_2026-11-27.md; (c) button: delinker lead (setLabelText/setKeyText drop g273 anc_6d5f90); (d) missionBrief file rest 0x552f78-0x553650 and steps 4-6 of recon/notes/missionBrief_p1_pending_2026-11-27.md (placeholder rows say `pending` in the commit column). Then: class queue top 5 again (Herc float blocked; ITRLighting rest is a Tribes itrlighting.cpp tail), IRC ActiveTextEdit/ServerList, GuiIRCAwayControl 0x4bf698-0x4bf958 (own file, ircban report).
Queue (46th): DatRegistry rest 0x5528b8-0x553650 (26 functions, 2+ files); FearDynamicDataPlugin: 776 B wait on readObject; simVolumetric (~15 KB; front half BLIND).
Lane A: vehCust p4b, glidesfc 0x626600, simCameraOrbit 0x404dec.
0. **X1 requests of the other three** (open ones: `session_start.py`). **R-050 open: the missing names, the archive's primary goal (owner, 2026-11-24): `docs/NAMES_WANTED.md`, `scripts/debug_scan.py`; answer each pick at once.**
   V12 tree: `fork_names.py --dir data/tribes2_engine/engine`.
   Open with the lab: R-018, R-020, R-029, R-031 (a), R-033 (b, c), R-038 (4), R-039..R-047, R-054..R-059; its changed FINDINGS/RUNS/engine_facts are marked seen, NOT read. L-007 comes with
   the class runs. Ours: why a shortened Tank record is created and a shortened Herc record is not (§14). Askers to close: S-009, S-011, L-009..L-012, A-009..A-011.
1a. **TOP MULTIPLIER (owner: do not underestimate): Dynamix's MSVC debug build of the engine, June 1999** (`data/tribes_initial_80988cf/`).
   `scripts/probes/msvc1999_check.py`: `locals OBJ WORD` BEFORE work on any engine function, `type PDB CLASS` before any engine header, `sizes`: 205 of 206 classes have a
   retail-size version (older headers: `dmterr.pdb`, the exporter's `vc50.pdb`). Tables checked. 980 names: 17 placed (june_names_retail.py, N-025), rest not in 1.000; to do: types into Ghidra.
   **Tribes files first** (owner, 2026-11-23). Skill `backport`; one `matcher` per file. Tribes files: none open (`port_file.py --init` finds only darkstar files: copy program/ files by hand). At a stop rule: `blockers.csv`.
   **Game headers:** a third party's re-creation (AlexHuck fork; `data/tribes_forks/`). **Use their NAMES (owner: "HIGHLY informed"):** `scripts/fork_names.py --survey`
   (19 retail classes of the same name, 209 KB unstarted: Vehicle, Tank, Projectile, Turret, StaticShape; 48 similar); the brief prints the class.
1. **S1 Starsiege-only main line** (skill `starsiege-only`, steps incl. 2a "Tribes relatives"; parallel: skill `parallel-run` §7, waves of five allowed).
   Done per file: `tables/class_runs.csv` (no row = still queued: `work_coverage.py --reports`); waiting: `tables/blockers.csv`.
   72nd: GuiSlider 2 parts, GuiCellList 3 parts + GuiBmpList whole; their onRenders (stop rule) hold the ctors.
   HUD meters: base, Radar, Shields in; AimReticle two passes in (4 parts, 1.9 KB of 19.4; its large functions wait on headers W-022/W-023, no third pass).
   WeapDisplay (58th): onAdd in (p1); render 0x51fea8 waits on onRender slot 30 in simGuiHud.h. HudMtrDamage 4 of 6 in; Target, ScoreBoard whole. Chat+PopUp, Timer whole drafts: 6 register blockers. IntDamage p1/p2 in. Command: 5 parts in, whole file waits on onRender/hudSlot65/onActionEvent (blockers.csv). W-032 (cheap).
   Order (owner, 2026-11-24): the corrected queue (`class_queue.py`); "Redbook" = an AI file. GuiIRCListBox waits on onRender, ActionCoordinator's
   middle on a `VehicleCreateRequestEvent` ctor in `PlayerManager.h` (headers). Later or blocked: Herc float file 0x49c4c4-0x4a1bfc; TD block 0x4c5d2c-0x4cac64 (not code).
2. **PK blockers** by `tables/blockers.csv`. From the waves: the navm renames in vehicle_m5 (`recon/notes/lead_after_wave2_2026-11-22.md` item 5). Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them.
6. **Z1 end state** when the owner says so.

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked Tribes copies in recon: dnet NullNet, gfx glidesfc and glidetx, terrain grdRender, simgui simGuiScrollCtrl.
**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation`, `/home/olli/claude/starsiege-lab` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).
**Exchange:** four members; `session_start.py` prints the open requests both ways (no list is kept here). Exes may be requested (owner). **Pending owner questions:** 1. run the memory test now (new corruption, N-014)?
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG 2026-11-23):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; multi-agent run: opted in 2026-11-24 (START); guard hooks (they protect the three other projects' folders) change only on his word (a read of a protected path: `.replace()` on the next line); Tribes files before the class order (1a); the class order otherwise stays; IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill (claude.ai) **confirm R-050 to the archive yourself (you said you would)**; Borland `.tds`/`.map`: `github.com/earthsiege2/ghidra-borland-demangler`; a patched Borland C++ 5.02 is the only other compiler that could matter (`TOOLCHAIN.md`);
