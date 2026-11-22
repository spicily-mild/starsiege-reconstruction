# Status (the file a new session reads first; under 60 lines; figures only through `python3 -I scripts/status_update.py`)

**State (2026-11-22, end of the twenty-fourth session: the owner's links checked (evidence intake), material for after the goal, a second compiler; no file added to the relink, figures unchanged).**
Machine: Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`). Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED,
`PREP: 0 of 487 swaps fail`, identical to retail outside `.reloc` (handoff check). Both repos committed and bundled, nothing pushed, no agent
running. This session (PROGRESS_LOG twenty-fourth): eight links of the owner checked (31 GitHub repositories and one site); five new Dynamix tool binaries (`dBshow.exe`: an engine build of Sep 1998); **C++Builder 3 (bcc32 5.3) installed as `C:\CB3` beside `C:\BC5`** (`TOOLCHAIN.md`): it made the five 1998-banner pre-releases and `dBshow.exe`; retail is the stock 5.02 we have (5.0 and 5.01 ruled out; census of all swapped files: none is a 5.3 build, `tables/compiler_census.csv`); **quirk C10 settled as compiler state**, toolPlugin's two functions are `functional` (owner); **`scripts/probes/source_check.py FILE`: a second oracle for stuck functions** (the five of simVolumetric and the seven of simGuiFancyList are source matters); `docs/AFTER_RECONSTRUCTION.md` and `tables/memstar_sites_retail.csv` collect material for improving the binary after the goal.
Carried over: **the two traces for the scripting project were NOT done** (the session went to the owner's links; still first in Next); **workflow `starsiege-classruns` and its items are ready, not launched** (skill `parallel-run` section 7; `recon/notes/classruns_2026-11-22_args.json`:
wave 1 = 8 class runs, wave 2 = 5); lead at the stop rule: Vehicle manager reloads.
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions).
**Tokens, not time, are the limit:** stop a puzzle at its stop rule, ONE cheap agent at a time, read tool output as summaries.
File-loss risks come before tokens. The lead cannot see an agent's token use: the owner's usage page is the only measure.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 486 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-22 16:05, 487 swapped files): PASS, identical outside .reloc
- from source: 487 files: 1262313 B = 45.50% of game code, 177769 B = 42.44% of game data from source
- status table: functions: functional 65, lib 701, matching 7252, unstarted 6820
- status table: BYTES matching: 1263016 of 2774280 reconstructable (45.526%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-22): recon files 232 functions, 65538 B; twins (same shape) 94 functions, 4973 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 151, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Owner's decisions and rules (2026-11-20, full text in `CLAUDE.md`):** Starsiege-only code is the main line; widest readable coverage before the last points of the headline; one order of work (here); a class is closed at exact / functional / stop rule; nothing only in `work/`; tools get a gate and a stop rule; cheapest model that passed a pilot (`matcher` sonnet, `verifier` haiku); no session count.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk (skill `verified-copy`); if `check_state` fails without a code change, run it once more.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).** **First, next session (owner, 2026-11-22: "The trace is for the next session"; not done in the twenty-fourth; the `Control::` one is now request S-009, and 8 changed exchange files wait for skill `inbox-intake`):** answer the scripting project's two traces that sit in byte-exact code (the `<S#>` text tag, retail 0x5b7710; how `Control::*` finds a control, 0x5c1584 / 0x5c114c; table in `EXCHANGE_REQUESTS.md`) as behaviour in `SCRIPT_FACTS_FROM_RECON.md`, export; the other three (setChannel, isSafe, whole-squad order) come with their class runs.
1. **S1 Starsiege-only main line** (skill `starsiege-only`): `class_queue.py`, `make_brief.py CLASS` (its "Twin code" and "Script
   evidence" sections), a first look at the bounds, ONE fresh sonnet `matcher` per run of about 10 KB (the prompt gives only the
   target and what is known of the bounds), then `accept_run.py NAME`, `--merge`, the full check, `--post`. State of every file
   worked and what is left in it: `tables/class_runs.csv`. **Parallel run: waits (owner, 2026-11-22: "Wait for parallel run for now"; do not raise it).** When he calls it: `Workflow starsiege-classruns` with
   wave 1 of the args file (regenerate the briefs first), wrap-up as in skill `parallel-run` section 7. **Class order (confirmed by the owner, 2026-11-21):** StaticShape and Vehicle each had one pass over every range (2026-11-21/22;
   what is left per file: `tables/class_runs.csv`, `tables/blockers.csv`); next: SSTimerSet /
   Damage / ESDamage, ESCSDelegate (ping reply hint: PROGRESS_LOG 2026-11-22, "Check the rest"), StaticInterior, SimCameraWaypoint group, ESNavMarker, PlayerPacketStreamClient; then the GUI
   screens (HudManager, GuiVehCustController, JoinDelegate, Recruit/Host, WaitRoom, Options, InputConfig delegates). Later or
   blocked: the Herc files 0x49c4c4-0x4a1bfc (float code), the HUD dialogs (need a TextEdit control). GuiProfilePack: `recon/twins/small01.cpp`.
2. **PK blockers** by `tables/blockers.csv` (delinker rules done 2026-11-21). Tank `processEvent` done 2026-11-22. Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). Literal alignment (Herc camera, StaticShape/Vehicle literal owners), register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). toolPlugin is closed (`functional`). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them. With it **T1** (status rows partly in swapped code: the headline under-counts them).
6. **Z1 end state** when the owner says so. Filler: B3 back-ports (one Tribes file left: MainPlayerManager).

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `data/inbox_picks/`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation`, `/home/olli/claude/starsiege-lab` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Exchange (2026-11-22):** four members; the lab (`from_lab/`, ids L-..) tests in the game (FINDINGS.md, LAB_REPORT_<date>.md read in place; tables
`tables/from_lab_*`). Open requests both ways are printed by `session_start.py` (no list is kept here): ours by addressee, theirs, and those we
answered that the asker has not closed. A table is imported from the project that makes it (run tables: the lab). Exes may be requested (owner).
**Pending owner questions:** (1, deferred by the owner on 2026-11-20: do not raise it until the owner does) a backup location off this disk, then `scripts/backup_data.py DEST`. (2) Pass two notes through the exchange? The packer fault of the community `vol` tool (to scripting and lab) and the history of the community exe (to the archive); PROGRESS_LOG twenty-fourth.
**Owner's decisions 2026-11-22 (twenty-fourth session, his words):** improvements to the binary come "after our reconstruction is complete": material is collected in `docs/AFTER_RECONSTRUCTION.md` as it is met. "You can run whatever compilers you keed as needed, ask for any compiler you dont have if you ever need another" (both rules in `CLAUDE.md`). toolPlugin's two C10 functions: "Your recommendation" = recorded as `functional`, the file stays out of the relink. **Twenty-third session:** "One writer per run table" (exchange README rule 12: the lab publishes its run tables, nobody re-publishes them; we import from the lab). "Requests answered from retail 1.000 for now", confirmed later the same day: "Question 2 answer is use retail 1.000" (README rule 13: exe questions of the other projects come here as requests; small ones are answered as they come, one that needs a whole class joins the class order of Next 1; the scripting project's seven traces are located in `EXCHANGE_REQUESTS.md`, three sit in byte-exact code). "Wait for parallel run for now": do not raise it again; S1 goes on with ONE agent at a time. "Please fix the guard hook issue": done (only the mode argument of `open()` decides; HARNESS twenty-third; `hook_test_projects.py` all 35, `hook_test.sh` 34 ok). The guard still refuses a read of a protected path with a string `.replace()` on the same statement: left as it is, "use the workaround to do the replace on the next line from now on". **Earlier that day:** "Fix the guard hook issues": done (HARNESS twenty-second; both hook test suites pass). **Owner's decisions 2026-11-21:** class order in Next item 1 confirmed; IDA Free shelved; small-function pilot run (haiku missed: WORK_PACKAGES §4a). 2026-11-21/22: executables may be requested via the exchange; multipliers worked; the original Dynamix VOL tools are already held. 2026-11-22: yes to the 3Space 2 / 2.5 binaries (R-027; triage with pe_triage.py when picks arrive).
**Owner reminders:** remove the old `starsiege-re-workflow` skill from the claude.ai account; a Dynamix `.map`/`.tds`/`.lib`/`.obj` or a DLL exporting C++ names would give real 1999 signatures (a Borland demangler for Ghidra: `github.com/earthsiege2/ghidra-borland-demangler`); a patched Borland C++ 5.02 is the only other compiler that could still matter for retail (`TOOLCHAIN.md`); any compiler may be asked of you.
