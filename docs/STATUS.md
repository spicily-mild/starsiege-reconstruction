# Status (the file a new session reads first; under 60 lines; figures only through `python3 -I scripts/status_update.py`)

**State (2026-11-22, end of the twenty-sixth session: requests S-009 and L-007 answered (L-007 in part), cheap items, two class runs: SSTimerSet whole, Damage part 1 and ESCSDelegate part 3 swapped).**
Machine: Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`). Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED,
`PREP: 0 of 490 swaps fail`, identical to retail outside `.reloc` (handoff check). Both repos committed and bundled, nothing pushed, no agent running, nothing in progress.
This session (PROGRESS_LOG twenty-sixth): S-009 answered (`SCRIPT_FACTS` §8-9); `scripts/mis_tool.py` for the lab (75 of 75 `.mis` byte for byte, places of 4,226 objects, vehicles with pilot id); R-021 closed, two claims corrected, R-028 to the lab (the `if (x)` test, owner's word); 713 carried names replaced from the relink; Silent Thunder classes; T1 closed; class run `sstimer`: ssTimerSet.cpp and esDamage_p1.cpp swapped (vehicle headers now name the damage object Damage/ESDamage); class run `escs`: esCSDelegate_p3 swapped, p2 waits for a pin fix (toolchain question, blockers.csv); TWO-NAMES fixes prepared in `recon/notes/two_names_plan_2026-11-22.md` (three ready to apply).
Carried over from the twenty-fourth: C++Builder 3 (bcc32 5.3) is installed as `C:\CB3` beside `C:\BC5` and retail is the stock 5.02 (`TOOLCHAIN.md`); `scripts/probes/source_check.py FILE` is the second oracle for stuck functions; **the two traces and L-007 are NOT done** (Next item 0); workflow `starsiege-classruns` is ready, not launched (`recon/notes/classruns_2026-11-22_args.json`); lead at the stop rule: Vehicle manager reloads.
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions).
**Tokens, not time, are the limit:** stop a puzzle at its stop rule, ONE cheap agent at a time, read tool output as summaries.
File-loss risks come before tokens. The lead cannot see an agent's token use: the owner's usage page is the only measure.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 530 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-22 22:47, 531 swapped files): PASS, identical outside .reloc
- from source: 531 files: 1295002 B = 46.68% of game code, 184217 B = 43.98% of game data from source
- status table: functions: functional 66, lib 701, matching 7495, unstarted 6581
- status table: BYTES matching: 1295772 of 2774280 reconstructable (46.707%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-22): recon files 267 functions, 76159 B; twins (same shape) 84 functions, 4362 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 151, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Owner's decisions and rules (2026-11-20, full text in `CLAUDE.md`):** Starsiege-only code is the main line; widest readable coverage before the last points of the headline; one order of work (here); a class is closed at exact / functional / stop rule; nothing only in `work/`; tools get a gate and a stop rule; cheapest model that passed a pilot (`matcher` sonnet, `verifier` haiku); no session count.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk (skill `verified-copy`); if `check_state` fails without a code change, run it once more.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
0. **X1 requests of the other three** (open ones: `session_start.py`). S-009, S-011, L-009 answered (wait for the askers to close them; L-009: `SCRIPT_FACTS` §12); L-007 parts 1 and 2 done for the classes already run (`MIS_FORMAT.md`), terrain/volume file names too; StaticInterior done 2026-11-22 (`"interior"`); the rest (SimTrigger ...) with their class runs; R-028 (the `if (x)` test) waits for the lab. The other three traces (setChannel, isSafe, whole-squad order) come with their class runs.
1. **S1 Starsiege-only main line** (skill `starsiege-only`): `class_queue.py`, `make_brief.py CLASS` (its "Twin code" and "Script
   evidence" sections), a first look at the bounds, ONE fresh sonnet `matcher` per run of about 10 KB (the prompt gives only the
   target and what is known of the bounds), then `accept_run.py NAME`, `--merge`, the full check, `--post`. State of every file
   worked and what is left in it: `tables/class_runs.csv`. **Parallel run: allowed by the owner 2026-11-22 ("I'll allow more agents for this run"); wave 1 ran and was accepted the same day.** When he calls it: `Workflow starsiege-classruns` with
   wave 1 of the args file (regenerate the briefs first), wrap-up as in skill `parallel-run` section 7. **Class order (confirmed by the owner, 2026-11-21):** StaticShape and Vehicle each had one pass over every range (2026-11-21/22;
   what is left per file: `tables/class_runs.csv`, `tables/blockers.csv`); SSTimerSet / Damage / ESDamage done 2026-11-22 (ssTimerSet whole, esDamage_p1; p2 draft: blockers.csv); ESCSDelegate worked 2026-11-22 (p3 swapped; p2 waits for a pin fix, blockers.csv); StaticInterior done 2026-11-22; **wave 1 of the parallel run done 2026-11-22** (camwp, navm, ppsc, optdel swapped in part; joindel waits for pins; blockers.csv); **wave 2 done 2026-11-22** (all five GUI screens in part, joindel too, 531 files); next: the GUI screens left in blockers.csv need light headers or a delinker rule for ".sae" in tail parts (one multiplier for every GUI file), hudManager p1/p2 pins, the navm renames; then the next queue items (class_queue: skip the two mislabelled rows, WORK_PACKAGES 4a). Later or
   blocked: the Herc files 0x49c4c4-0x4a1bfc (float code; class_queue calls it "ESPluginInstance"), the HUD dialogs (TextEdit is swapped now; their queue row 0x4c5d2c-0x4cac64 is a type-descriptor block, WORK_PACKAGES §4a). GuiProfilePack: `recon/twins/small01.cpp`.
2. **PK blockers** by `tables/blockers.csv` (delinker rules done 2026-11-21). Tank `processEvent` done 2026-11-22. Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). Literal alignment (Herc camera, StaticShape/Vehicle literal owners), register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). toolPlugin is closed (`functional`). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them. T1 closed 2026-11-22 (no partly covered rows; the headline does not under-count).
6. **Z1 end state** when the owner says so. Filler: B3 back-ports (one Tribes file left: MainPlayerManager).

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `data/inbox_picks/`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation`, `/home/olli/claude/starsiege-lab` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Exchange (2026-11-22):** four members; the lab (`from_lab/`, ids L-..) tests in the game (FINDINGS.md, LAB_REPORT_<date>.md read in place; tables
`tables/from_lab_*`). Open requests both ways are printed by `session_start.py` (no list is kept here): ours by addressee, theirs, and those we
answered that the asker has not closed. A table is imported from the project that makes it (run tables: the lab). Exes may be requested (owner).
**Pending owner questions:** none open. (The `if (x)` question: R-028 answered by the lab 2026-11-22, all nine cases as §6 said; closed.)
**Owner's decisions of the second review (2026-11-22: "I agree with all of your suggestions", on the four questions put to him; done the same session):** (1) the guard hook protects the lab's folders too (`.claude/hooks/other_projects.txt`, two deny lines in `.claude/settings.json`; `hook_test_projects.py` all 41); (2) `docs/TOOL_INDEX.md` is in the export as the catalogue of our tools; (3) note N-003 told the scripting project that its 38 tools and 8 notes equal to ours are frozen copies and a fault in one is a request to us; (4) **the class order stays as confirmed: L-007 does not move a class up**, its fields come as the order runs. No share of a session was fixed for requests: X1's stop rule bounds each one.
**Decisions in force since 2026-11-21 (full words: `CLAUDE.md`, exchange README rules 12-13, PROGRESS_LOG "STATUS decisions paragraph, moved 2026-11-22"):** improvements to the binary only after the reconstruction; any compiler may be run; toolPlugin is `functional`, out of the relink; a note to the others needs the owner's word; one writer per run table (the lab); exe questions are answered here from retail 1.000; **the parallel run waits, do not raise it**; guard hooks change only on his word (a read of a protected path: `.replace()` on the next line); class order confirmed; IDA Free shelved; exes may be requested through the exchange.
**Owner reminders:** remove the old `starsiege-re-workflow` skill from the claude.ai account; a Dynamix `.map`/`.tds`/`.lib`/`.obj` or a DLL exporting C++ names would give real 1999 signatures (a Borland demangler for Ghidra: `github.com/earthsiege2/ghidra-borland-demangler`); a patched Borland C++ 5.02 is the only other compiler that could still matter for retail (`TOOLCHAIN.md`); any compiler may be asked of you.
