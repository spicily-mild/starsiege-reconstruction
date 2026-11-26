# Status (the file a new session reads first; under 60 lines and under 9,000 bytes; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-26, 64th session: 704 files, 55.123%, ALL CHECKS PASSED; parallel class runs, 8 sonnet matchers: +34 files, simAction.cpp whole.)**
Records (owner): `tables/workarounds.csv` (§1 7c), `tables/placeholder_names.csv` (7d: `// was X` at renames). Nothing in progress.
**Session start:** `tools/check_full` with Bash run_in_background (no waiting loop; the hook refuses recon/ writes while it runs), then ONE command
(41 s; timeout 300000): `python3 -I scripts/session_start.py > work/session_start.log 2>&1`; read the WHOLE log (a `tail` hid two requests).
File-loss risks come before tokens.
Context OVER 150k (`status_update.py`): tell the owner a `/clear` pays. One agent for a 30+ request job; never end a turn only to wait (§1.7).
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 703 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-26 11:12, 704 swapped files): PASS, identical outside .reloc
- from source: 704 files: 1528292 B = 55.09% of game code, 214337 B = 51.17% of game data from source
- status table: functions: functional 68, lib 701, matching 8745, unstarted 5405
- status table: BYTES matching: 1529264 of 2774280 reconstructable (55.123%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-26): recon files 309 functions, 76224 B; twins (same shape) 53 functions, 2428 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 166, same order as retail: 162
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (test deferred; new corruption 2026-11-25, N-014: memory test asked of the owner):** this PC flips bits. Copies count only after a read-back from disk; if `check_state` fails without a code change, run it once more. Backup after every commit.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
**START HERE:** unproven results of the 64th run (`recon/notes/reports/*_2026-11-26.md`): textedit (9 parts, 35 exact: rename TextList_g etc. to SimGui::GuiTextList in callers), ircconn (pin `@$xt$20SimGui@GuiTextFormat 4c2c48`), flyer pad fix in flyer_p.h + p6b, weaparr Weapon.h requests; then item 0, item 1. FearPlugin = ESBasePlugin 0x4aed78-0x4bbaf0, a class run. Workarounds: W-010, W-011, W-017 wait on files; W-016; W-018; W-021/W-022 (headers). A multi-agent run only on the owner's words in that session.
Queue (46th): "DatRegistry file" 0x551a44-0x553650, 7.2 KB (`tables/file_runs.csv`); FearDynamicDataPlugin: 776 B wait on readObject; simVolumetric (~15 KB; front half BLIND).
Lane A leftovers: vehCust p4b, glidesfc 0x626600 (cut with P = L); simCameraOrbit part +456 at 0x404dec. Lane D D1: scored 32 of 33 by the relink (51st); 7 Glide guesses unproven.
0. **X1 requests of the other three** (open ones: `session_start.py`). L-014, L-015 answered; FxStatic (R-046) answered N-016 (57th); L-007 answered 58th. **R-050 open: the missing names, the archive's primary goal (owner, 2026-11-24): `docs/NAMES_WANTED.md`, `scripts/debug_scan.py`; answer each pick at once.**
   V12 tree: `fork_names.py --dir data/tribes2_engine/engine`.
   Open with the lab: R-018, R-020, R-029, R-031 (a), R-033, R-038 (4), R-039..R-047, R-054..R-059; its changed FINDINGS/RUNS/engine_facts are marked seen, NOT read. L-007 comes with
   the class runs. Ours: why a shortened Tank record is created and a shortened Herc record is not (§14). Askers to close: S-009, S-011, L-009..L-012, A-009..A-011. iscab fixed for 0x01000004 cabinets (N-018).
1a. **TOP MULTIPLIER (owner: do not underestimate): Dynamix's MSVC debug build of the engine, June 1999** (`data/tribes_initial_80988cf/`).
   `scripts/probes/msvc1999_check.py`: `locals OBJ WORD` BEFORE work on any engine function, `type PDB CLASS` before any engine header, `sizes`: 205 of 206 classes have a
   retail-size version (older headers: `dmterr.pdb`, the exporter's `vc50.pdb`). Tables checked. To do: apply 980 names; types into Ghidra.
   **Tribes files first** (owner, 2026-11-23). Skill `backport`; one `matcher` per file. Tribes files: none open (`port_file.py --init` finds only darkstar files: copy program/ files by hand). At a stop rule: `blockers.csv`.
   **Game headers:** a third party's re-creation (AlexHuck fork; `data/tribes_forks/`). **Use their NAMES (owner: "HIGHLY informed"):** `scripts/fork_names.py --survey`
   (19 retail classes of the same name, 209 KB unstarted: Vehicle, Tank, Projectile, Turret, StaticShape; 48 similar); the brief prints the class.
1. **S1 Starsiege-only main line** (skill `starsiege-only`, steps incl. 2a "Tribes relatives"; parallel: skill `parallel-run` §7, waves of five allowed).
   Done per file: `tables/class_runs.csv`; waiting: `tables/blockers.csv`.
   HUD meters: base, Radar, Shields in; AimReticle two passes in (4 parts, 1.9 KB of 19.4; its large functions wait on headers W-022/W-023, no third pass).
   WeapDisplay (58th): onAdd in (p1); render 0x51fea8 waits on onRender slot 30 in simGuiHud.h. HudMtrDamage 4 of 6 in (ctor waits, C30; renderShape 99.2%, stop rule); HudMtrTarget (61st), HudDlgScoreBoard (62nd) whole files in (diff base vtables first). Chat+PopUp, Timer whole drafts: 6 register blockers. **Next: IntDamage, Command ctors whole.** W-032 (cheap).
   Order (owner, 2026-11-24): the corrected queue (`class_queue.py`); check the "Redbook" label first. GuiIRCListBox waits on onRender, ActionCoordinator's
   middle on a `VehicleCreateRequestEvent` ctor in `PlayerManager.h` (headers). Later or blocked: Herc float file 0x49c4c4-0x4a1bfc; TD block 0x4c5d4c-0x4cac64 (not code).
2. **PK blockers** by `tables/blockers.csv`. From the waves (hudManager p1-p6 done 2026-11-23): the navm renames in vehicle_m5 (`recon/notes/lead_after_wave2_2026-11-22.md` item 5), simGuiHud.h hudSlot64(bool). Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them. Next: workaround sweep.
6. **Z1 end state** when the owner says so.

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked Tribes copies in recon: dnet NullNet, gfx glidesfc and glidetx, terrain grdRender, simgui simGuiScrollCtrl.
**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation`, `/home/olli/claude/starsiege-lab` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).
**Exchange:** four members; `session_start.py` prints the open requests both ways (no list is kept here). Exes may be requested (owner). **Pending owner questions:** 1. run the memory test now (new corruption, N-014)? (html exports: not needed, do not ask.)
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG 2026-11-23):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; multi-agent run: opted in 2026-11-24 (START); guard hooks (they protect the three other projects' folders) change only on his word (a read of a protected path: `.replace()` on the next line); Tribes files before the class order (1a); the class order otherwise stays; IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill from the claude.ai account; **confirm R-050 to the archive yourself (you said you would)**; Borland `.tds`/`.map`: `github.com/earthsiege2/ghidra-borland-demangler`; a patched Borland C++ 5.02 is the only other compiler that could matter (`TOOLCHAIN.md`);
