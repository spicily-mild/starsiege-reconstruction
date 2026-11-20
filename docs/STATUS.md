# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-19, sixteenth session).** Machine: Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full`: ALL CHECKS PASSED, 284 recon files, identical to retail outside `.reloc`
(log `work/check_full.log`). Both repos committed, nothing pushed. Nothing in progress. This session (PROGRESS_LOG sixteenth (1)-(5)):
p_rastdc/p_scane swapped (owner: mask the 1999 linker leftovers, `tables/linker_leftovers.csv`, 6,201 B masked; 6,742 B of the exe
are not compared in all: 541 + 6,201), simInteriorShape swapped (BCC32 emits template functions in class-instantiation order,
BORLAND_QUIRKS O4), Starsiege-only queue and briefs (`class_queue.py`, `make_brief.py`), GuiFancyList pilot (41 of 50 functions
exact, parked: whole file only), missing function starts fixed (918 extra starts), `session_start.py`. Matching 41.145% -> 42.415%.
**Twin jobs (cheap agents, one at a time, owner 2026-11-19):** 6 of 12 jobs done + sonnet pass on the leftovers: 106 of 127 functions SAME-SHAPE (verified, in recon/twins,
not integrated; PROGRESS_LOG sixteenth (10), (11)). Tools: `twin_jobs.py`, `try_func.py`, `twin_verify.py`, agent `twin-matcher`.
**Session start in ONE command:** `python3 -I scripts/session_start.py` (figures, last check, parked, exchange, queues, questions).
Untracked, untouched Tribes copy: `recon/dnet/code/NullNet.cpp`.
**Role (owner, 2026-11-19): this project is the reconstruction agent only (the binaries), one of three peers; the archive handles
lost media, the scripting project is a tool for making projects within the original game. Do not plan or set rules for them; answer
their requests and serve file requests; decisions about all three are the owner's.** Exchange rules 1 and 8 were corrected by the
owner: everything is available to all three, read in place or copied (same machine); only nothing from `tribes/`/`recon/` leaves it.
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 354 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-20 11:03, 355 swapped files): PASS, identical outside .reloc
- from source: 355 files: 1190384 B = 42.91% of game code, 175585 B = 41.92% of game data from source
- status table: functions: functional 60, lib 701, matching 6828, unstarted 6728
- status table: BYTES matching: 1190932 of 2774280 reconstructable (42.928%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 149, same order as retail: 148
<!-- figures:end -->
Milestones: M0, M2, M4 met; M5 in progress; **M5b (Starsiege-only pilot) met** (E1, PROGRESS_LOG).

**Session start (two commands besides the check):** `python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction`
(new drops, requests open for us; if any: skill `inbox-intake` step 6). Everything about the other projects: `docs/COLLABORATION.md`.

**Hardware (owner deferred the test, 2026-11-19; do not raise it unless new corruption appears):** this PC flips bits now and then
(eight events in one day, always bit 5 or 6 of a byte; `THREE_PROJECTS.md` §10a). So: copies and unpacks count only after a read-back
from disk (skill `verified-copy`); keep originals; if `check_state` fails without a code change, run it once more before investigating.

**Token budget (owner, 2026-11-19): about 10 sessions left; tokens, not time, are the limit.** Spend on matched bytes; stop a puzzle
at its stop rule; cheap items go to a cheaper subagent model; read tool output as summaries. File-loss risks come before tokens.

**Owner's standing instructions (also in `CLAUDE.md`).** Retail 1.000 is the only target; 1.004 work is paused until 1.000 is
complete. Small chunks (one result, full check, commit). High-value targets first (`scripts/next_targets.py`); cheap work from
`WORK_PACKAGES.md` §4a when asked. Layouts from retail evidence; guessed names marked and logged. Tribes is the main reference for
intent (nothing from `tribes/` or `recon/` leaves the machine). Multi-agent runs only on the owner's opt-in (skill `parallel-run`).

**Parked:** `python3 -I scripts/swaps.py list` (reasons in `tools/swaps.txt`; `session_start.py` prints them).

**Next (in order; value = retail bytes per token; repetitive work goes to ONE cheap agent at a time, owner 2026-11-19).**
1. **Twin jobs: DONE** (01-12, sonnet passes left1, left2): **192 of 237 functions SAME-SHAPE, verified** (PROGRESS_LOG seventeenth (1)).
   Leftovers are register-choice cases (BORLAND_QUIRKS kind); no further pass planned. New batch: `twin_jobs.py`, then `twin_leftovers.py`.
2. **Integrate the twin matches** (A left: about 57 runs, 1.7 KB): recipe `work/twins/integrate.md`, one agent at a time (haiku).
   Done: pilot + batches 1-4 (70 runs, +5,068 B; PROGRESS_LOG seventeenth (5); PROGRESS_LOG seventeenth (2), (3); results `work/twins/integrate_results.csv`).
   Left (`twin_classify.py`): class A about 57 runs / 1.7 KB, B (vptr stores) 22 / 1.7 KB, C (literals) 8 / 2.5 KB. Skips: 0x4d74c8 (trap 17), 0x500820, 0x501460, 0x4e7718, 0x5649a4, 0x423234; not verified, do not integrate: 0x4c4fb0, 0x40a1ac.
   Batches paused: about 210 tokens per byte now; B/C runs need a new technique (vtable externals, aligned literal pools).
3. **GuiFancyList (43 of 50, parked again 2026-11-20):** onPreRender, onMouseUp fixed (C27); left: onMouseDown (pt.y edi vs eax, 2 rounds),
   scrollSelectionVisible (1 round), findColumnHit, onRender, renderColumn, onRenderColumnHeader, resizeChildren. Only with a new idea.
4. **E1b PlayerManager whole file (about 36 KB):** processEvent 97.1% -S, 79 B longer: spill choices (C25). Nested ifs (C27) tried
   2026-11-20: no change. Needs a C25 model first (`scripts/probes/ra_tests`); missionStart still open.
5. **simVolumetric (35/40), toolPlugin (C10)** (simCoordDB DONE 2026-11-20): parked puzzles; only with a new idea.
6. **New Starsiege-only classes:** `class_queue.py`, `make_brief.py CLASS` (fix first: the brief must find the real file bounds,
   ctor via the vtable xref and the file's data block; GuiFancyList ran 0x4f7804-0x4fa8c4, not the class run).

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`,
`data/extract` (read-only), the two snapshots and their indexes (`data/inbox_*`), picks from the inbox and the archive project
(`data/inbox_picks/`), bad copies kept as evidence (`work/bitflip_evidence/`); `ghidra/proj_retail` (retail, use this). The other two
projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation` (never written by this project;
guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Exchange:** `from_scripting/ingame_results.csv` (R-004, first in-game test run on 1.004) imported as
`tables/from_scripting_ingame_results.csv`. **Owner, 2026-11-19: in this first run only the logs (`got`, `evidence`) are right; the
`statement`/`result` interpretations are often wrong** (the test script made wrong assumptions; the owner is correcting it).
Never cite those two columns as evidence; wait for the corrected run. A-002 answered (rules 1 and 8); it stays `open` until the
archive project marks it. Requests can arrive mid-session: run `exchange_check.py` again before a handoff.

**Pending owner questions:** (1) a backup location off this disk (the owner will name one; then `scripts/backup_data.py DEST` for the
10 GB of inputs and the bundles); push policy unchanged (nothing pushed). (2) Report a second tier "function-exact, not integrated" (about 88 KB in parked files, plus the twin matches)?
(3) At the token limit: highest percentage or widest readable coverage of Starsiege-only code? (PRESERVATION_PLAN §5).
(4) ANSWERED 2026-11-19: mask. (5) ANSWERED/DONE: BSim runs locally (HARNESS.md): 534 unstarted functions (33.9 KB) have a matched twin; next: try a batch of them cheaply (`scripts/sibling_finder.py`). (6) IDA Free decompiler output for retail 1.000 as a second opinion (it uses Hex-Rays' cloud: owner's call)? Sierra numbers in the patch readmes: ANSWERED, keep.
**Owner reminders:** any other Borland C++ 5.0x build (5.01, a patched 5.02) or optimizer notes would let us test the open
register/stack cases (TOOLCHAIN.md, last section). Remove the old `starsiege-re-workflow` skill from the claude.ai account (no replacement needed there: THREE_PROJECTS §2, 8).
**Disk:** about 925G free.
