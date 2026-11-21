# Status (the file a new session reads first; under 60 lines; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-20, nineteenth session: the first session of Starsiege-only class runs).** Machine: Windows 11 PC, WSL2 Ubuntu
24.04 (`docs/WSL2_SETUP.md`). Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED, identical to retail outside
`.reloc` (log `work/check_full.log`), figures below. Both repos committed, nothing pushed. Nothing in progress. This session
(PROGRESS_LOG nineteenth, three entries: the work, the review, the pilots): SaveGame, Weapon, HUD meters, Vehicle orders, InputConfig
worked by ONE sonnet `matcher` at a time (42.928% -> 43.776%); S2 scan (no missing code); delinker later-communal rule; quirks
C28-C32; tools `missing_code_scan.py`, `names_from_recon.py`, "Script evidence" in `make_brief.py`; `tables/blockers.csv`.
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions).
**Tokens, not time, are the limit:** stop a puzzle at its stop rule, ONE cheap agent at a time, read tool output as summaries.
File-loss risks come before tokens. The lead cannot see an agent's token use: the owner's usage page is the only measure.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 421 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-20 22:40, 422 swapped files): PASS, identical outside .reloc
- from source: 422 files: 1222425 B = 44.06% of game code, 176505 B = 42.14% of game data from source
- status table: functions: functional 63, lib 701, matching 7088, unstarted 6973
- status table: BYTES matching: 1223056 of 2774280 reconstructable (44.086%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-20): recon files 237 functions, 62909 B; twins (same shape) 97 functions, 5670 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 150, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Owner's decisions and rules (2026-11-20, full text in `CLAUDE.md`):** Starsiege-only code is the main line; widest readable coverage before the last points of the headline; one order of work (here); a class is closed at exact / functional / stop rule; nothing only in `work/`; tools get a gate and a stop rule; cheapest model that passed a pilot (`matcher` sonnet, `verifier` haiku); no session count.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of three peers: do not plan or set rules for the other two; answer their requests (`docs/COLLABORATION.md`).
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk (skill `verified-copy`); if `check_state` fails without a code change, run it once more.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
1. **S1 Starsiege-only main line** (skill `starsiege-only`, section "Working a class with ONE agent"): `class_queue.py`,
   `make_brief.py CLASS` (read its "Script evidence"), a first look at the bounds, ONE fresh sonnet `matcher` per class (standing
   rules in `.claude/agents/matcher.md`: the prompt gives only the target), then the accept routine (parallel_wrap, full check,
   names, starts, blockers row). Herc head done 2026-11-20 (file 0x49aacc-0x49c4c4, 6 parts; the queue's "ESPluginInstance" run is the Weapon tail plus
   this file); Tank head done 2026-11-20 (0x42dafc-0x430918, 6 parts; a descriptor block at 0x4309e0-0x430b4c sits MID-file: Tank code follows it);
   Tank part 2 done (0x430918-0x432b00; file A ends 0x430bd0, file B 0x430bd0-0x432be8); file C tail done (0x435478-0x436f40, file end 0x436f40); file C head first pass done (2 parts; no data of its own, cut anywhere); left in Tank:
   file C head DIFFs and 7 unwritten functions 0x432e54-0x435110 (0x4316a4 3204 B unwritten in file B; 0x435e5c unpackUpdate 2472 B unwritten), the Herc file after 0x49c4c4 (float code, few strings), then the HUD dialogs (HudDlgChat, HudDlgPrefPopUp need a TextEdit
   control), Tank, StaticShape, and the files after InputConfig (0x40d548-0x40f5ec: toggled-system code, DatabasePlugin).
   Open in the classes worked: PROGRESS_LOG nineteenth (unwritten Weapon functions and WeaponArrayMountEvent, HUD constructors
   and big onRenders, 15 order functions).
2. **PK blockers** (new tool for them: `scripts/cpp_permuter.py`, gate 4/4; register-only cases do not move; pending: swap Herc::tick, see PROGRESS_LOG 2026-11-21) by `tables/blockers.csv`: all leads looked at on 2026-11-20 (twentieth session): Weapon `applyList` now
   functional (registers of one condition left), simVolumetric's 0x74 block placed beside `flagsGet()` (C33), toolPlugin and
   SaveGame `loadSlotFile` unchanged. Only with a new idea; the next new blocker rows come from S1 runs.
3. **TW twin integration** (paused; looked at again 2026-11-20): 119 runs, about 6.7 KB, class A only 28 B per run; 85 of them
   (5,127 B) lie inside the top-40 class runs, so twins now go in THROUGH class runs: `make_brief.py` lists a range's twin code
   (section "Twin code"). Separate twin runs only for the 34 outside any queued class, and only if their cost per byte drops.
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** when it helps the value work: file-end markers in `file_bounds.py` (multiplier), gate wording check, stale `tu_report.csv`.
6. **Z1 end state** when the owner says so. Filler: B3 back-ports.

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`; `simGuiHud2_p1` unparked 2026-11-20: `Vector<Hud::MeterType>`). Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `data/inbox_picks/`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other two projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Exchange (2026-11-20 pass):** R-012 `tables/from_scripting_mission_objects.csv` (fields per .mis class: use for Herc, Tank, StaticShape layouts) and R-013 `tables/from_scripting_console_vars.csv` done; R-004 open (no 1.000 run yet). never cite `tables/from_scripting_ingame_results.csv` columns `statement`/`result` (owner: wrong in that first run; `got`/`evidence` are right). A-002 answered, stays `open` until the archive marks it. Export refreshed 2026-11-20; new for scripting: `docs/SCRIPT_FACTS_FROM_RECON.md` (add script-visible behaviour a class run finds, then export). Before a handoff: `python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction`.

**Pending owner questions:** (1, deferred by the owner on 2026-11-20: do not raise it until the owner does) a backup location off this disk, then `scripts/backup_data.py DEST`. (2) answered 2026-11-20: IDA Free's cloud decompiler is fine (owner) -> cheap list item.
**Owner reminders:** any other Borland C++ 5.0x build (5.01, a patched 5.02) or optimizer notes would let us test the open register/stack cases (`TOOLCHAIN.md`); remove the old `starsiege-re-workflow` skill from the claude.ai account; a Dynamix `.map`/`.tds`/`.lib`/`.obj` or a DLL exporting C++ names would give real 1999 signatures (a demangler is only worth getting then).
