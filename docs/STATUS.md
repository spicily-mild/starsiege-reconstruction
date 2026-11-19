# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**Handoff (2026-11-19, end of the fourteenth session).** Machine: Windows 11 PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state: ALL CHECKS PASSED, 259 recon files, identical to retail
outside `.reloc` (log `work/check_full.log`). Both repos committed, nothing pushed; bundles in `/mnt/c/starsiege_backup/reconstruction/`.
Nothing in progress. **The fourteenth session changed no reconstruction code**: it reviewed the other two projects' material, set
up the three-project collaboration and fixed file-loss risks (PROGRESS_LOG fourteenth (1)-(14)). Reconstruction work resumes at "Next".
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 260 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-19 17:48, 261 swapped files): PASS, identical outside .reloc
- from source: 261 files: 1106382 B = 39.88% of game code, 132435 B = 31.62% of game data from source
- status table: functions: functional 59, lib 701, matching 5936, unstarted 6680
- status table: BYTES matching: 1107496 of 2774280 reconstructable (39.920%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 132, same order as retail: 131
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

**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin (quirk C10), simCoordDB (`DimensionList::findIntersections` another algorithm, helper 0x57d484),
  simObjectPersTags (1999 `SimLight` 352 B), shellOpenPlugin (trap 17), PlayerManager_wip (functional, waits for the whole file).

**Next (in order).**
1. `scripts/next_targets.py` back-ports with the method that worked in the thirteenth session (port_file `--init`, then for each DIFF/UNPLACED read
   what retail has at that address: absent functions, 1999 literals, layouts via `scripts/class_history.py` and an offsetof TU as in
   PROGRESS_LOG (6)): gOGLSfc, gOGLFn, gbase, NullNet (a different 1999 version), simLight (1999 352 B layout; also unblocks
   simObjectPersTags). Unchecked lead: `console/code/GRAM.CPP` (14,192 B at 0x5ceb04, generated like scan.cpp). Only about 14 KB of
   easy back-ports are left: see the plan evaluation, PRESERVATION_PLAN §5.
2. T1 (WORK_PACKAGES): split the status rows that lie partly in swapped code (largest 0x60bd00, which holds ts_matRender);
   rows covered by touching swapped files are already credited (+16,896 B, ssdiff.py).
3. E1b: processEvent register choice (quirk C25; PROGRESS_LOG thirteenth (1)) and missionStart's rotation; then the whole-file
   swap of PlayerManager.cpp (about 36 KB). Partial swaps are ruled out.
4. simVolumetric (35/40): the gap beside each BitSet16 local (PROGRESS_LOG thirteenth (3)).
5. Cheap list (WORK_PACKAGES §4a) only when the owner asks for cheap work; the console-table check, the parallel-run review and
   P1 step 3 are there now.
6. **New evidence, cheap to use:** Dynamix Borland builds of the shared engine arrived (R-005, `INBOX_REVIEW` §8): `missionlighting.exe`
   (Apr 30 1999, the nearest to retail) and Tribes 1.11 (Apr 2000) in `data/inbox_extract/trorbs/`; add them to `class_history.py` and
   compare engine functions of unmatched files against them before reconstructing (the backport skill's loop). From the other projects
   when it arrives (`exchange_check.py` at session start, `exchange_import.py`): other build candidates (R-014: early Tribes 1.0-1.11 first; identify with `evidence-intake`); trace names (R-003, appended as
   guesses); mission object fields (R-012, for class layouts and persist tags) and `$variables` (R-013, for naming globals). The scripting project's 18,829 command calls (`tables/from_scripting_command_calls.csv`)
   give real argument lists for the DatPlugin/ESBasePlugin command switches when Starsiege-only code is reconstructed.

**Where things are** (all git-ignored): `data/builds`, `data/cd_images` (read-only), `data/patches`, `data/archive`, `data/pick`, `data/iso`,
`data/extract` (read-only), the two snapshots and their indexes (`data/inbox_*`), picks from the inbox and the archive project
(`data/inbox_picks/`), bad copies kept as evidence (`work/bitflip_evidence/`); `ghidra/proj_retail` (retail, use this). The other two
projects: `/home/olli/claude/starsiege-scripting/starsiege`, `/home/olli/claude/starsiege-preservation` (never written by this project;
guard hook). Old machines: Linux PC 192.168.1.127, Windows PC `\\192.168.1.107\claude` (owner types the password; never store it).

**Pending owner questions:** (1) a backup location off this disk (the owner will name one; then `scripts/backup_data.py DEST` for the
10 GB of inputs and the bundles); push policy unchanged (nothing pushed). (2) Report a second tier "function-exact, not integrated"?
(3) At the token limit: highest percentage or widest readable coverage of Starsiege-only code? (PRESERVATION_PLAN §5).
**Owner reminders:** any other Borland C++ 5.0x build (5.01, a patched 5.02) or optimizer notes would let us test the open
register/stack cases (TOOLCHAIN.md, last section). Remove the old `starsiege-re-workflow` skill from the claude.ai account (no replacement needed there: THREE_PROJECTS §2, 8).
**Disk:** about 925G free.
