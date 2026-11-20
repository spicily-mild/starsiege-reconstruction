# Status (the file a new session reads first; under 60 lines; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-20, eighteenth session: review and clean-up, no new matched bytes).** Machine: Windows 11 PC, WSL2 Ubuntu 24.04
(`docs/WSL2_SETUP.md`). Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED, 355 swapped files, identical to
retail outside `.reloc` (log `work/check_full.log`). Both repos committed, nothing pushed. Nothing in progress. This session
(PROGRESS_LOG eighteenth): plan re-ordered (Starsiege-only code is the main line), `docs/WORK_PACKAGES.md` and this file rewritten,
new skill `starsiege-only`, tools `file_bounds.py`, `second_tier.py`, `script_index.py` (`docs/TOOL_INDEX.md`), `make_brief.py`
starts at the constructor, twin job files and results now kept in `recon/twins/`, agent `splitter` deleted.
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions).
**No session count (owner, 2026-11-20): the end state (WORK_PACKAGES Z1) starts when the owner says so.** Tokens, not time, are the limit: stop a puzzle at its stop
rule, repetitive work to ONE cheap agent at a time, read tool output as summaries. File-loss risks come before tokens.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 396 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-20 18:02, 397 swapped files): PASS, identical outside .reloc
- from source: 397 files: 1211108 B = 43.65% of game code, 175585 B = 41.92% of game data from source
- status table: functions: functional 61, lib 701, matching 6989, unstarted 6568
- status table: BYTES matching: 1211712 of 2774280 reconstructable (43.677%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-18): EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-20): recon files 243 functions, 62140 B; twins (same shape) 100 functions, 5733 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 150, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Owner's decisions of 2026-11-20:** Starsiege-only code is the main line; the second tier is reported; at the token limit the
widest readable coverage of Starsiege-only code (names, layouts, behaviour) comes before the last points of the headline.
**Seven rules added to `CLAUDE.md` on 2026-11-20** (one order of work, STATUS instead of HANDOFF.md, when a Starsiege-only class is
closed, nothing only in `work/`, tools get a gate and a stop rule, cheapest model that works, budget; the session counter was removed by the owner later that day).
**Role (owner, 2026-11-19):** this project is the reconstruction agent only, one of three peers. Do not plan or set rules for the
other two; answer their requests (`docs/COLLABORATION.md`); decisions about all three are the owner's.
**Hardware (owner deferred the test; do not raise it unless new corruption appears):** this PC flips bits now and then. Copies
count only after a read-back from disk (skill `verified-copy`); if `check_state` fails without a code change, run it once more.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
1. **S1 Starsiege-only main line** (skill `starsiege-only`): `class_queue.py`, `make_brief.py CLASS`, decide the file bounds
   (the brief's "File extent" is a lower-bound hint), layout, whole file, partial swaps. Per function two rounds, then go on.
   Done 2026-11-20: SaveGame (closed: p1+p2 swapped, whole file 59/60 exact + 1 functional, waits on loadSlotFile 0x556b4c
   registers); Weapon (two passes, 20 parts in, +3,192 B; open: applyList/canFire/fire/trigger/fireGroup at stop rule, unwritten
   Weapon functions and WeaponArrayMountEvent, PROGRESS_LOG nineteenth). S1 parts go to ONE `matcher` agent on sonnet (pilot
   passed), each part re-checked by the lead. Vehicle orders: 6 parts in (+2,512 B; 15 functions open). InputConfig: whole file exact, blocked by the Vector<const char*> communals (trap 18, retail copy later in link order). HUD meters: 15 parts in (+7,340 B); open: HudDlgChat, HudDlgPrefPopUp, the ctors (whole classes), big onRenders.
   Next class: `class_queue.py` (ESPluginInstance, HUD dialogs, Tank).
2. **S2 missing-code scan: DONE 2026-11-20, no missing code** (`scripts/missing_code_scan.py`, PROGRESS_LOG nineteenth).
3. **TW twin integration** (paused at about 210 tokens/B): classes A 57 runs, B 22, C 8; one cheap agent;
   recipe `.claude/skills/starsiege-only/twin-integration.md`.
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **PK parked puzzles** (simGuiFancyList 43/50, simVolumetric 35/40, toolPlugin, shellOpenPlugin): after S2, only with a new idea.
6. **Z1 end state** when the owner says so. Filler: B3 back-ports, cheap list §4a (two items there are marked blocker/multiplier).

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` (read-only), `data/patches`, `data/archive`, `data/pick`,
`data/iso`, `data/extract` (read-only), the snapshots and their indexes (`data/inbox_*`), `data/inbox_picks/`, bad copies kept as
evidence (`work/bitflip_evidence/`); `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up. The other two projects:
`/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation` (never written by this project;
guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Exchange:** never cite `tables/from_scripting_ingame_results.csv` columns `statement`/`result` (owner: wrong in that first run;
`got`/`evidence` are right). A-002 answered, stays `open` until the archive marks it. Export refreshed 2026-11-20. Run
`python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction` before a handoff.

**Pending owner questions ((1) deferred by the owner on 2026-11-20: do not raise them until the owner does):** (1) A backup location off this disk: then `scripts/backup_data.py DEST` for the 10 GB of inputs and
the bundles; everything is on one physical disk of a PC that flips bits.
(3) IDA Free decompiler output for retail 1.000 as a second opinion (it uses Hex-Rays' cloud: owner's call)?
**Owner reminders:** any other Borland C++ 5.0x build (5.01, a patched 5.02) or optimizer notes would let us test the open
register/stack cases (`TOOLCHAIN.md`, section "Is the compiler right for the hard cases?"). Remove the old `starsiege-re-workflow` skill from the claude.ai account.
