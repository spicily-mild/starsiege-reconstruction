# Status (the file a new session reads first; under 60 lines; figures only through `python3 -I scripts/status_update.py`)

**State (2026-11-23, end of the twenty-eighth session: ten class runs, the file tools made solid, exchange; 571 files). The owner: "We will be collaborating with the other projects next."**
Machine: Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`). Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED, 571 files,
identical to retail outside `.reloc` (last full check after the score run; nothing that compiles changed since). Both repos committed and bundled, nothing pushed, no agent running, nothing in progress.
This session (PROGRESS_LOG 2026-11-23): class runs SimCameraOrbit, ShieldState, Navigation, ESShapeInstance, GuiActionList, GuiActiveArray/List, RecordingController, GuiScanXList, GuiServerInfo, GuiScoreList (46.707% -> 47.961%; five needed a stand-in rename by the lead: skill starsiege-only); bss376 toolchain fix; joinDelegate p4 parked (pinned vtable crashes ILINK32 in M4).
File tools (owner): mis_tool vehicle re-encode fixed + canonical check; build_vehicle_config 88/88 + 44 mission Flyers; recording reader Starsiege-only on 1.000 tables, 55 of 56 recordings (RECORDING_FORMAT.md). Exchange: S-016, A-008 (cicdec, owner's OK) answered; requests R-032..R-038 out (lab: re-runs, recordings, runtime vehicles; archive: speedruns, recorder fixes, 4gb, flyer mods).
Carried over: C++Builder 3 (`C:\CB3`) is the second oracle (`scripts/probes/source_check.py`): simVolumetric, simGuiFancyList and SaveGame's stuck functions are source, not compiler state (blockers.csv).
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions).
**Tokens, not time, are the limit:** stop a puzzle at its stop rule, ONE cheap agent at a time, read tool output as summaries.
File-loss risks come before tokens. The lead cannot see an agent's token use: the owner's usage page is the only measure.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 570 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-23 13:21, 571 swapped files): PASS, identical outside .reloc
- from source: 571 files: 1329752 B = 47.93% of game code, 188261 B = 44.95% of game data from source
- status table: functions: functional 66, lib 701, matching 7713, unstarted 6377
- status table: BYTES matching: 1330564 of 2774280 reconstructable (47.961%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-23): recon files 280 functions, 78008 B; twins (same shape) 81 functions, 4277 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 151, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Owner's decisions and rules (2026-11-20, full text in `CLAUDE.md`):** Starsiege-only code is the main line; widest readable coverage before the last points of the headline; one order of work (here); a class is closed at exact / functional / stop rule; nothing only in `work/`; tools get a gate and a stop rule; cheapest model that passed a pilot (`matcher` sonnet, `verifier` haiku); no session count.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk (skill `verified-copy`); if `check_state` fails without a code change, run it once more.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
0. **X1 requests of the other three** (open ones: `session_start.py`). A-007 and L-010 answered 2026-11-22 (L-010: `SCRIPT_FACTS` §13, AI target choice; A-007: triage each Dynamix exe with `pe_triage.py` as the archive's picks land). S-009, S-011, L-009 answered (wait for the askers to close them; L-009: `SCRIPT_FACTS` §12); L-007 parts 1 and 2 done for the classes already run (`MIS_FORMAT.md`), terrain/volume file names too; StaticInterior done 2026-11-22 (`"interior"`); the rest (SimTrigger ...) with their class runs; R-028 (the `if (x)` test) waits for the lab. The other three traces (setChannel, isSafe, whole-squad order) come with their class runs.
1. **S1 Starsiege-only main line** (skill `starsiege-only`; parallel: skill `parallel-run` §7, workflow `starsiege-classruns`, the owner allows waves of five):
   `class_queue.py` (skip its two mislabelled rows: WORK_PACKAGES §4a), `make_brief.py CLASS`, bounds, one sonnet `matcher` per class, `accept_run.py`,
   ONE full check, `--post` BEFORE the recon commit (it harvests names only from uncommitted files). State per file: `tables/class_runs.csv`;
   what waits: `tables/blockers.csv`. Done 2026-11-23: SimCameraOrbit in part (camorb, p1-p7), ShieldState (shield: 35 of 38 swapped, 3 functional), Navigation in part (nav: 11 of 30 swapped, 1,532 B; 5 more exact). ESShapeInstance (esshape: 14 of 25 swapped, 1,442 B, after the lead renamed AimObj to ESShapeInstance), GuiActionList (actlist: 21 of 26 swapped, 6,783 B, after the BindingList_g and twin onKeyRepeat renames), GuiActiveArray+GuiActiveList (actarr: 25 of 31 swapped, 3,226 B), RecordingController (recctl: whole file, 4 of 4), GuiScanXList (scanx: whole file, 14 of 14, 3,511 B), GuiServerInfoController + GuiServerInfoList (srvinfo: 17 of 18 swapped, two files), GuiScoreList+GuiScoreBoardController (score: whole file, 19 of 19). Done 2026-11-22: StaticInterior, the camera waypoint, nav-marker, PlayerPacketStreamClient files and the GUI screens
   Join, Options, Recruit/Host, WaitRoom, InputConfig, HudManager (file B), VehCust, each in part. Next: GuiIRCView/GuiIRCListBox (41 functions, 4.4 KB), then the queue after a
   look at their bounds; later or blocked: the Herc float file 0x49c4c4-0x4a1bfc, the type-descriptor block 0x4c5d4c-0x4cac64 (not code).
2. **PK blockers** by `tables/blockers.csv` (delinker rules done 2026-11-21). From the waves: hudManager p1/p2 pins (about 12), the navm renames in vehicle_m5 (`recon/notes/lead_after_wave2_2026-11-22.md` item 5), simGuiHud.h hudSlot64(bool). Tank `processEvent` done 2026-11-22. Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). Literal alignment (Herc camera, StaticShape/Vehicle literal owners), register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). toolPlugin is closed (`functional`). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them. Multipliers now: the class_queue mislabels;
   tail parts of GUI files get ".dtb .dtf .sae" from the shared GUI headers (a light header per file, optionsDelegate_t.h style, or a delinker rule:
   about 1.8 KB exact waits on it); type-descriptor pins straight from the RTTI table (find_pins finds them by bytes only). T1 closed 2026-11-22 (no partly covered rows; the headline does not under-count).
6. **Z1 end state** when the owner says so. Filler: B3 back-ports (one Tribes file left: MainPlayerManager).

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `data/inbox_picks/`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation`, `/home/olli/claude/starsiege-lab` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Exchange (2026-11-22):** four members; the lab (`from_lab/`, ids L-..) tests in the game (FINDINGS.md, LAB_REPORT_<date>.md read in place; tables
`tables/from_lab_*`). Open requests both ways are printed by `session_start.py` (no list is kept here): ours by addressee, theirs, and those we
answered that the asker has not closed. A table is imported from the project that makes it (run tables: the lab). Exes may be requested (owner).
**Pending owner questions:** (1) new bit flip on 2026-11-23 13:28-13:33 (a git object; repaired from the bundle, PROGRESS_LOG): run the deferred memory test? Otherwise none open (A-008: the owner allowed the Clickteam reader cicdec, 2026-11-23; answered, TOOLCHAIN "Third-party readers"). Exchange pass 2026-11-23: S-016 answered, mis_tool `script_class`, R-029 partly answered by the lab. File tools 2026-11-23: mis_tool vehicle re-encode fixed and canonical check (994 .mis: 805 SAME, 3 NONCANON community), veh tool 88/88, rec walker 55/56 Starsiege recordings; lab R-032, R-033. (The `if (x)` question: R-028 answered by the lab 2026-11-22, all nine cases as §6 said; closed.)
**Owner's decisions of the second review (2026-11-22: "I agree with all of your suggestions", on the four questions put to him; done the same session):** (1) the guard hook protects the lab's folders too (`.claude/hooks/other_projects.txt`, two deny lines in `.claude/settings.json`; `hook_test_projects.py` all 41); (2) `docs/TOOL_INDEX.md` is in the export as the catalogue of our tools; (3) note N-003 told the scripting project that its 38 tools and 8 notes equal to ours are frozen copies and a fault in one is a request to us; (4) **the class order stays as confirmed: L-007 does not move a class up**, its fields come as the order runs. No share of a session was fixed for requests: X1's stop rule bounds each one.
**Decisions in force since 2026-11-21 (full words: `CLAUDE.md`, exchange README rules 12-13, PROGRESS_LOG "STATUS decisions paragraph, moved 2026-11-22"):** improvements to the binary only after the reconstruction; any compiler may be run; toolPlugin is `functional`, out of the relink; a note to the others needs the owner's word; one writer per run table (the lab); exe questions are answered here from retail 1.000; **the parallel run waits, do not raise it**; guard hooks change only on his word (a read of a protected path: `.replace()` on the next line); class order confirmed; IDA Free shelved; exes may be requested through the exchange.
**Owner reminders:** remove the old `starsiege-re-workflow` skill from the claude.ai account; a Dynamix `.map`/`.tds`/`.lib`/`.obj` or a DLL exporting C++ names would give real 1999 signatures (a Borland demangler for Ghidra: `github.com/earthsiege2/ghidra-borland-demangler`); a patched Borland C++ 5.02 is the only other compiler that could still matter for retail (`TOOLCHAIN.md`); any compiler may be asked of you.
