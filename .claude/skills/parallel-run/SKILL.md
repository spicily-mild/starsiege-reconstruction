---
name: parallel-run
description: Run a time-boxed multi-agent (workflow / ultracode) session on the Starsiege reconstruction - pick independent work items, launch the starsiege-timebox workflow with a deadline and a stop timer, then rebuild, gate and record the results. Use when the lead picks a multi-agent run by the test in CLAUDE.md "Agents" (independent items with their own gate, spellings of one stuck function, a survey), or the owner asks for one, wants many files worked at once, or sets a time limit.
---
# Parallel run (many agents, one gate)

Mode: the lead's choice per task (`CLAUDE.md` "Agents", owner 2026-12-05): say in one line before the launch why this task gets many agents
(independent items with their own gate, or spellings of ONE stuck function), name every agent's model in the script, and report bytes per
1,000 cost units after (section 7 "Cost"). Section 8 lists the run shapes in use since 2026-12-03. Reference run, 2026-11-18: 19 agents, 14 at once, 8 min 12 s,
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

## 7. Class runs in parallel (S1; workflow `starsiege-classruns`, made 2026-11-22; six waves run by 2026-11-27)
The 2026-11-18 workflow above predates the class-run method (brief, sonnet `matcher`, `accept_run.py`). For S1 bulk work use
`.claude/workflows/starsiege-classruns.js`: one sonnet `matcher` per class, each with its own `SS_WORK`/`SS_SWAPS`, the standing
rules from `.claude/agents/matcher.md`, no verifier agents (the lead's `accept_run.py` and the relink are the check).
Last wave (2026-11-27, five agents, 36 minutes): 781 -> 804 files, 17,816 B in, 1.29 M agent tokens.
- **Before a launch (2026-12-06; the 188th launched navmw14 with a retyped `lib` and its file landed in the wrong folder):** the args go
  to the Workflow call COPIED from the args file, never retyped; `.venv/bin/python -I scripts/probes/unit_wave_args.py --check ARGS.json`
  (refuses a unit whose `lib` is not the folder of its file); then ONE call with `dry: true` added (0 agents: date, names, fields,
  limits, overlap), then the same call without it. After the run `swarm_cost.py` credits the functions the lead placed too.
- **The cost of a wave is the agents' re-reading** (2026-11-27, `swarm_cost.py`, `tables/swarm_runs.csv`). The harness's "subagent
  tokens" (1.29 M) adds up each agent's LAST context only. In cost units (input 1, cache read 0.1; a unit is a share of that model's
  price) the five agents were 14,754k, the lead's whole session to that point 2,057k (launch preparation 321k). Bytes in per 1,000
  units: ircban (a back-port, 34 requests) 5.46, savegame 1.30, shapeview 1.28, button 1.02, aiman 0.37 (116-148 requests, contexts
  of 270-360k); the lead's own file (Opus, context 80-170k, 42 requests, 1,728 B) 2.12. A first version of this line said the lead
  cost ten times an agent per byte: it compared the harness total with the lead's re-reads, two different counts, and was wrong.
- **Trial from the next wave: a run is capped at about 60 tool calls** (item field `cap`; the prompt tells the agent to leave its
  files compiling, prove what is ready, report every unfinished function and return). 60 calls were about 150k of context in this
  wave. An unfinished class comes back as a pass-2 item for a fresh agent. Gate of the trial: capped runs beat 1.2 B per 1,000 units
  (this wave's average); if two waves do not, drop the cap.
  First trial wave (2026-11-27b): the three capped Sonnet class runs made 0.92, 0.93 and 1.12, together 1.00 B per 1,000 units, in
  62-81 requests with last contexts of 176-225k; the four uncapped class runs of the wave before made 0.96 together (the 1.21
  average held a back-port at 5.46). The lead's reading: the cap halves what a run costs (1.7-2.0M units against 3.5-5.0M) and leaves
  bytes per unit where they were; as written the 1.2 gate was missed once. The second trial wave decides. Opus pilot, same wave:
  inputconfigp on Opus 1,233k units, 1,532 B, 54 requests, no DIFF; its Sonnet pair scanxentry 1,694k units, 1,580 B, 62 requests,
  2 DIFF. Opus pays only where its token price is under 1.37 times Sonnet's. One pair: repeat it.
  Second trial wave (2026-11-27c, all capped): all five 1.21 B per 1,000 units (gate met by a hair, carried by the back-port volumetric
  at 6.07; the class runs alone 0.82); each run 0.9-2.7M units. Second Opus pair: ynbutton (Opus) 0.43 against headanimate (Sonnet)
  1.54. Reading: keep the cap (it halves a run's cost); class runs on Sonnet; back-ports are the best bytes per unit, put them first.
- **Start a wave right after a `/clear`.** A side task during a wave of more than about 30 requests goes to ONE agent with a fresh
  context; a single small file the lead may take itself.
- **Items: `wave_items.py` first** (2026-11-27; choosing five items by hand cost the lead about 25 requests):
  `.venv/bin/python -I scripts/wave_items.py 5 > work/wave_items.log 2>&1`, read the whole log. It takes whole unported Tribes files
  first, then the class queue's top rows; skips blocked rows, the single-run families and back-port continuations and says why; makes
  the briefs (`work/briefs` is not kept); sets `range` (the brief's `file, at least`) and `limits` (its `may reach`, cut at the other
  items, recorded runs and swapped files); puts twins, existing files and the Tribes check into `facts`; checks itself (no two limits
  overlap, none holds a swapped file, every path exists) and writes `recon/notes/classruns_<date>_args.json`. The lead then reads
  each brief's File extent section and edits `what` and `facts`. A line `CHECK THE RANGE` means the brief's range went astray.
- **Every item gets the Tribes check before the launch** (owner, 2026-11-23; again 2026-11-27): two of that wave's "IRC classes"
  were Tribes files and went in whole as back-ports (10 of 10 exact, 34 requests: 5.46 B per 1,000 cost units against 0.37-1.30 for
  the four class runs), and GuiShapeView had `tribes/program/code/fearGuiShapeView.cpp` that nobody named (its Tribes class is
  `FearGui::ShapeView`). The brief and `wave_items.py` now print "Tribes file of the same name". A back-port item carries
  `tribes: [paths]`; the prompt then says to start from those files with the skill `backport`.
- **A queue row can be blocked or no class run at all** (2026-11-27): "Herc float file" is blocked; the row
  "Persistent::TaggedClass<ITRLighting>" was the unported Tribes file `itrcollision.cpp` (placed by the makefile's object order:
  `tables/tribes_ranges.csv`, probe `makefile_holes.py`). Never two items of one class family or one private header (herc_p.h,
  tank_p.h, vehicle_p.h, staticShape_p.h runs stay single).
- **Before:** both repos clean, the full check passed, `sh tools/backup_repos.sh`, `mkdir -p recon/notes/reports`.
- **Launch:** `Workflow({ name: "starsiege-classruns", args: { date: "YYYY-MM-DD", items: [...] } })`; `deadline: "HH:MM:SS"` only for
  a time box (then also the stop timer of section 3). No node on this machine: a syntax error shows at the launch, before any agent starts.
- **What differs from a single run:** `check_state` is serialised by `flock`, and while any check runs the guard hook refuses writes
  to `recon/include`; the prompt tells agents to wait and retry and allows three gate runs each. The lead does NOT edit shared
  headers or run the default check while the run is on (same lock, and a header change invalidates the agents' objects).
- **Is a check running?** `flock -n work/.check_state.flock true || echo busy` (the lock `tools/check_state` holds while it runs or
  waits; tested both ways 2026-11-27). Not `pgrep -f tools/check_state`: the shell that asks has that text in its own command line
  and matches itself.
- **If the lead does write a file during a wave** (2026-11-27): `recon/include` is locked nearly the whole time (five agents, up to
  three gates each, back to back). A new private header can sit beside the source and be included as `"code/NAME.h"` (the compiler
  runs in `recon/<lib>`); it moves to `recon/include` at the wrap-up. The pending steps go into a note under `recon/notes/` at once.
- **Wrap-up (the lead; 22 minutes on 2026-11-27, aim for under 10), in this order:**
  1. `.venv/bin/python -I scripts/accept_run.py NAME NAME ... --merge > work/accept.log 2>&1` for the runs whose gate passed (one
     call; it merges only parts that read 100% with no UNRESOLVED-AFTER-SWAP, drops a swapped twin line that an added part covers
     and prints it as TWIN COVERED, and does not put back a line the list lost since the agents copied it: NOT RE-ADDED). Read the log.
  2. The lead's own lines, and requests from the reports that need a pin or a header change, one at a time.
  2a. `.venv/bin/python -I scripts/probes/lib_extern_check.py` (after `recon_build_all.py`, or per run: `work/NAME/all.swaps`): half a
     second for every object; a FLAG is a library function called under a name retail does not link (trap 22) and fails the relink.
  3. ONE `tools/check_state --full`. On a failure `relink_triage.py`, then `swap_bisect.py` over the new lines; park or drop the offender.
  4. `accept_run.py --post NAME NAME ...` ONCE (three minutes; everything it does is project-wide, so one call serves the wave;
     BEFORE committing recon/: it harvests names only from uncommitted files; after a commit run `names_from_recon.py` on the files).
  5. `python3 -I scripts/record_run.py NAME` per name (records that are in the tables already are skipped and printed; only a
     contradiction refuses), then the hand steps of the skill `starsiege-only` that the report's records block did not cover.
  6. Commit both repos, back up. `python3 -I scripts/swarm_cost.py <run folder> --date D --total N` (the cost table).
  7. Only AFTER that commit: the unproven runs, each tested with its lines on the passing base in its own folder
     (`SS_WORK=work/NAMEtest SS_SWAPS=work/NAMEtest/swaps.txt`), leaving out first the part whose data starts mid-dword.
- **An agent's "the failure is probably not my parts" is a claim, not a result** (2026-11-27): the savegame agent said so; the lead's
  test showed its part SaveGameRest_p1 was the cause (with it M4+ fails, data of other files 8 B late; without it ALL CHECKS PASSED).
  The cause, found the session after from the two `x.map` files in ten requests: `mkdir` for `_mkdir` pulled an 8-byte library stub
  (HANDOFF_MATCHING trap 22); the "data addresses 8 B late" were call displacements into the library tail, and the mid-dword data
  was innocent. A failed run's folder (`work/NAME`: all.swaps, prep.log, relink/x.map) is evidence: read it before testing again.
  A run reported as unproven "for the lead: delinker" gets ONE relink of its lines in its own `SS_WORK` and a look at the VERDICT
  line and `x.map` before it is queued as a toolchain job (netstats, 2026-11-26: trap 17's segment form, in after a ten-request fix).
- Older lessons that still hold: a dynamic_cast target copied from a byte-identical twin may be wrong (waitRoomDelegate_p4: GuiTabCtrl,
  not GuiButton; the relink shows the descriptor address); check every path named in `facts` (the tool does it now).
- **Cost:** `swarm_cost.py` after every wave (`tables/swarm_runs.csv`: per agent tokens, requests, cache read, cost units, bytes in).
  One item per wave may carry `model` to compare models (the owner's question of 2026-11-27 whether Opus instead of Sonnet saves
  tokens; proposed by the lead, not decided): compare `B/kunit` of that row with the Sonnet rows of the same kind of item, and
  weigh the units by the models' prices. The model column is read from the replies, so it shows whether the override took.
  **Pilot closed (2026-11-27, owner's question "is the wave actually cheaper?"):** Opus 5.5 costs twice Sonnet 5.5 at every rate
  ($4/$2 input, $0.20/$0.10 cache read). Price-weighted, the three Opus agents made 0.22-0.62 B per 1,000 Sonnet units against
  0.93-1.54 for their Sonnet pairs; the 22 Sonnet agents together 1.36; the lead (Opus) alone in six sessions 0.81. Items run on Sonnet;
  `model` stays for a new kind of item only. The cost lies in contexts nobody clears (agents to 360k); the cap is the lever.

## 8. Run shapes in use since 2026-12-03 (plan review 2026-12-05; pick by the test in `CLAUDE.md` "Agents")
Every shape: the model named on every `agent()` call (`model: 'sonnet'`, or the cheaper model that passed a pilot for that work), one
`SS_WORK` folder per agent, a brief with ONE deliverable that ends "stop and report at about 50 requests or 120k of context", a structured
result, and the lead's own gate. After each run: `swarm_cost.py`, then one log line with the headline step of the accept commit over the
run's units (yields so far: `recon/notes/reports/run_yield_2026-12-05.md`).
- **Part wave** (independent parts of files; sections 2-4 and 7): 0.74-0.80 B per 1,000 agent units since 2026-12-03; it pays only while
  the items are not hard leftovers (2026-12-01: 16 of 35 gates failed).
- **Spelling round on ONE stuck function:** 4-8 agents, each one idea in a private copy of the file, judged by strict `try_func.py`
  (172nd: three functions exact for 814k units). A match that needs statements which make no code is rejected.
- **Giant switch as case batches** (scripts and arguments: `recon/notes/batch149` to `batch161`, `fearplug_batches_154.json`): counts only
  when the whole function is exact; score the REAL file, not the private copies.
- **Probe, model, apply** (C25, C137): one agent probes the compiler behaviour, the lead writes the model, agents apply it.
- **Header chain, then matchers:** the `headers` agent first and alone; the matchers start after its check passed.
- **Read-only survey or review** (no bytes by design; the 173rd's plan review, the 174th's `recon/notes/workflow_survey_2026-12-05.js`):
  one reader per range or angle; each claim is re-checked by a refuter or by the tools before anything is written from it.
