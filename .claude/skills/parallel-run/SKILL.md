---
name: parallel-run
description: Run a time-boxed multi-agent (workflow / ultracode) session on the Starsiege reconstruction - pick independent work items, launch the starsiege-timebox workflow with a deadline and a stop timer, then rebuild, gate and record the results. Use when the owner asks for an ultracode or multi-agent run, wants many files worked at once, or sets a time limit for such a run.
---
# Parallel run (many agents, one gate)

Only with the owner's opt-in (the Workflow tool's rule). Reference run, 2026-11-18: 19 agents, 14 at once, 8 min 12 s,
1.56 M subagent tokens, +46,396 B matching (12 swap lines) and 32 member functions byte-equal; the lead's rebuild, gate and
commit took about 3 minutes. The exact script and briefs of that run: `recon/notes/parallel_run_2026-11-18_workflow.js`; its
reports: `recon/notes/parallel_run_2026-11-18_reports.json`.

## 1. Before
- Both repos clean, last `tools/check_state --full` passed, `sh tools/backup_repos.sh` done. `mkdir -p work/uc && rm -f work/uc/*`.
- Clock: `date +%T; date +%s`. Agents' report deadline = now + N minutes; stop timer = deadline + 90 s; keep 5 minutes after
  that for the wrap-up. A workflow script cannot read the clock and the tool has no time limit: the limit is the deadline in the
  briefs plus the lead's timer.

## 2. Choosing the items (one agent each)
- **Independent files only.** No two agents share a .cpp or a header. Agents never edit existing shared headers, `tools/swaps.txt`,
  docs or tables, and never run `check_state` (it runs one at a time and would queue them); they iterate with `port_file.py`
  (3 s) and `funcdiff.py` in their own folder (`SS_WORK=work/uc_<tag>`, set by the brief).
- **Kinds** (the workflow's `kind`):
  - `partial`: a contiguous run of a Starsiege-only file, swappable on its own (`docs/HARNESS.md`, Partial files; data rule:
    no string literals in the object). One class or one small group per agent.
  - `member`: member functions of a class whose file is not whole yet; checked per function with `funcdiff` at the retail
    address; recorded as `functional`. Group them by role (join/leave, scoreboard, ...).
  - `backport`: a Tribes file from `scripts/next_targets.py` (or one that newly compiles) to its retail form.
- **Function lists** come from `.venv/bin/python -I scripts/blockmap.py START END`. Rows marked `MORE STARTS?` hold more than
  one function: say so in the brief.
- **Facts in the brief decide the speed**: known layouts and ids (e.g. object id 0x273 = PlayerManagerId, event types as
  `AppTypeRange + N`), worked example files to read, the Tribes sibling, the 1999 script that names the feature.
- **Sizing** (from the reference run): an agent finished 3-15 small functions, or a back-port with up to 12 differing
  functions, in 2-8 minutes. 19 items on 14 slots were done in 8 minutes, so for a 20-minute box give each slot about two
  items' worth (a second item in `extra`: "if time remains ..."), or queue more items than slots (they start as slots free).
  Big single functions (1-4 KB) are fine as one item: the 1,988 B join function matched in 8 minutes.

## 3. Launch
Workflow by name with arguments (the file is `.claude/workflows/starsiege-timebox.js`; its header comment lists the fields):
```
Workflow({ name: "starsiege-timebox", args: { deadline: "23:52:00", items: [
  { tag: "e1", kind: "partial", what: "the event class PlayerReadyEvent of the Starsiege PlayerManager file",
    range: "0x421b88-0x421ce8", list: "0x421b88 8 getClass\n0x421b90 104 (unnamed)\n...", base: "PlayerManager", lib: "program",
    readFirst: "recon/include/PlayerManagerEvents.h, recon/program/code/PlayerManager_p1.cpp.", facts: "SimEvent is 0x20 bytes ...", effort: "medium" },
  { tag: "pmb", kind: "member", cls: "PlayerManager", block: "0x41b64c-0x420f90", sibling: "tribes/program/code/PlayerManager.cpp",
    list: "0x41d61c 324 calls the script player::onRemove\n...", base: "PlayerManager", lib: "program",
    readFirst: "recon/program/code/PlayerManager_wip.cpp and docs/E1B_PLAYERMANAGER_MAP.md." },
  { tag: "bp1", kind: "backport", name: "simVolumetric", state: "35 of 40 exact", leads: "frames 0x74 larger in retail" } ] } })
```
In the same message start the timer in the background and note both task ids:
`until [ $(date +%s) -ge <STOP_EPOCH> ]; do sleep 5; done; echo timer` (Bash, `run_in_background`).
When the timer fires first: `TaskStop` the workflow. When the workflow finishes first: `TaskStop` the timer.
The generalised workflow file has not been run as a whole yet (the reference run used the original script): if the tool reports a
syntax error, fix the file and relaunch; nothing has started at that point.

## 4. Wrap-up (the lead, about 3-5 minutes)
1. `python3 -I scripts/parallel_wrap.py` : rebuilds every new or changed recon .cpp, prints exact/total and WHOLE per file,
   writes `work/uc/candidates.txt` (swaps lines) and re-checks the member functions with funcdiff (`work/uc/functional.txt`).
2. `cat work/uc/candidates.txt >> tools/swaps.txt && tools/check_state --full`. If it fails: `python3 -I scripts/relink_triage.py`,
   then `scripts/swap_bisect.py` over the new lines (about 15 s per try); drop the offender's line (its source stays, unswapped).
3. `python3 -I scripts/parallel_wrap.py --record <the workflow task's output file> <YYYY-MM-DD>` (names, differences,
   functional rows, reports into `recon/notes/`), then `python3 -I scripts/apply_recon_names.py`,
   `tools/ssdiff status --from-relink work/m4/all.log`, `python3 -I scripts/status_update.py`.
4. `docs/PROGRESS_LOG.md` entry (agents, minutes, tokens; swapped; functional; unfinished; leads), `docs/STATUS.md`, commit
   `recon/` then the main repo, `sh tools/backup_repos.sh`.
5. If the timer stopped the run: `git -C recon status --short` shows what was touched; `work/uc/<tag>.txt` says what each agent
   reached; a file that does not compile goes to `work/uc_partial/` (not committed) with a note in PROGRESS_LOG. A later
   `Workflow({scriptPath, resumeFromRunId})` replays finished agents from cache.
6. **Leave nothing running.** `ListAgents`: every teammate of the run that is idle is stopped (`TaskStop` with its name; the transcript
   stays and a message resumes it), and the timer too. (2026-11-25: ten idle agents of two runs were still listed a day later, beside
   three waiters that could not end; the owner asked what was running.) This holds for class runs in parallel as well.

## 5. After the run (next session, not in the time box)
- **Header leads.** Agents that needed a change in an existing shared header used a workaround and reported the real change
  (2026-11-18: `simSky.h` `bool initialized` at +0xd1; `simGuiCanvas.h` access/member leads; a 151-virtual shim for a canvas call).
  Apply them one at a time with `check_state --full`, then remove the workarounds. Check each lead first: of three on
  2026-11-18, one was a misreading (the shim for `Canvas::onMessage`: that member was already virtual through a base class).
- **Merge** per-agent headers and files of one 1999 file (`<Base>_<tag>.h`, `<Base>_w<tag>.cpp`) into the file's own header and
  source; shared constants (ids, event types) first, so the next run's agents can include them.
- **Review** the names (confidence 40) and difference rows the agents reported; they were recorded unreviewed.

## 6. Lessons
- 14 agents at once on 16 cores did not disturb each other: separate `SS_WORK` folders, Wine compiles of different files.
- Every agent finished well before the deadline; the run was limited by the number of items, not by time. Plan more items.
- Agents obey "do not edit X" strictly and then work around it: say in the brief what to do instead (report the change).
- The lead's own rebuild is the verification: do not swap on an agent's word. One gate at the end found no bad line in 12.
- Notes files in free form are fine for people but not for tools: the brief asks for `0xADDR | name | VERDICT`, and the
  re-check does not trust the verdict anyway.

## 7. Class runs in parallel (S1; workflow `starsiege-classruns`, made 2026-11-22, not yet run)
The 2026-11-18 workflow above predates the class-run method (brief, sonnet `matcher`, `accept_run.py`). For S1 bulk work use
`.claude/workflows/starsiege-classruns.js`: one sonnet `matcher` per class, each with its own `SS_WORK`/`SS_SWAPS`, the standing
rules from `.claude/agents/matcher.md`, no verifier agents (the lead's `accept_run.py` and the relink are the check).
- **Items** (`recon/notes/classruns_<date>_args.json`: wave 1 = 8 runs in the owner's class order, wave 2 = 5 GUI runs): per class
  `make_brief.py CLASS` (regenerate: `work/briefs` is not kept), `range` = the brief's `file, at least`, `limits` = its `may reach`
  clipped at the neighbouring items and swapped files (the script refuses overlapping limits), a new private header and file stem
  per item. Never two items of one class family or one private header (herc_p.h, tank_p.h, vehicle_p.h, staticShape_p.h runs stay
  single). Check every path named in `facts` with `ls` before the launch (two were wrong in the first draft).
- **Before:** both repos clean, the full check passed, `sh tools/backup_repos.sh`, `mkdir -p recon/notes/reports`.
- **Launch:** `Workflow({ name: "starsiege-classruns", args: { date: "YYYY-MM-DD", items: [...] } })`; `deadline: "HH:MM:SS"` only for
  a time box (then also the stop timer of section 3). No node on this machine: a syntax error shows at the launch, before any agent starts.
- **What differs from a single run:** `check_state` is serialised by `flock`, and while any check runs the guard hook refuses writes
  to `recon/include`; the prompt tells agents to wait and retry and allows three gate runs each. The lead does NOT edit shared
  headers or run the default check while the run is on (same lock, and a header change invalidates the agents' objects).
- **Wrap-up (the lead):** for each name `.venv/bin/python -I scripts/accept_run.py NAME --merge > work/accept_NAME.log 2>&1; tail -4`
  (merges only parts that read 100% and have no UNRESOLVED-AFTER-SWAP); requests from the reports that need a pin or a header
  change are done one at a time; ONE `tools/check_state --full`; on a failure `relink_triage.py`, then `swap_bisect.py` over the
  new lines and park or drop the offender (a run reported as unproven "for the lead: delinker" gets ONE relink of its lines in its own
  `SS_WORK` and a look at the VERDICT line and `x.map` before it is queued as a toolchain job: netstats, 2026-11-26, was trap 17's segment
  form and went in after a ten-request fix); `accept_run.py --post` (BEFORE committing recon/: it harvests names only from uncommitted
  files; after a commit run `names_from_recon.py` on the run's file stems by hand, 2026-11-22); several smaller checks (A: proven parts,
  B: parts that need pins, C: header fixes) find an offender faster than one big one; a dynamic_cast target copied from a
  byte-identical twin may be wrong (waitRoomDelegate_p4: GuiTabCtrl, not GuiButton): the relink shows the descriptor address; then per run the hand steps of the skill `starsiege-only`
  (reported starts, quirk rows, `tables/class_runs.csv` and `tables/blockers.csv` rows, log entry), commit both repos, backup.
- **Cost:** the lead cannot see agent tokens; note the owner's usage page before and after and write the difference in the log.
