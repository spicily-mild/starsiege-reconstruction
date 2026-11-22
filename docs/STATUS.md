# Status (the file a new session reads first; under 60 lines; figures only through `python3 -I scripts/status_update.py`)

**State (2026-11-22, twenty-third session: review of plans, exchange, tools, skills; no reconstruction work, figures unchanged).**
Machine: Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`). Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED,
identical to retail outside `.reloc`, figures below. Both repos committed and bundled, nothing pushed, no agent running. This session
(PROGRESS_LOG twenty-third): goals restated per project (`PRESERVATION_PLAN.md` §0), the four ways work was doubled through the exchange
and their fixes (`COLLABORATION.md` §1: one writer per table, `--find` before asking or building, game runs asked of the lab, answered
requests counted apart); requests re-addressed and closed; new `scripts/doc_refs.py`; briefs carry the lab's findings ("Game evidence").
Carried over: **workflow `starsiege-classruns` and its items are ready, not launched** (skill `parallel-run` section 7; `recon/notes/classruns_2026-11-22_args.json`:
wave 1 = 8 class runs, wave 2 = 5); leads at the stop rule: Vehicle manager reloads, C10 (`scripts/probes/c10_context.py`).
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions).
**Tokens, not time, are the limit:** stop a puzzle at its stop rule, ONE cheap agent at a time, read tool output as summaries.
File-loss risks come before tokens. The lead cannot see an agent's token use: the owner's usage page is the only measure.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 486 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-22 12:17, 487 swapped files): PASS, identical outside .reloc
- from source: 487 files: 1262313 B = 45.50% of game code, 177769 B = 42.44% of game data from source
- status table: functions: functional 63, lib 701, matching 7252, unstarted 6822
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

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
1. **S1 Starsiege-only main line** (skill `starsiege-only`): `class_queue.py`, `make_brief.py CLASS` (its "Twin code" and "Script
   evidence" sections), a first look at the bounds, ONE fresh sonnet `matcher` per run of about 10 KB (the prompt gives only the
   target and what is known of the bounds), then `accept_run.py NAME`, `--merge`, the full check, `--post`. State of every file
   worked and what is left in it: `tables/class_runs.csv`. **Parallel run (owner, 2026-11-22: prepare extra agents for bulk work):** on the owner's go, `Workflow starsiege-classruns` with
   wave 1 of the args file (regenerate the briefs first), wrap-up as in skill `parallel-run` section 7. **Class order (confirmed by the owner, 2026-11-21):** StaticShape and Vehicle each had one pass over every range (2026-11-21/22;
   what is left per file: `tables/class_runs.csv`, `tables/blockers.csv`); next: SSTimerSet /
   Damage / ESDamage, ESCSDelegate, StaticInterior, SimCameraWaypoint group, ESNavMarker, PlayerPacketStreamClient; then the GUI
   screens (HudManager, GuiVehCustController, JoinDelegate, Recruit/Host, WaitRoom, Options, InputConfig delegates). Later or
   blocked: the Herc files 0x49c4c4-0x4a1bfc (float code), the HUD dialogs (need a TextEdit control). GuiProfilePack: `recon/twins/small01.cpp`.
2. **PK blockers** by `tables/blockers.csv` (delinker rules done 2026-11-21). Tank `processEvent` done 2026-11-22. Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). Literal alignment (Herc camera, StaticShape/Vehicle literal owners), register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`; test: a Borland C++ 5.01, R-007), simVolumetric, toolPlugin (C10). A stuck function: skill "When a function is stuck".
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
**Pending owner questions:** (1, deferred by the owner on 2026-11-20: do not raise it until the owner does) a backup location off this disk, then `scripts/backup_data.py DEST`. (2) **Go for the parallel run** (wave 1, eight sonnet agents; a deadline if it should be time-boxed). (3) **Two things about the other projects, yours to decide (I set no rules for them):** (a) one writer per run table: `ingame_results.csv` comes from the lab and the scripting project (TWICE in the checker), and four tables the lab makes (`command_sweep`, `var_defaults*`, `message_checks`, `ted_bare_names`) are published only by the scripting project; should the lab publish all its run tables and the scripting project stop re-publishing them? (b) the scripting project's seven open exe traces (its NEXT_STEPS §2, 1.004 addresses: setChannel, isSafe, `<S#>`, whole-squad order, `Control::` lookup, ...) touch classes on our S1 list: stay small readings there (decision 2 of 2026-11-19), or come to us as requests answered from retail 1.000?
**Owner's decision 2026-11-22:** "Fix the guard hook issues": done (HARNESS twenty-second; both hook test suites pass). **Owner's decisions 2026-11-21:** class order in Next item 1 confirmed; IDA Free shelved; small-function pilot run (haiku missed: WORK_PACKAGES §4a). 2026-11-21/22: executables may be requested via the exchange; multipliers worked; the original Dynamix VOL tools are already held. 2026-11-22: yes to the 3Space 2 / 2.5 binaries (R-027; triage with pe_triage.py when picks arrive).
**Owner reminders:** any other Borland C++ 5.0x build (5.01, a patched 5.02) or optimizer notes would let us test the open register/stack cases (`TOOLCHAIN.md`); remove the old `starsiege-re-workflow` skill from the claude.ai account; a Dynamix `.map`/`.tds`/`.lib`/`.obj` or a DLL exporting C++ names would give real 1999 signatures (a demangler is only worth getting then).
