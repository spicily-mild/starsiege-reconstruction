# Status (the file a new session reads first; under 60 lines and under 9,000 bytes; figures only through `python3 -I scripts/status_update.py`)
**State (2026-11-23, end of the thirtieth session: third review (plans, tools, skills, the last session); relink unchanged, 579 files).**
Machine: Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`); RAM at default speed since the restart (XMP off, owner 2026-11-23). Committed and verified:
`tools/check_state --full`: ALL CHECKS PASSED, 579 files, identical to retail outside `.reloc`. Both repos committed and bundled, nothing pushed, no agent running.
This session (PROGRESS_LOG "thirtieth session"): where sessions spend tokens, measured (`scripts/session_review.py`); the session start hid the second open request (fixed);
findings go out unprompted (owner); L-011 answered (`SCRIPT_FACTS` §15); R-030, R-034..R-037 closed; the Dynamix-binaries index tool is now `toolbin_index.py`.
Before it (twenty-ninth): restart re-check clean, R-032 closed, GuiIRCView whole, hudManager p1-p6, quirk O3b; 47.961% -> 48.200%.
**Session start:** `tools/check_state --full > work/check_full.log 2>&1` in the background, then ONE command:
`python3 -I scripts/session_start.py` (figures, last check, parked files, exchange, queues, owner questions, the last session's token line).
**Tokens, not time, are the limit, and the context is the cost** (measured: reading the conversation again on every request was 61% to 81% of the last five long sessions).
`status_update.py` ends with the context size: when it says OVER (150k), tell the owner that a `/clear` pays and do the short handoff. A self-contained job of 30+ requests
goes to ONE agent (fresh context). A two-minute check runs in the foreground unless there is real work meanwhile; never end a turn only to wait (`WORK_PACKAGES.md` §1.7).
File-loss risks come before tokens. An agent's token use shows only on the owner's usage page.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 578 active, 3 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-23 17:13, 579 swapped files): PASS, identical outside .reloc
- from source: 579 files: 1336382 B = 48.17% of game code, 190389 B = 45.46% of game data from source
- status table: functions: functional 67, lib 701, matching 7766, unstarted 6325
- status table: BYTES matching: 1337204 of 2774280 reconstructable (48.200%); libraries (linked from the original .lib) 54008 B excluded
- tu_report (table of 2026-11-20): EXACT 4026 (686810 B), CALLS 235 (53388 B), DIFF 272 (149533 B), UNPLACED 765 (217547 B)
- second tier, function-exact but NOT in the relink (second_tier.py, 2026-11-23): recon files 279 functions, 77820 B; twins (same shape) 79 functions, 4235 B
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 151, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4, M5b met; M5 in progress. The headline counts only swapped files; never add the second tier to it.
**Role (owner, 2026-11-19):** the reconstruction agent only, one of four peers (scripting, archive, lab): do not plan or set rules for the others; answer their requests; who is asked what: `docs/COLLABORATION.md` §1.
**Hardware (owner deferred the test; raise it only on new corruption):** this PC flips bits now and then. Copies count only after a read-back from disk (skill `verified-copy`); if `check_state` fails without a code change, run it once more. After every commit the backup (it fails loudly on a corrupt object); `git fsck --full` on both repos at a handoff.

**Next (the only order of work; gate and stop rule of each id in `docs/WORK_PACKAGES.md` §3).**
0. **X1 requests of the other three** (open ones: `session_start.py`, never cut since 2026-11-23). FIRST: the drops of 2026-11-23 are imported but NOT read and not marked:
   the lab's FINDINGS on R-038 (parts 1-3), R-029 (server half), R-031 (a) still open, `from_lab/l007/` (its `.mis` tests of our tool), the archive's changed SERVICES and answers.
   Read them, correct `SCRIPT_FACTS` where a test disproves it, close our rows, then `exchange_check.py ... --mark`. L-007: container, vehicles and the classes already run are done
   (`MIS_FORMAT.md`); the other classes (SimTrigger ...) and the traces setChannel, isSafe, whole-squad order come with their class runs. A-007: `pe_triage.py` on each Dynamix exe as the picks land.
   Waiting for the askers to close: S-009, S-011, L-009, L-010, L-011. A finding another project may need: a note, sent without asking (owner, 2026-11-23).
1. **S1 Starsiege-only main line** (skill `starsiege-only`; parallel: skill `parallel-run` §7, workflow `starsiege-classruns`, the owner allows waves of five):
   `class_queue.py` (skip its two mislabelled rows: WORK_PACKAGES §4a), `make_brief.py CLASS`, bounds, one sonnet `matcher` per class, `accept_run.py`,
   ONE full check, `--post` BEFORE the recon commit (it harvests names only from uncommitted files). What is done, per file: `tables/class_runs.csv`; what waits: `tables/blockers.csv`.
   Next: the queue as `session_start.py` prints it, after a look at each run's bounds (a brief with far more functions than the queue's count runs into a shared block: cut it to
   its core, as for GuiIRCView (§4a); a Tribes name on a neighbour means there may be a Tribes file to port). GuiIRCListBox waits on onRender. Later or blocked: the Herc float file
   0x49c4c4-0x4a1bfc, the type-descriptor block 0x4c5d4c-0x4cac64 (not code).
2. **PK blockers** by `tables/blockers.csv` (delinker rules done 2026-11-21). From the waves (hudManager p1-p6 done 2026-11-23): the navm renames in vehicle_m5 (`recon/notes/lead_after_wave2_2026-11-22.md` item 5), simGuiHud.h hudSlot64(bool). Tank `processEvent` done 2026-11-22. Vehicle manager reloads: find what puts
   an inline helper's argument in eax (blockers.csv row). Literal alignment (Herc camera, StaticShape/Vehicle literal owners), register-only cases (SaveGame `loadSlotFile`, Weapon
   `applyList`), simVolumetric and simGuiFancyList (source matters by `scripts/probes/source_check.py`: test every spelling against retail AND the 5.3 pre-releases). toolPlugin is closed (`functional`). A stuck function: skill "When a function is stuck".
3. **TW twin integration:** paused as separate runs (28 B per class-A run); twins go in through class runs (brief "Twin code").
4. **E1b PlayerManager whole file** (about 36 KB): processEvent needs a model of quirk C25 first; missionStart open.
5. **Cheap list §4a** (WORK_PACKAGES): items marked blocker or multiplier as soon as the value work needs them. Multipliers now: the class_queue mislabels;
   (GUI tail literals: done 2026-11-23, quirk O3b); type-descriptor pins straight from the RTTI table (find_pins finds them by bytes only). T1 closed 2026-11-22 (no partly covered rows; the headline does not under-count).
6. **Z1 end state** when the owner says so. Filler: B3 back-ports (one Tribes file left: MainPlayerManager).

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`). Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.
**Where things are** (all git-ignored): `data/builds`, `data/cd_images` and `data/extract` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`, `data/inbox_*`, `data/inbox_picks/`, `work/bitflip_evidence/`; `ghidra/proj_retail` (retail, use this). `work/` is NOT backed up.
The other three projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation`, `/home/olli/claude/starsiege-lab` (never written by this project; guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).
**Exchange:** four members; `session_start.py` prints the open requests both ways (no list is kept here). Exes may be requested (owner).
**Pending owner questions:** none open.
**Decisions in force that `CLAUDE.md` does not hold (full words: exchange README rules 12-13, PROGRESS_LOG "STATUS paragraphs moved 2026-11-23"):** toolPlugin is `functional`, out of the relink; one writer per run table (the lab); exe questions are answered here from retail 1.000; **the parallel run waits, do not raise it**; guard hooks (they protect the three other projects' folders) change only on his word (a read of a protected path: `.replace()` on the next line); the class order stays as confirmed (L-007 does not move a class up); IDA Free shelved; third-party readers per tool (cicdec allowed).
**Owner reminders:** remove the old `starsiege-re-workflow` skill from the claude.ai account; a Dynamix `.map`/`.tds`/`.lib`/`.obj` or a DLL exporting C++ names would give real 1999 signatures (a Borland demangler for Ghidra: `github.com/earthsiege2/ghidra-borland-demangler`); a patched Borland C++ 5.02 is the only other compiler that could still matter for retail (`TOOLCHAIN.md`); any compiler may be asked of you.
