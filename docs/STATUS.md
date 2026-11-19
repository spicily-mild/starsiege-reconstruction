# Status (the file a new session reads first; keep it short; figures only through `python3 -I scripts/status_update.py`)

**HARDWARE WARNING (2026-11-19, not resolved): this machine produced silent corruption.** A 567 MB copy differed from its
source by one flipped bit, unchanged files hashed wrong once, and in the evening two test unpacks of 4.5 GB each wrote a 1.3 GB file
wrong (two flipped bits; `docs/THREE_PROJECTS.md` §10a): about one flipped bit per few GB written. **The owner deferred the memory test (2026-11-19): do not ask about it again until the owner brings it up.** Meanwhile: a copy counts only after
`scripts/index_verify.py` or `scripts/backup_data.py` read it back from the disk; never delete an original; read a file again before
calling it changed; if `check_state` fails without a code change, run it again before investigating.

**State (2026-11-19, fourteenth session, after the inbox review).** Machine: Windows PC, WSL2 Ubuntu 24.04 (`docs/WSL2_SETUP.md`).
Committed and verified: `tools/check_state --full` on the committed state: ALL CHECKS PASSED, 259 recon files, identical to retail
outside `.reloc` (log `work/check_full.log`). Both repos committed, nothing pushed; bundles in `/mnt/c/starsiege_backup`. Nothing
in progress (no uncommitted swaps line, no parked experiment). The fourteenth session changed no code so far (docs, tables, tools only).
<!-- figures:begin -->
Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):
- swaps.txt: 258 active, 4 parked | swaps_batch_wip.txt: 222 active, 3 parked
- last relink (2026-11-19 12:02, 259 swapped files): PASS, identical outside .reloc
- from source: 259 files: 1088254 B = 39.22% of game code, 132047 B = 31.53% of game data from source
- status table: functions: functional 59, lib 701, matching 5862, unstarted 6754
- status table: BYTES matching: 1089368 of 2774280 reconstructable (39.267%); libraries (linked from the original .lib) 54008 B excluded
- tu_report: EXACT 4025 (686804 B), CALLS 235 (53388 B), DIFF 270 (149368 B), UNPLACED 768 (217718 B)
- compile coverage: 307 of 372 Tribes files compile
- reloc pages fully inside recon files 127, same order as retail: 126
<!-- figures:end -->
Milestones: M0, M2, M4 met; M5 in progress; **M5b (Starsiege-only pilot) met** (E1, PROGRESS_LOG).

**Token budget (owner, 2026-11-19): about 10 sessions left before the account limit becomes a blocker.** Spend on matched bytes;
stop a puzzle at its stop rule (the thirteenth session spent a lot on processEvent for no bytes); cheap items go to a cheaper
subagent model when delegated; read tool output as summaries.

**Owner's standing instructions (also in `CLAUDE.md`).** Retail 1.000 is the only target; 1.004 work is paused until 1.000 is
complete. Small chunks (one result, full check, commit). High-value targets first (`scripts/next_targets.py`); when the owner asks
for cheap work, the list in `WORK_PACKAGES.md` §4a. Layouts from retail evidence; guessed names marked and logged. Tribes is the
main reference for intent (nothing from `tribes/` or `recon/` leaves the machine). Multi-agent runs only on the owner's opt-in
(skill `parallel-run`); the owner's account has a usage limit that stopped one run.

**Fourteenth session so far: the inbox review is done** (`docs/INBOX_REVIEW_2026-11-19.md`; PROGRESS_LOG fourteenth (1)).
Finds: `Tribes.exe` of the Tribes demo (Aug 1999, the first Tribes build here), the Dynamix source `remapArt.cpp` with shipped
`RemapArt.exe` builds, more Dynamix tool builds (no symbols: the `.pdb` files are missing), and the scripting agent's command
reference joined to retail (`tables/cs_command_reference_retail.csv`). Picks in `data/inbox_picks/`. Plan pages for the owner to
hand over: `docs/AGENT_PLAN_ARCHIVE.md` and
`docs/AGENT_PLAN_SCRIPTING.md`. New tools in HARNESS.md (last section); four new cheap items in WORK_PACKAGES §4a.
Second look the same day (owner added the SS.PW collection, 25.9 GB in the inbox, indexed in place: report §6): nothing new for the
reconstruction; the retail target's sha256 is confirmed by a second disc image (`starsiegedisk1.iso`).

**The three projects (owner, 2026-11-19: the two other agents may be restarted on this machine).** `docs/THREE_PROJECTS.md`
compares the plans, gives each subject one owner and proposes an exchange folder; the task pages `docs/AGENT_PLAN_*.md` are
rewritten as scope definitions. **Personal-data rule revised by the owner (2026-11-19, in `CLAUDE.md`):** handles, group names, public figures and the e-mail
addresses people published with their handle are kept and publishable; only phone numbers, physical addresses and anything
shared with malicious intent are not; memorials are preserved whole and with respect. The archive agent's register stands as it is (my earlier "mixes persons and groups" finding was a misreading).
**Exchange folder (owner approved, 2026-11-19): `C:\starsiege_exchange`** (`/mnt/c/starsiege_exchange`): `README.md` with the rules,
`from_reconstruction/` (53 files, `MANIFEST.csv`, `REQUESTS.md` R-001 to R-010), empty `from_scripting/` and `from_archive/`.
**At the start of a session:** `python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction` (new drops, requests
open for us); if anything is new, skill `inbox-intake` step 6 (`exchange_import.py`, answer, `export_for_agents.py`). Instruction pages
for the two other projects and the working-together review: `docs/AGENT_PLAN_*.md`, `docs/THREE_PROJECTS.md` §9 (owner decisions §8).
Tools and skills given to the other two (60 files in the exchange folder) and what this machine still lacks for them: THREE_PROJECTS §11.
File-loss audit and fixes: THREE_PROJECTS §10. Backups: git bundles now in `C:\starsiege_backup\reconstruction\`; the 10 GB of inputs
under `data/` wait for the owner's backup location (`python3 -I scripts/backup_data.py DEST`). A guard hook blocks writes into the
other projects' folders and the inbox (`.claude/hooks/other_projects.txt`). **All three projects run in WSL (owner, 2026-11-19):**
archive at `/home/olli/claude/starsiege-preservation`, scripting at `/home/olli/claude/starsiege-scripting/starsiege` (the owner unpacks
them with the commands on the instruction pages §0; not yet done when this was written). New inbox files or a new snapshot: skill `inbox-intake`
(`scripts/inbox_pass.py`, one command per pass). Overlap decisions: accepted for now, nothing is deleted, to be
reviewed with the owner (THREE_PROJECTS §2, §8).

**Previous session (thirteenth; details: `PROGRESS_LOG.md`, "thirteenth session" (1)-(12)).** Matching 995,768 -> 1,072,472 B
(35.893% -> 38.658%; 1,089,368 B = 39.267% after the sync fix below), 250 -> 259 files: scan, tedwindow, simTed (+32.8 KB), LSMapper, tedPlugin, LSPlugin, LS_IO, ts_matRender,
gsdevice. Most came from 1999 layouts and features found in retail: SimTed without mouseProcessAction/drawNeighbors, LSMapper
1,180 B (new private headers `recon/include/simTed.h`, `tedwindow.h`, `LSMapper.h`), functions/commands absent in 1.000 (checked by
string search of the exe), 1999 literals (tedwindow compiled Feb 20 1999 17:09:39). Quirks C25 (register-candidate ranking, from
processEvent) and C26 (a scalar's declaration point decides its slot). P1 done (Sonnet agent, `tables/patch_notes.csv`).
Ruled out: partial swaps of PlayerManager around processEvent/missionStart (its `_DATA` head holds processEvent's initializers).
Tools added at the end: find_in_retail, absent_check, class_layout, offset_pairs (HARNESS.md), probes kept in `scripts/probes/`;
the status sync now credits rows covered by touching swapped files (39.267%). Open: reloc pages now
127 inside recon files, 126 in retail order (was 112/112): not investigated, the check passes.

**Parked** (each has its line and reason in `tools/swaps.txt`; resume with `port_file.py NAME`, add `--apply` when whole).
- toolPlugin (quirk C10), simCoordDB (`DimensionList::findIntersections` another algorithm, helper 0x57d484),
  simObjectPersTags (1999 `SimLight` 352 B), shellOpenPlugin (trap 17), PlayerManager_wip (functional, waits for the whole file).

**Next (in order).**
0. Inbox review: DONE (fourteenth session). A later snapshot: repeat with `scripts/inbox_index.py` and compare by sha1.
1. `scripts/next_targets.py` back-ports with the method that worked today (port_file `--init`, then for each DIFF/UNPLACED read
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

**Where things are** (all git-ignored): `data/builds` (16 game builds incl. the rebuilt 1.002), `data/patches` (official patches, readmes, rebuilt exes in `out/`), `data/archive`, `data/pick`, `data/iso`, `data/extract`,
`data/ida`, `ghidra/proj_retail` (retail, use this), `ghidra/proj` (1.004), listings in `data/archive_lists/`; `work/` holds the
objects and logs and is regenerated. Old machines: Linux PC 192.168.1.127 (`python3 -m http.server 8000`, owner starts it),
Windows PC `\\192.168.1.107\claude` (owner types the password in a `net use` window opened from WSL; never store it).

**Pending owner questions:** (1) Commit/push policy (nothing is pushed; `recon/` has no remote; local bundles in `/mnt/c/starsiege_backup` are on the same physical disk; all work is on this
one disk; `tools/make_transfer_bundle.sh` exists). Unchanged as of 2026-11-19.
(2) Report a second tier "function-exact, not integrated"? (3) At the token limit: highest percentage or widest readable
coverage of Starsiege-only code? (both: PRESERVATION_PLAN §5; they can wait for the intake report). (4) T1 before or after PlayerManager (now before).
**Owner reminders (ask at the start of the next session):** (a) the owner will look for **Tribes builds** (exes, older source
snapshots) and bring them next session or the one after; (b) the two plan pages (`docs/AGENT_PLAN_*.md`): has the owner handed them over, and is a new snapshot in `C:\starsiege_inbox`? The archive agent
listed `Tribes 1.40.655.zip` and `trorbs.zip` (the-flet) without fetching them; (c) any other **Borland C++ 5.0x** build (5.01, a patched 5.02) or Borland optimizer notes would let us test the open
register/stack cases (TOOLCHAIN.md, last section: flags are ruled out, the compiler itself is confirmed).
**Disk:** 935G free.
