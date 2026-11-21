# Status (the file a new session reads first; under 60 lines; figures only through `python3 -I scripts/status_update.py`)

**State (2026-11-21, twenty-first session: Tank getEyeTransform swapped via C40 (tank_p2g); StaticShape, all three runs (twelve parts, plus processQuery); Vehicle files C and B and the back of A (twenty-six parts); delinker rules (outside communals, keep references: trap 17 solved), Tank 0x4336e8, shellOpenPlugin unparked; Vehicle file A head; every Vehicle range run once; 486 files, 45.494%. Before that, twentieth session: vehicle class runs, blockers, the cheap list, new tools; reviewed the same day).** Machine:
Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`). Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED,
identical to retail outside `.reloc`, figures below. Both repos committed and bundled, nothing pushed, no agent running. This
session (PROGRESS_LOG twentieth, with its review): Herc and Tank worked in six agent runs (three 1999 files each), 43.776% ->
44.241%; every PK blocker looked at once; the cheap list emptied; exchange requests R-016..R-021 written, three answered the same
day; tools `accept_run.py`, `cpp_permuter.py`, `table_lint.py`, `small_jobs.py`; quirks C33-C40; `tables/class_runs.csv`
(state per file worked); small-function pilot (haiku, no twin): 2 of 14, line not continued. Handoff check 2026-11-21: ALL CHECKS PASSED.
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions).
**Tokens, not time, are the limit:** stop a puzzle at its stop rule, ONE cheap agent at a time, read tool output as summaries.
File-loss risks come before tokens. The lead cannot see an agent's token use: the owner's usage page is the only measure.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 485 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-21 12:47, 486 swapped files): PASS, identical outside .reloc
- from source: 486 files: 1261432 B = 45.47% of game code, 177769 B = 42.44% of game data from source
- status table: functions: functional 63, lib 701, matching 7251, unstarted 6823
- status table: BYTES matching: 1262132 of 2774280 reconstructable (45.494%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-21): recon files 230 functions, 65490 B; twins (same shape) 94 functions, 4973 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 151, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Owner's decisions and rules (2026-11-20, full text in `CLAUDE.md`):** Starsiege-only code is the main line; widest readable coverage before the last points of the headline; one order of work (here); a class is closed at exact / functional / stop rule; nothing only in `work/`; tools get a gate and a stop rule; cheapest model that passed a pilot (`matcher` sonnet, `verifier` haiku); no session count.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of three peers: do not plan or set rules for the other two; answer their requests (`docs/COLLABORATION.md`).
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk (skill `verified-copy`); if `check_state` fails without a code change, run it once more.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
1. **S1 Starsiege-only main line** (skill `starsiege-only`): `class_queue.py`, `make_brief.py CLASS` (its "Twin code" and "Script
   evidence" sections), a first look at the bounds, ONE fresh sonnet `matcher` per run of about 10 KB (the prompt gives only the
   target and what is known of the bounds), then `accept_run.py NAME`, `--merge`, the full check, `--post`. State of every file
   worked and what is left in it: `tables/class_runs.csv`. **Class order (confirmed by the owner, 2026-11-21):** StaticShape (twin code, 182 mission-file rows; part 1 0x44ff74-0x4527d4 done 2026-11-21 (sshape1, 23 functions swapped), part 2 0x4527d4-0x454b74 done (sshape2, 7 functions swapped; inspectRead/Write exact, wait on the literals), part 3 0x454b74-0x457720 done (sshape3, 7 functions swapped); left: blockers.csv rows (unpackUpdate 4,124 B register allocation; literal owners wait for a whole-file swap)), Vehicle (the rest; base of Herc and Tank; methods 0x4679ec-0x481e10, about 107 KB, several files: file C 0x47f128-0x481e10 run 2026-11-21 (veh1, 4 functions swapped; unpackUpdate 5,668 B unwritten), file B tail 0x47c498-0x47f128 run (veh2, 14 functions swapped); file B head 0x47ae00-0x47c498 (veh3, 3 functions swapped; file B is 0x47ae00-0x47f128); file A tail 0x477cc0-0x47ae00 (veh4, 21 functions swapped; code ends 0x47a19c); file A middle 0x475220-0x477cc0 (veh5, 11 functions swapped); 0x4728fc-0x475220 (veh6, 2 functions swapped; 0x473b44 went in after the delinker rules of 2026-11-21); 0x4701c4-0x4728fc (veh7, 7 functions swapped); 0x46d6c4-0x4701c4 (veh8, 6 functions swapped); 0x46ab2c-0x46d6c4 (veh9, 9 functions swapped); head 0x466f1c-0x46ab2c (veh10, 13 functions swapped; file A starts at 0x466f1c, the constructor is 0x4670f8). Every range of Vehicle has had one run; left: the unwritten functions, the stop-rule ones (seven differ only in this->manager loads), the literal owners (a whole-file swap of A)) SSTimerSet /
   Damage / ESDamage, ESCSDelegate, StaticInterior, SimCameraWaypoint group, ESNavMarker, PlayerPacketStreamClient; then the GUI
   screens (HudManager, GuiVehCustController, JoinDelegate, Recruit/Host, WaitRoom, Options, InputConfig delegates). Later or
   blocked: the Herc files 0x49c4c4-0x4a1bfc (float code), the HUD dialogs (need a TextEdit control).
   GuiProfilePack (GUI tier) starts
   from the pilot's `recon/twins/small01.cpp` (2 of 14 functions same-shape).
2. **PK blockers** by `tables/blockers.csv`: every lead has had its look. Open by kind: the delinker rules are done (2026-11-21);
   now cheap: Tank `processEvent` 881 B (WeaponArrayMountEvent declaration; Tank 0x4336e8 went in); literal alignment (Herc camera 1,032 B waits on initShapeNodes; Herc initialize), register-only
   (SaveGame `loadSlotFile`, Weapon `applyList`, Tank `getEyePosition`: no source form or flag moves them; the open test is a
   Borland C++ 5.01 compiler, R-007), simVolumetric (0x74 block of a 1999 inline), toolPlugin (C10). A stuck function goes
   through `cpp_permuter.py` once before its stop rule (skill, "When a function is stuck").
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them.
6. **Z1 end state** when the owner says so. Filler: B3 back-ports (one Tribes file left: MainPlayerManager).

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `data/inbox_picks/`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other two projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Exchange (2026-11-21):** the lab (`/home/olli/claude/starsiege-lab`, `from_lab/`, ids L-..) is the fourth member since 2026-11-21: our exchange tools read it (L-001/S-005 answered); its findings are `from_lab/FINDINGS.md` and `LAB_REPORT_<date>.md` (read in place), tables imported as `tables/from_lab_*`; R-019 closed by the lab; R-023: lab fixed and imported; the scripting copy of `ingame_results.csv` (line 335) still refused until refreshed. Earlier: scripting answered R-016 (command sweep, three modes), R-017 (variable defaults), R-018 (a) on retail 1.000: `tables/from_scripting_command_sweep.csv`, `_var_defaults*.csv`, `_message_checks.csv`; `cs_command_reference_retail.csv` column `sweep_1000` is the ground truth for "does 1.000 know this command" (the static `name_in_1000` cannot see names built at run time). Open with scripting: R-004 (test map on 1.000), R-018 (b, c), R-019 callbacks, R-020 recordings, R-021 facts, R-022; with archive: R-005..R-011, R-015; archive's R-014 answered (`tables/from_archive_build_candidates.csv`: 39 leads by name, none pulled). Requests to us: A-002 answered (open until the archive marks it), A-003 done. Never cite `tables/from_scripting_ingame_results.csv` columns `statement`/`result` (owner: wrong in that first run; `got`/`evidence` are right). Before a handoff: `python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction`.

**Pending owner questions:** (1, deferred by the owner on 2026-11-20: do not raise it until the owner does) a backup location off this disk, then `scripts/backup_data.py DEST`.
**Owner's decisions 2026-11-21:** class order in Next item 1 confirmed; IDA Free shelved; small-function pilot run (haiku missed: WORK_PACKAGES §4a).
**Owner reminders:** any other Borland C++ 5.0x build (5.01, a patched 5.02) or optimizer notes would let us test the open register/stack cases (`TOOLCHAIN.md`); remove the old `starsiege-re-workflow` skill from the claude.ai account; a Dynamix `.map`/`.tds`/`.lib`/`.obj` or a DLL exporting C++ names would give real 1999 signatures (a demangler is only worth getting then).
