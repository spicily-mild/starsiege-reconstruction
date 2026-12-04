# Work packages (rewritten 2026-11-20, eighteenth session: open packages only)

Read `CLAUDE.md`, then `docs/STATUS.md`. **The order of work is the "Next" list of STATUS and nowhere else**; this file holds, for
each item of that list, its goal, steps, **gate** (the output that proves it done) and **stop rule**. Open it for the package
you are about to work. Finished packages (F1 partial files, E1 pilot, G1 `functional` status, H1 agents, P1 patch notes, S2 missing-code scan: done in
the nineteenth session with no hit, `scripts/missing_code_scan.py`) and the
older facts are in `PROGRESS_LOG.md` ("WORK_PACKAGES.md as it stood before the rewrite", tenth and eighteenth session).

## 1. How to work (every package)
1. **Start:** `tools/check_state --full > work/check_full.log 2>&1` in the background (about 2 min) and
   `python3 -I scripts/session_start.py`. (A "Continue" within 6 hours of that: `session_start.py --quick`, 23 lines, and the check only
   when its "full check" line says NEEDED; 2026-11-30.) The check must end with `ALL CHECKS PASSED`, `PREP: 0 of N swaps fail` and
   `N recon files swapped in at once ... , 0 of them outside .reloc` (with the comma), N as in the STATUS figures block. If not:
   run it once more (this PC flips bits), then `python3 -I scripts/relink_triage.py`, report, change nothing else.
2. **A claim needs its gate.** Paste the gate line in the report. "Compiles", "EXACT" in a per-function diff or "should work" are
   not gates. A failed attempt recorded honestly is a good result.
3. **Stop rules are real.** On a stop: one dated `PROGRESS_LOG.md` entry (tried, still differs, best state), tree left passing
   (`git checkout tools/swaps.txt` if needed), next item.
4. **Escalate instead of guessing** (question at the top of STATUS, stop the package) only for: deleting something you did not
   create, running anything from `data/`, an already swapped file that stops passing. Class layouts from retail evidence and
   guessed names need no owner answer (CLAUDE.md).
5. **Never:** call anything "recovered source"; copy from `tribes/` or `recon/` into `docs/` or `tables/` beyond quoting evidence;
   push; commit `tools/swaps.txt` unless `--full` passed with it; run an exe from `data/` or the code-only exe; store a password.
6. **Cost habits:** long commands to a log in `work/`, summary only. Filter `tables/*.csv`, `data/ghidra_export*`, `work/*.log`.
   Find a tool in `docs/TOOL_INDEX.md` (grep it) before writing one. `work/` is not backed up: keep nothing there that cost tokens.
7. **The context is the cost** (measured 2026-11-23, `scripts/session_review.py`): every request reads the whole conversation
   again, and in the five long sessions before this rule that was 61% to 81% of what a session cost (prices assumed in the tool);
   their tool output was small, and a `/clear` at each 150k would have saved 26% to 54% of the reading. So: (a) `status_update.py`
   prints the context after each result; over 150k tokens tell the owner that a `/clear` pays now (STATUS is the memory; the
   short handoff is steps 2, 3 and 6 of the skill). (b) A self-contained job of more than about 30 requests (a delinker rule, a
   tool, a class) goes to ONE agent, which starts with a small context; the lead keeps the brief and the check (measured 2026-11-27 with `scripts/swarm_cost.py`, bytes in per 1,000 cost units: five Sonnet agents 0.37 to 5.46, average 1.21, their contexts 270-360k after 116-148 requests; a file the lead wrote itself in a context of 80-170k: 2.12. The harness's "subagent tokens" counts last contexts only and hides this). (c) The long check (`check_state --full`: about 15 minutes when it was written, 2 min 55 s measured 2026-11-26 with 757 swaps in a new work folder) is started as `tools/check_full` with the Bash tool's
   run_in_background: the harness reports its end with the verdict lines. Never a `pgrep -f tools/check_state` loop (it finds its own
   command line and never ends: three stuck waiters on 2026-11-25, nine of two headers agents on 2026-12-01 (rule now in every `.claude/agents/*.md`); a single `pgrep -f` says "running" for the same reason, 2026-11-27: ask the lock, `flock -n work/.check_state.flock true || echo busy`) and no Monitor for a single end; while it runs the guard hook
   refuses writes to `recon/`, so table and doc work comes first. A `git stash`, `checkout` or `reset` in `recon/` through Bash changes what the running check compiles just the same (2026-11-26: a
   stash for a before/after comparison during a gate cost two more runs); the hook blocks the three since that day (the owner's word;
   any path or none, `git -C recon`, after `cd recon`, or from a shell inside recon/; `stash list/show` pass). For the committed form of one file use `git -C recon show HEAD:PATH > work/...`;
   for a header change compare each touched draft's functions with the verdicts recorded in its head comment (`funcdiff.py`, `-S`). A check of two
   minutes runs in the foreground (`...; tail -3 work/check_full.log`, Bash timeout 300000; after a result ONE command does the check
   and all that follows it: `python3 -I scripts/commit_both.py --check -m MSG -t LINE`, timeout 600000) unless there is real work to do
   meanwhile: a background job costs one more request when it reports, two when a wait loop is started beside it. (d) Never end
   a turn only to say that you are waiting. (e) The lead tests its own candidate in the standard folder when no agent is running
   (a failure is undone with `git checkout tools/swaps.txt`); a separate `SS_WORK` folder is for agents and for two candidates
   at once: a separate folder first and the standard check after it is two checks for one result.
   (e) A multi-agent run (Workflow) starts only on the owner's words in the same session: an opt-in written in STATUS is refused by the
   auto-mode classifier (2026-11-24); ask him first, with the items ready.
   (f) A peek into many files prints one file, never a loop over all (55th session, 2026-11-25: a hex peek over 33 terrain
   members returned 21.6 KB, the largest result of the session); the 55th ran to 209k without a /clear (session_review: 19% less with one).
7. **Writes are checked before the commit that names them** (2026-11-21: a commit message once claimed two table changes a failed
   script had not written): chain the steps with `&&`, never `;`; a table is appended with `csv.writer`, never by `echo`/`cat >>` of
   a hand-made line (`scripts/table_lint.py`, a `check_state` step, fails on a shifted row). A count quoted in a log entry is read
   back from the file.
   **While an agent works in the same tree, commit by path (`git commit FILES`), never `commit -a`** (2026-11-24: two STATUS trims
   swept a running agent's untested delinker edits into HEAD; undone the same hour).
7b. **Every list says what it leaves out** (owner, 2026-11-24: "make sure we aren't missing such obvious thing again"). Two blind spots
   of one kind were found that day: a work list sized or filtered by a derived table, and nothing printed what was dropped
   (grdRender 1,044 B in the tables, 21 KB in retail: split_map ends a file at its last NAMED function; the class queue hid a run as soon
   as one function matched: 831,740 B, 62% of all unstarted code). So: (a) `scripts/work_coverage.py` puts every unstarted byte in exactly
   one bucket (asserted) and `session_start.py` prints its line: a BLIND figure or a `CUT SHORT?` list that grows is a §4a **blocker**.
   (b) A tool that ranks or filters prints the count and bytes of what it does not show. (c) A size that decides the order of work
   needs a second, independent source (function count of the Tribes source, the June 1999 object, `blockmap.py` on retail): one derived
   table is not enough. (d) A remainder ("gaps", "other", "left") over 5 KB is broken down by its largest parts before a decision rests
   on it. (e) When the owner's knowledge of the game contradicts a figure, audit the figure first (2026-11-23: "the source code is well
   known to have little difference" against our "25 KB of Tribes files left": the figure was wrong, not the owner).
   **Absence claims (2026-11-25):** "new", "not held", "no exe", "nothing for us" are figures too: they come from a complete list
   (`scripts/held_check.py`: every program, every hash table, what it cut), never from a listing with `head` or `[:N]` on it.
   **By name, the same day:** a file "not on this machine" only after `scripts/find_file.py PATTERN` (all four projects, the inbox,
   the exchange, the backup; it prints each root it searched). The owner: "All 4 projects are on the same machine and you should
   have unhindered access to all files held by each project. Again." (IHI_HELL.mis was in the archive project's folder.)
7c. **Every workaround gets a row in `tables/workarounds.csv`** (owner, 2026-11-24: "When you say that workarounds are used, it implies
   that maybe we got something wrong in our previous work ... later on we have a record of that"). A workaround is anything that makes a
   file compile or match without the right fix: a macro around an #include, a cast to fit a prototype, a shadow header, a stand-in class
   or view, a raw-offset read of a member, a kept alias. The row says what earlier work it may show to be wrong (`what_it_may_mean`).
   When it is removed, the row stays with status `resolved`, the fix and the commit, so the record of what was wrong is kept. Agents
   report their workarounds; the lead writes the rows. The first rows (2026-11-24) are from a keyword sweep of recon comments
   (`workaround|stand-in|until .*header`) only: older workarounds named only in PROGRESS_LOG or blockers.csv are not in it yet (§4a).
7d. **Old placeholder names are kept** (owner, 2026-11-24: "It's likely that somebody put that comment there, or that placeholder name, as a
   way to describe the behavior of the function"). When a stand-in name (a class, member, method or type, also `sub_XXXX` and offset
   names) is replaced, (a) the code keeps it in a comment beside the new name (`// was headXform`), and (b) `tables/placeholder_names.csv`
   gets a row: old and new name, scope, offset or address, where it was used, and `what_the_old_name_says` (the behaviour it describes;
   "offset only" or "address only" when it says nothing). A typedef kept for an old name is also a workaround row (§1 7c). The first rows
   (2026-11-24) come from rename commit messages and `(was X)` comments; renames made without a record are not in it yet (§4a).
8. **End of a package:** `handoff` skill steps 2-6 (figures, STATUS, PROGRESS_LOG, commit both repos, `sh tools/backup_repos.sh`).

## 2. Facts that steer the open work (measured 2026-11-21, twentieth session; the second-tier and decision items from the eighteenth)
- **Headline by day:** 13.26% (11-17), 34.003% (11-18), 42.415% (11-19), 43.776% (11-20), 44.241% (11-21, +12,908 B in one
  session of class runs), 45.526% (11-22). Today's figures, queue size and second tier: the STATUS figures block and
  `session_start.py`, not this section (the numbers below are of the day named). The Tribes back-port line is used up (one Tribes file left, MainPlayerManager).
- **What is left:** 1,546,912 B not in the relink (6,951 unstarted function rows after 461 new starts from data references);
  `class_queue.py`: 690 untouched class runs, 725,284 B, 450,910 B of it in functions of at most 1 KB.
- **What a class run yields (six sonnet runs on Herc and Tank, 2026-11-20/21):** 0.6-3.4 KB into the relink per run of about
  10 KB, 11.5 KB in all; about half the functions written come out exact, the rest stop on register choice, one loop shape or a
  frame slot. Runs with a matched sibling class to copy from, and file tails (named persist/net functions), yield most; float-heavy
  code with no strings yields least. The lead's part per run is three commands (`accept_run.py`).
- **What moves a stuck function and what does not (2026-11-21):** source spelling (the permuter's passes: condition shape, branch
  order, chains, declaration order, a named local) moved 1 of 8 stop-rule functions and all 4 planted ones; nothing moved the
  register-only cases (no spelling, none of 31 compiler flags tried on simVolumetric and RemapArt). The calibrated flags are
  right: Dynamix's own RemapArt source compiles to 8 of 9 byte-equal functions. The compiler question is closed (2026-11-22):
  retail is the stock 5.02 we have, 5.0 and 5.01 are ruled out (`TOOLCHAIN.md`); for a stuck function the second oracle is
  `scripts/probes/source_check.py` (our 5.3 output searched in the five 5.3 pre-releases).
- **Second tier (function-exact, not in the relink), `scripts/second_tier.py`:** recon files 188 functions, 47,766 B
  (PlayerManager 15,893, toolPlugin 14,459, simVolumetric 9,142, simGuiFancyList 7,898 B); twins of the same shape 102 functions,
  5,880 B. Never added to the headline.
- **Measured costs:** twin integration about 210 tokens per byte (seventeenth session); small Starsiege-only functions match at a
  median of 1 compile (E1 pilot); a whole Starsiege-only file (GuiFancyList) reached 43 of 50 functions and could not be cut into
  partial files. The limit is integration (data cuts, file statics, register and spill choices), not writing the code.
- **Owner's decisions of 2026-11-20:** Starsiege-only code is the main line; report the second tier; at the token limit prefer
  the widest readable coverage of Starsiege-only code (names, layouts, behaviour; `functional` where not byte-exact) over the
  last points of the headline; the end state (Z1) starts when the owner says so (no session count, owner, 2026-11-20).
- **Backup:** `sh tools/backup_repos.sh` writes git bundles of both repos to `/mnt/c/starsiege_backup` (outside the WSL disk
  image, same physical disk). Nothing is pushed. `data/` (10 GB of inputs) has no second copy until the owner names a place.

## 3. Open packages (order: STATUS "Next")
| id | package | gate (short) | stop rule (short) |
|---|---|---|---|
| X1 | requests of the other three projects (exchange): answered once, here, cut by cost | per request: answer file in the export, the checker ends `RESULT: OK` and no longer lists it as open | a part that needs code not started joins the class order; it is not worked ahead of it |
| S1 | Starsiege-only main line: one class run at a time, skill `starsiege-only` | per class: log entry with written / exact / functional / swapped; `--full` passes | per function: two rounds of variants |
| TW | twin integration, classes A, B, C (`starsiege-only/twin-integration.md`), one cheap agent | per run: `--full` passes or `skip` logged | 2 tries per run; pause above about 250 tokens/B |
| E1b | whole `PlayerManager` file (0x41b64c-~0x424090) | `--full` passes with the whole file | needs a model of quirk C25 first |
| PK | parked puzzles and blockers: simGuiFancyList, simVolumetric, the rows of `tables/blockers.csv` (toolPlugin closed as `functional` 2026-11-22; shellOpenPlugin is in the relink) | `--full` passes with the file | only with a new idea; one bounded attempt each |
| B3 | back-port queue (`next_targets.py`), filler | per file: `--full` passes with it | needs a class layout: log the lead, next |
| T1 | **closed 2026-11-22:** status rows that lie partly in swapped code (`scripts/probes/t1_partial_rows.py`: 0 of 14,137 partly covered, 0 covered but not matching; the sync's split at range edges already did it) | no partly covered row larger than one function | delinker needs the old rows: split in match_status only |
| Z1 | end state for a collaborator (when the owner says so) | a fresh session resumes from one start page alone (a `START_HERE` page in `docs/`, written in Z1) | none |

### X1. Requests of the other three projects (exchange README rule 13; goal 3 in `PRESERVATION_PLAN.md` §0)
Goal: what the others need from the exe (a reading of the code, a table, a tool for a game file) is answered once, here, from
retail 1.000, and the main line does not stop for it. Open ones: `session_start.py` prints them (no list is kept in a doc).
Steps: (1) **Look before building:** `exchange_check.py X --find WORD` (names, requests, and since 2026-11-22 the text inside
dropped files) and `grep -i WORD docs/TOOL_INDEX.md` (in the export as the catalogue since 2026-11-22): the thing asked for may be held already (L-007 asked for a `.mis` reader
that was here and not in the export; L-002 for a writer dropped the same day). (2) **Cut the request by cost** and say the cut
in the answer: a reading in **byte-exact code** (the function is in the relink) is answered now, as behaviour in
`SCRIPT_FACTS_FROM_RECON.md`, never as code; a **format tool** is cut in three: the container (the framing of the file, a dump
and a build that give the retail files back byte for byte, payloads not yet understood carried as bytes) now; the fields of a
class with that class's run (its persist read and write functions give them, and they are file tails, the cheapest part of a
run); a part that needs **code not started** joins the class order of STATUS Next 1 under its class. (3) **Answer:** the file
on the export list (skill `inbox-intake` step 6), a line `Answered: **ID**` above the
table of `docs/EXCHANGE_REQUESTS.md`, or `Part of **ID**: ...` when a part waits (the checker then keeps it open, which is
right), `export_for_agents.py`, the check. A finding nobody asked for that another project may need is a note (`EXCHANGE_NOTES.md`), sent unprompted (owner, 2026-11-23).
Gate: per request the answer file in the export, `exchange_check.py X --me reconstruction` ends `RESULT: OK`, and the request
is listed as answered, or as open with its waiting part named in the answer. Stop rule: a part that is not done within about
one class run's worth of reading (one fresh context, about 10 KB of code) was not cheap: stop, say so in the answer, file it
under its class. A request never moves a class up the order by itself: the order is the owner's (STATUS Next 1).

### S1. Starsiege-only main line
Goal: readable, named, laid-out C++ for Starsiege-only classes, byte-exact and integrated where that comes cheaply.
Steps: the loop of `.claude/skills/starsiege-only/SKILL.md` (queue, brief, file bounds, layout, whole file in address order, per-function
check, partial files, records). Choose runs by cheapness as well as size: many small functions, many strings, names the `.cs`
scripts or the patch notes confirm (`class_queue.py`; top on 2026-11-20: Tank 37,564 B, the Weapon classes 16,440 B, SaveGame
13,300 B, ESPluginInstance 23,668 B, the HUD dialogs 20,344 B).
**Before a run or a wave, the Tribes check** (2026-11-27: of five wave items two were Tribes files and went in whole as back-ports, at four
to fifteen times the bytes per cost unit of the class runs; a third had a Tribes file of its name; one queue row was an unported Tribes
file, `tables/tribes_ranges.csv`): the brief's line "Tribes file of the same name", and for a wave `scripts/wave_items.py`, which also
skips blocked rows and says what it skipped.
State per file worked: `tables/class_runs.csv` (written, swapped, waiting, DIFF, unwritten, report). Vehicle classes are three 1999
files each (skill). Accepting a run: `scripts/accept_run.py` (check, `--merge`, `--post`; several names per call, `--post` once per
wave), then `scripts/record_run.py`. A stuck function: the skill's section
"When a function is stuck" (`funcdiff -s`, `--slots`, `-S`, then `scripts/cpp_permuter.py`, then the sibling's spelling).
Tools made for it: `scripts/make_brief.py` (since 2026-11-20 the brief starts at the constructor and prints the file-extent
evidence), `scripts/file_bounds.py` (a lower-bound hint only: exact for 10 of 184 swapped files, inside the real file for 118,
too wide for 46; the real bounds still need the neighbours read by hand), `scripts/second_tier.py`.
Gate per class: a PROGRESS_LOG entry with the counts (functions written, exact, `functional`, bytes swapped), `--full`
ALL CHECKS PASSED with the partial files it added, `second_tier.py` rerun. Stop rule: per function two rounds of variants that
do not move the first difference; the class is finished when every function is exact, `functional` (rule G1, in the log) or
at its stop. Do not hold a class open for its last stubborn functions.
**The `functional` status (rule G1, 2026-11-18; plan §9a):** a function is `functional` when (1) its recon C++ compiles with the
calibrated flags, (2) `scripts/funcdiff.py OBJ SYM ADDR -S` shows no added, removed or changed instruction other than register
choice, stack slot and instruction order inside one basic block, or else each remaining hunk is explained in the recon comment,
(3) the call targets and member offsets equal retail's, and (4) the reason it does not byte-match is in the recon comment and in
`match_status.csv` column `last_fail_class`. Add a row to `tables/functional.csv` (`addr, file, reason, checked`);
`check_state --full` sets the status. It is never counted as matching.

### TW. Twin integration (paused 2026-11-20 at about 210 tokens/B; since 2026-11-21 twins go in through class runs)
119 runs, about 6.7 KB (`twin_classify.py`, 2026-11-21); 85 lie inside the top-40 class runs and are listed in each brief's "Twin code"
section, so a class-run agent copies them. Separate runs only for the 34 outside any queued class, if ever. Earlier figures: class A about 57 runs / 1.7 KB, B (vptr stores) 22 / 1.7 KB, C (literals) 8 / 2.5 KB (`scripts/twin_classify.py`). Recipe
and lessons: `.claude/skills/starsiege-only/twin-integration.md`; skips and open addresses (0x4c4fb0, 0x40a1ac unverified):
PROGRESS_LOG seventeenth (3)-(5). Two twin files sit inside simVolumetric's range (0x66091c, 0x660584): drop their lines if that
file ever swaps whole. Classes B and C need a recipe step each (vtable emission, literal placement) before a cheap agent runs them.
Also open: 534 unstarted functions (33.9 KB) with a matched twin were found by BSim; 237 went through jobs (192 SAME-SHAPE).

### E1b. The whole Starsiege PlayerManager file
All members are function-exact or `functional` except `processEvent` 0x41e00c (97.1% under -S, 79 B longer: spill choices, quirk
C25; nested ifs, C27, tried 2026-11-20 without change) and `missionStart`. Map, merge checklist and the processEvent overview:
`docs/E1B_PLAYERMANAGER_MAP.md`. Needs a model of C25 first (`scripts/probes/ra_tests`). Chat is a separate 1999 file
(0x557634-0x559f34), a later S1 target. Gate: `--full` passes with the whole file.

### PK. Parked puzzles and blockers (`tables/blockers.csv`; parked lines: `python3 -I scripts/swaps.py list`)
Every row has had its lead look (2026-11-20/21, PROGRESS_LOG twentieth). By kind: (the delinker row, Tank processEvent, was solved 2026-11-22 by a declaration); **literal alignment** (Herc camera 0x4a2f4c waits on initShapeNodes; Herc initialize + loadSoundAnimEvents; Tank
0x4336e8 waits on its neighbours); **register-only** (SaveGame loadSlotFile, Weapon applyList, Tank getEyePosition: `-S` 100%,
nothing moves them); **frame** (simVolumetric: a dead 0x74 block beside the `flagsGet()` result, C33; toolPlugin: C10);
**whole-file** (simGuiFancyList, PlayerManager). Method for a new row: the skill's "When a function is stuck". Only with a new idea.

**Waiting notes (moved whole from STATUS 2026-11-30 to keep it under its size; no order, STATUS "Next" holds that):**
**Left open in the files of 2026-11-29** (stop-rule rows: blockers.csv; `recon/notes/reports/` datplugin2, comptype, ppsc_head): DatPlugin ctor 0x40fe24 waits (C30), 0x418c7c-0x41922c communals wait on consoleCallback/ctor. Header requests: comptype report; W-055, W-056, W-058; tank_p.h/herc_p.h unk388. PPSC: onTimeEvent 0x41a014, scope fn 61%, generated tail. HudChat addLine 0x524ef8 (functional) goes in only with onPreRender and the data block 0x6ded90 (simGuiHudChat_p1b).
Pins: aiManeuver_p11 setSize 0x4025e8; p12 +20 B. ActionCoordinator p8 + tail: whole file only (blockers.csv). Also: FearDynamicDataPlugin (waits on readObject); vehCust p4b, glidesfc 0x626600, simCameraOrbit 0x404dec.

### B3. Back-port queue (filler)
`python3 -I scripts/next_targets.py`, top unparked Tribes file, `backport` skill. What is left (checked against
`tools/swaps.txt` on 2026-11-22): MainPlayerManager (the one Tribes file with rows in `tables/tu_report.csv` that is not swapped)
and the lead simGuiScrollCtrl.cpp (int thumb code; no recon file and no swap line yet). The older leads of this section
(ts_shadow, baseShadowRenderImage, simPlanet, fxRenderImage, simTelnetPlugin, simGuiTextList, simObjectPersTags, tedwindow) are
all in the relink.

### T1. Status rows that lie partly in swapped code
`tables/match_status.csv` has rows that are several retail functions (split-map kinds `class-merged`, `class-run`, `?gap`); the
relink sync credits a row only when it lies whole inside swapped code. Plan: (1) a script lists the partly
covered rows (not written yet); (2) split each at retail function starts (`tables/function_starts_extra.csv`, `scripts/function_starts.py`), the
split map row the same way (toolchain owner); (3) `--full` and compare the headline: it may only rise by bytes inside swapped
ranges. Gate: no partly covered row larger than one function.

### Z1. End state (started when the owner says so)
Goal: someone else, or a later session with no memory of this work, can resume. Steps: the start page (`START_HERE` in `docs/`: what the project
is, what is proven, how to rebuild and check, where every table comes from, what is open and why); regenerate the stale tables
(`tu_report.csv`); `second_tier.py`; every parked file with its reason; the exchange export refreshed; both repos bundled and
`data/` backed up off this disk (`scripts/backup_data.py DEST`, needs the owner's location); a final `check_state --full`.
Gate: a fresh session given only the start page reaches ALL CHECKS PASSED and names the next step. Start it when the
owner says so, whatever else is open (the session counter was removed by the owner, 2026-11-20).

## 4a. Cheap work list (owner, 2026-11-18: for when the owner asks for cheap work)
- (154th) A workflow's long sequential chain shows nothing on the lead's screen for 40 min (owner noticed): say the expected length and point to `/workflows` at launch; chain header agents only when they share headers.
- DONE 2026-12-03 (150th): one SS_WORK per agent (`try_func.py` follows SS_WORK; briefs recon/notes/batch150/brief_*.txt; 29 agents ran beside the lead's checks without a collision).
- (150th) `swap_preflight.py` passes a part whose call or dynamic_cast goes to the wrong target (fixup targets are masked: simCameraOrbit_p9.new, vehicle_m4a2) and a part that defines a function swapped callers reach under a stand-in name (esDamage_p2x1); `name_conflicts.py` sees the second only after a build. Build when a round of integration is blocked on it.
- (155th) ~~mid-dword data end~~ DONE 2026-12-03 (156th): not a preflight gap; the MIDDW device's tail LEDATA was ignored by ILINK32 (record order, HARNESS "Mid-dword _DATA"); joinDelegate_sx2 and debriefDelegate_st1 in. Still open: `swap_preflight.py` PASSes a part that shifts communal code (PlayerManager_st2, trap 18; it says it does not check link order): a new part that keeps communals gets one relink before it counts.
Each item is small, self-contained and low on tokens; take one, finish it with its check, commit, then the next. Add new ones
here; move done ones to PROGRESS_LOG.
**Blocker / multiplier rule (owner, 2026-11-19):** items marked **blocker** (they stop or mislead value work) or **multiplier**
(they make every package cheaper in TOKENS; saving only wall-clock time does not count) are done as soon as the value work needs
them, not only when cheap work is asked for. Mark new items when found.
**Multipliers first (owner, 2026-11-30, "All"):** each session starts with the ONE multiplier its planned work will hit; a multiplier is
taken only when the next two or three queue items it makes cheaper can be named; the others wait until a file hits them. The headline
does not move during such work: measure it by the agents' bytes per 1,000 cost units before and after (`class_runs.csv`, `swarm_cost.py`).
| item | what | check |
|---|---|---|
| **DONE 137th** (`scripts/inline_helpers.py`, gate 2 of 2; whole tree: 8 helpers with non-exact callers, one strong pair beamDist = m_distf with an exact caller; the value is in drafts: skill starsiege-only, stuck step 1a) **multiplier** Stand-in inline helpers vs Tribes math inlines (2026-12-01, quirk C108: three simCameraWaypoint functions went from 85.6/90.0/95.2% to exact in one try each by calling `TMat3F::set` and `Point3F::interpolate` instead of a hand-written helper with the same body) | 61 recon files define `static inline` helpers. A script lists each helper used by a NON-exact function (match_status / tu_report) and the Tribes `Ml/Inc`, `Core/inc` inlines whose body has the same statements; the lead tries the swap with strict `try_func.py`. Next items it makes cheaper: any class run whose draft has a math helper (HUD meters, Vehicle, Flyer). | gate: the script finds orientationMatrix and lerpPoint in git HEAD~1 of simCameraWaypoint_p3.cpp (2 of 2) before it is trusted |
| `second_tier.py --help` runs the tool | 2026-12-02 (147th): the flag is not read, the whole two-minute run starts (it went to the background and held the compile queue) | when it costs a second time: an argparse line |
| `xref.py 0xADDR` misses callers inside function-table rows of size 0 | 2026-12-02 (147th, sixth context): 1,065 of 16,055 rows of `function_names_retail.csv` have size 0 (`start:extra`, part starts) and are not disassembled: `xref.py 0x42d078` printed "0 hits in 0 functions searched"; the caller is 0x42d7cd in 0x42d6c8 (a raw `call rel32` scan of .text found it) | when an absence of callers decides something: take a zero size from the next row's start |
| DONE 2026-11-29: Script names for TrainingMission and IRCChannel members (**value**, cheap; Pilot and Campaign done 2026-11-28 with `scripts/member_rename.py`, 100th) | Done part, for the record: `recon/include/SaveGame.h` had stand-in names where retail registers the 1999 name by offset. Pilot, 12 renames: str1c = personality, str2c = bioRichText, flag30 = generic, flag31 = isGenericReservoir, str118/11c/120/124/128/12c/130/134 = birthDate, age, planetOfBirth, assessment, occupation, affiliation, primaryRedactorConcern, callsign; its array `sounds` (+0x3c) has 45 elements that retail registers one by one (CR1, CR2, GN1 ..: names for an enum or a comment, `script_fields.py Pilot`). Campaign, 12 renames: str10 = name, flag14 = usePlanetInv, str18 = scanX, str1c = encyclopedia, str20 = curMission, str24/28/2c = cinematicRec, cinematicSmk, campaignEndSmk, intfe78 = curDate, intfe7c = techLevel, strfe88 = playerTeam, strfe8c = playerRace. TrainingMission (10 fields) and IRCChannel (2): **closed 2026-11-29**, nothing to rename: no class and no raw-offset use in recon/ (the IRC dialog's `channel->name/topic` is the Tribes IRC client's own struct); instead `make_brief.py` now prints a section "Script field names" (retail registerData by offset, the class and its bases), so a class run starts with the 1999 names. | `script_fields.py --check Pilot Campaign` prints differs 1 (the array) and 0; rename with `scripts/header_change.py` (every includer builds, objects unchanged); a `placeholder_names.csv` row per name; `check_state --full` |
| **DONE 2026-11-29 (108th; docstring RE-READ, gate met)** exchange_check.py: re-hash a file whose cached hash disagrees with the manifest (the archive's idea, 2026-11-25; this PC flips bits) | before printing `size or sha256 differs`, read the file again from disk (twice); a fresh hash equal to the manifest = the cache was wrong (rewrite the row, say so) | a made cache row with a wrong hash gives no ERROR and a note; a changed file still gives ERROR |
| Lab proposals from past class runs (owner, 2026-11-25: "put ... in the queue for a later session"; **value**) | the 57 reports in `recon/notes/reports/` (534 KB) hold behaviour the code could not settle; new runs ask at once (skill `starsiege-only` 8a), the old ones never did. ONE cheap agent (sonnet) with a fresh context reads them and returns at most ten candidates in the 8a form (retail address, string or branch, prediction, what the answer decides); the lead checks each (`exchange_check.py X --find`, `sources.py`) and writes the rows. Not a grep: most of the 155 `guess` lines are boilerplate. Pilot first on radar, shields and aimret (their known answer: R-054..R-058). Wait until fewer of our requests to the lab are open (20 on 2026-11-25) | pilot: at least 3 of R-054..R-058 found again; stop rule: one pass, at most ten rows |
| C-rtti-junk (**done 2026-11-25**) | `tables/rtti_classes_retail.csv` has a column `kind`: class 1,210 (mask 1 or 3, 0 < size < 1 MB), type 23 (arrays mask 1024, pointers mask 16), false 52 (sizes in the millions, names like `k`, `Z\n`; every row listed and seen). Readers: names_export, names_census, fork_names --survey take class only, end_markers drops false tpids (file_bounds and dataref_starts_eval keep theirs: measured with them). names_missing_classes.csv re-made (1,285 to 1,210 rows, 61 junk names gone) and re-exported. `class_first_build.csv` keeps its 34 type/false rows (1.004 strings; filter by kind where counted) | done |
| context test for quirk C10 (**done 2026-11-22: none**) | `scripts/probes/c10_context.py`, two rounds on toolPlugin: `tbarCallback`'s phantom frame comes only from the preceding `consoleCallback` (its 27 macro cases; on/off by the number of cases kept, always +248), no context of whole functions gives retail's pair (tbarCallback clean, FlistToolButtons +64). BORLAND_QUIRKS C10; table in `recon/notes/c10_context_2026-11-22.txt`. A next idea would have to explain +64 in FlistToolButtons | done |
| ~~**multiplier** three tool fixes~~ DONE 2026-11-30 (130th: (a) commit_both checks STATUS first, prints "trim N bytes", replayed at 9,040 B; (b) record_run `swap check` line + WARNING, hercplugin2 report warns; (c) matcher.md rule, a rule only, no replay) (owner 2026-11-30; 129th) | (a) `commit_both.py`: the STATUS size is checked FIRST and the excess printed (six failed commits in the 129th session); (b) `record_run.py`: the report's `exact_swapped` against the swaps lines the run really added, warn on a mismatch (the hercplugin2 row copied the earlier run's 3/3); (c) `.claude/agents/matcher.md`: every percentage in a report names its tool (hercplugin3: 56% funcdiff was 24.2% port_file) | each: the 129th case replayed gives the new message |
| ~~**multiplier** `make_brief.py` section "Known elsewhere"~~ DONE 2026-11-30 (130th: `scripts/known_elsewhere.py`, also raw-address names `mADDR`; gate PlayerInfo_g at ccc7ee9~1 and PageB_g at 3c5e2af~1 met, round 2; 3 other cases not replayed) (owner 2026-11-30) | for the run's address range, list what other recon headers already declare there (their `// 0xADDR` comments: stand-in class, method names, member offsets with comments). Why: waitRoomDelegate_p.h held 5 functions and 2 members of GuiPlayerInfoController as `PlayerInfo_g`; the agent did not see them, the rename cost about 17 requests | gate: finds PlayerInfo_g for 0x4ee184-0x4ee888 in the header as it was before recon ccc7ee9, and the five stand-in cases of 2026-11-23 (skill starsiege-only, stuck function step 1); score in the docstring |
| ~~**multiplier** `switch_cases.py`~~ DONE 2026-11-30 (130th: GFXPlugin 20/20 EXACT, one altered case the only row, round 2; `--frame`; HercPlugin first use 0 of 44 EXACT; then the owner's "All": names checked against init (ids right, bias -8 bug fixed), OUT jumps, `--regs`: 3 of 44 EXACT up to registers and frame; commit_both `--main-only`) (new; owner 2026-11-30) | pair retail's and our cases of a big switch through the jump tables (retail ids to case addresses: `decode_command_handlers.py`), print size and match per case. Why: HercPlugin consoleCallback 0x4a5268 had two runs at 24.2% with no per-case view (the frame lines up only when every case exists; helper of the run: `recon/program/tools_hercplugin3/printfalign.py`); DatPlugin and ESBasePlugin consoleCallback wait with the same problem | gate: an already swapped switch function reads 100% on every case and one altered case shows as the only difference; two rounds |
| **multiplier** W-060/W-061 header clash (129th, 2026-11-30): vehicle_p.h holds copies of Weapon.h's 7 weapon classes and of staticShape_p.h's StaticShape; Weapon.h and PlayerManager_p.h hold Vehicle stubs | plan and member check (isFlag20 settled from retail): `recon/notes/w060_header_clash_2026-11-30.md`; `python3 -I scripts/probes/header_clash.py vehicle_p.h Weapon.h turret_p.h staticShape_p.h PlayerManager_p.h` prints OK for every pair, then `tools/check_state --full`; then drop the stand-ins in hercPlugin_p3.cpp |
| **multiplier** WI-1 (name part DONE 144th: tribes_relatives.name_core drops 'irc', same_name_gate unchanged 89/214, 1 wrong; queue scanned with probes/queue_tribes_scan.py: one new back-port lead GuiPaletteCtrl = FearGuiPaletteCtrl.cpp, the rest known or noise; ctor cut DONE as WI-2: probes/vtable_store_labels.py (gate ctors 85/92, dtors 40/40) and wave_items facts) wave_items Tribes check misses renamed classes (144th, 2026-12-01): the draft proposed `textedit2` (class run of "SimGui::GuiTextEdit" 0x4bddb0) and status labels 0x4bdadc "TaggedClass<ESPalette>"; the code 0x4bdadc-0x4be084 is the Tribes file `fearGuiIRCActiveTextEdit.cpp` (class FearGui::FGIRCActiveTextEdit, queue label SimGui::GuiActiveTextEdit). Fix: the Tribes check also matches the queue label's last word (`ActiveTextEdit`) against tribes/ file names, and a range whose first function calls a base ctor is cut there. Found by hand in 6 requests. | the 2026-12-01b draft flags activetextedit as BACK-PORT |
| ~~**multiplier** P7 `tables/header_requests.csv`~~ DONE 2026-11-30 (132nd: record `header_request` in record_run.py, H-001..H-004 written from two fixtures, second call skipped; matcher.md names the record; docstring) (owner 2026-11-30, "good") | header requests sit in the reports only: comptype (MountableDefinition +4 name, CompRec vs MountableDefinition, `sub_419278` takes only the mask), W-058 (esNavMarker_p.h: real Vehicle/HudManager headers), ActionCoordinator's `VehicleCreateRequestEvent` ctor in PlayerManager.h. A `header_request` record in the report's `records` block, written by `record_run.py` into the table (id, header, change, evidence, asking run, state); the `headers` agent then works them in one batch. Makes cheaper: DatPlugin part 2, esNavMarker, ActionCoordinator middle | the three comptype requests and W-058 as rows, written by `record_run.py` from a scratch copy of the comptype report with the block added; two rounds |
| ~~**multiplier** bcc32 5.3 accepts `persist.h` line 227~~ CLOSED 2026-11-30 (132nd, no change needed: `source_check.py` compiles hercPlugin_p3, vehicle_p1j, herc_p1, herc_p1a..c under 5.3 today. It does not help these files: baselines (exact functions whose 5.3 form is in a 5.3 build) herc_p1 1-2 of 10, herc_p1a 1 of 4, herc_p1b 0 of 3, herc_p1c 0 of 1, vehicle_p1j 0 of 1; hercPlugin_p3 has no exact function (consoleCallback 14,812 B under 5.2: none). The Vehicle/Herc files changed after Jan 1999, so `none` there says nothing: no second oracle for the HercPlugin stop rule) (owner 2026-11-30, "good") | `scripts/probes/source_check.py` cannot compile the Vehicle, StaticShape and Herc parts with C++Builder 3 (`C:\CB3`). Find what 5.3 rejects there (a `#if __BORLANDC__ >= 0x530` spelling, not a change for 5.02). Makes cheaper: the stop-rule decision of HercPlugin `consoleCallback` 0x4a5268, the Herc float file 0x49c4c4-0x4a1bfc, the vehicle DIFF functions (a second oracle before a stop rule) | `source_check.py` runs on hercPlugin_p3.cpp and one swapped vehicle part; 5.02 objects unchanged (`tools/check_state --full`) |
| **multiplier** `switch_cases.py` on DatPlugin and ESBasePlugin `consoleCallback` (owner 2026-11-30, "good"; 132nd). **Map part DONE 132nd:** neither switch has a draft, so `--retail-only 0xADDR --ids INIT.cpp` was added (case map: values, 1.000 command name, size, running total, callees, strings; gate 44 of 44 HercPlugin sizes); maps in `recon/notes/switch_maps_2026-11-30/` (DatPlugin 98 bodies 32,077 B, 16 over 600 B; ESBasePlugin 159 bodies 46,596 B, 16 over 600 B): a brief splits the switch into case batches by the running total. Trap found: `command_handlers_retail.csv` `command_id` = 1.004 id, ESBasePlugin 154 of 165 one too high: use `--ids fearPlugin.cpp`. Name trap: function_names_retail 0x4afd38 reads `collectObjects`, it is ESBasePlugin::consoleCallback (fearPlugin.cpp head) | both wait on the per-case problem HercPlugin had (§4a `switch_cases.py` row). Run `--frame --regs` before any agent works them; the per-case table goes into the brief | when DatPlugin part 2 or ESBasePlugin is next |
| `Vehicle::clearAmmo` 0x47a090 is declared `(int, int)` in vehicle_p.h; retail's HercPlugin case passes only `this` (129th) | `retdis.py 0x47a090`: does it read edx/ecx? If not, `clearAmmo()` in vehicle_p.h, callers fixed in one command, `check_state --full` |
| `Control::setUpdate` takes no parameter in our header; retail GuiPlayerInfoController::setEditable 0x4ee6b4 passes `(locked == 0)` in edx (ignored by the callee; 129th, playerinfoctrl report) | `sources.py setUpdate` (Tribes simGuiCtrl.h form); a declared parameter changes the link name: grep every caller first; then strict `try_func.py` on 0x4ee6b4 |
| GuiPlayerInfoController loadFields 0x4ee3c0 (98%: retail loads `[esi+0x44]` before the tag constant in two branches); the agent's permuter run was killed | `scripts/cpp_permuter.py` once (no tokens), results in `recon/notes/permuter/`; then the part with ctor + vtable (C30) if the rest is exact |
| the TWO-NAMES of `name_conflicts.py` (17 on 2026-11-22, four fixed that day; 12 on 2026-11-30 after 0x55ad70 shellMusicDuck, 129th; 0x4ee74c fixed the same session (PlayerInfo_g -> GuiPlayerInfoController view), still 12 because the playerinfoctrl run had added it) (value, cheap; do each when its function's class is worked) | addresses that swapped callers reach under two names (2026-11-22 list in PROGRESS_LOG): give the callers one name and signature (the Tank names where Tank and Herc differ; the retail name where one exists) and rerun the full check. Not urgent: nothing breaks until the function is swapped, and accept_run warns then | `name_conflicts.py` 0 TWO-NAMES for the class worked |
| carried names that the relink contradicts (value, cheap) | done 2026-11-22: `names_from_relink.py --replace` replaced 713 (272 namespace, 41 destructor, 400 other; old names in `tables/names_replaced_relink.csv`); 711 occur in the Tribes source, the two that do not are our guesses (confidence 30) | closed |
| shared classes of the Silent Thunder demo (value, cheap) | done 2026-11-22: `tables/stdemo_shared_classes.csv` (25 classes: 15 streams, 6 GFX, 4 terrain grid; 17 changed size by retail 1.000); the 48 paths are the demo's own game files `s\c\*.C` (PROGRESS_LOG twenty-sixth) | closed |
| small-function job line (**pilot done 2026-11-21: haiku missed**) | job small01 (GuiProfilePack, 14 functions, 2,588 B, no twin): haiku 2 SAME-SHAPE (104 B, twin_verify confirmed), 12 DIFF at 27-73% (funcdiff -S 60-93%: argument order, spills, structure, not register choice as the agent claimed), one try on 9 of them. A haiku no-twin line does not pay; the file goes to a sonnet class run instead (it then gets integration too). A sonnet small-function job would be the only further test, not planned | done |
| ~~file sizes cut short by the split map~~ DONE 2026-11-24 (**blocker**: it misled the order of work) | split_text.py ends a file at its last NAMED function; a file that never compiled had its body in the following ?gap and class rows (grdRender 1,044 B counted, 21,124 B probable; gOGLTx, soundFX, FearDynamicDataPlugin). `scripts/gap_owner.py` credits that chain; `next_targets.py` prints it, `class_queue.py` lists class runs in a Tribes file's chain apart (12 runs, 14,060 B, Sfx::Manager = soundFX.cpp 6 KB) | gate in gap_owner's docstring: 76% on the swapped files, median overshoot 52 B |
| ~~class_queue mislabels~~ DONE 2026-11-23 (SKIP/RELABEL blocks in `class_queue.py`; GUI ranges now start at their own code) | two of the queue's top five rows are not class runs: "ESPluginInstance" 0x49c4c4-0x4a1bfc is the Herc float-code file (Herc virtuals, setPosition, stepPosition, updateMovement; ESPluginInstance only has a vtable user in it), and "SimGui::HudDlgChat+HudDlgScoreBoard+..." 0x4c5d2c-0x4cac64 is a 20,248-byte block of Borland RTTI type descriptors in `_TEXT` (97 GUI class names; 0x4ca938 starts with 0x2b8 = HudDlgChat's 696 B), compiler-made data, not functions. Fix: let `class_queue.py` skip rows whose functions are type descriptors (no calls, the size word equals a class size) and name a run by its constructors, not by any vtable user; the GUI classes' "ranges" all start at 0x4c5xxx for the same reason | the queue's top rows checked against blockmap and the RTTI sizes |
| ~~GUI runs' stray first rows~~ DONE 2026-11-28: inline destructors of a game persist-tag file's tail, `not_class_runs.csv` row 0x4cad64-0x4ce4ac (82 functions, 14,152 B) | GuiVehIcon 0x4cc140, GuiHeadAnimate 0x4cc244, GuiScanxEntry 0x4cc2e0/0x4cc444, GuiShapeView 0x4ccfe8, GuiYNButton 0x4cdf94, GuiButton 0x4ce054 (956 B): one or two real functions per class far before the class's own code, so the queue's range column starts at 0x4ccxxx. Probably one file that touches several GUI classes (a factory or persist block): find the file (callers, `blockmap.py`), then a NOT_RUNS row (`tables/not_class_runs.csv`) or a file run | class_queue `--top 15` range column |
| ~~`make_brief.py` range into a shared block~~ DONE 2026-11-30 (11 accepted runs: 814 extra functions -> 18, 46 missing -> 23; GuiIRCView 770 -> 41 = the queue's count; round 1, score in the docstring; the cut is printed in the brief's "File extent") (**multiplier**, found 2026-11-23) | the brief for GuiIRCView listed 760 functions for a queue row of 41: the row's "at least" range ran into the shared TaggedClass block at 0x4c5d4c and the lead cut it to the core by hand. Make the brief stop at a shared block (the type-descriptor block, a range another file already owns in `tables/split_map.csv`) and say where it cut | the GuiIRCView row gives about the queue's count; scored on five accepted runs of `tables/class_runs.csv` (functions in the brief against functions the run touched), score in the docstring; two rounds at most |
| ~~names carried over from pre-release texts~~ DONE 2026-11-30 (123rd; `scripts/prerelease_names.py`, table `tables/prerelease_names.csv`, gate 14 of 23 in the docstring, two rounds): three new names, 0x4ace84 Vehicle::OrderAttack::process (0.6), 0x4ad060 maneuverEvaluation (0.4), 0x558b9c ChatScheduler::updateChannel (0.4); the rest are console-command texts of known consoleCallbacks or code absent in 1.000. Open: the code renames in vehicleOrders.h/vehicle_p.h (headers request) (value, cheap, 2026-11-24) | about 50 texts in the archive's `R050_strings_by_build.tsv` (kinds assert_like, text; not in retail) start with a function name (`Attack::process`, `parseOrder`, `SetHercOwner`, `SetTurretOwner`, `orderFormation`, `orderSpeed`, `inventory*`, `playAnimSequence`, `cycleCamera`). Per text: the function that uses it in the last build that has it (`xref.py` on that exe), its retail form (`find_in_retail.py`, callees and shape), then the name as a guess with the build and text as evidence in `function_names_retail.csv`. One script, one table; stop after two rounds | `Attack::process` named at a retail address with its 0249 text as evidence |
| ~~the class brief prints the ladder~~ DONE 2026-11-30 (section "Ladder" of make_brief.py; strings table not built) (**multiplier** for S1, 2026-11-24) | `make_brief` should print, for the class: its row of `tables/ladder_lineage.tsv` (renamed ancestor, the step), the first build that has it and its size/slots there (`class_history.py`), and the strings of `tables/ladder_strings_absent.tsv` naming it. A class with an ancestor in a 1996-runtime build (0040, 0064, 0147, ATR2, 0215) is tried there first when the retail form is stuck. First use: HudMtrCtrl and the meters (N-009), HudDlgChat | the brief of `SimGui::HudDlgChat` names `SimGui::HudChat` and build 0064 |
| ~~type-descriptor pins from the RTTI table~~ DONE 2026-11-25: `scripts/xt_pins.py OBJ` (gate 16 of 16 pins; 83% of relink `@$xt$` map, rest pointer/builtin templates; docstring) (**multiplier**, 2026-11-22) | `find_pins.py` finds communals by bytes, so a type descriptor `@$xt$<len><name>` whose bytes differ (fixups, a light class) gives 0 hits; its retail address is the RTTI tpid (work/triage/<retail sha>/classes.csv). A small tool that prints the pin line for every `@$xt$` an object defines (with the length prefix computed: a hand-typed 19 for GuiTabCtrl's 17 cost one check) | the 7 descriptor pins of 2026-11-22 |
| `in_1004` unknowns (1.004 is paused: do only with the owner's go) | 40 rows `unknown`: data rows (no retail address, or addresses such as 0x6b3764 with no 1.004 pair) and functions without a 1.004 pair; they need a data compare by hand. **Trap (2026-11-20):** do not rerun `diff_1004.py` after new function starts: it re-pairs by the current function list, loses pairs (36 rows changed, `differs` -> `unknown` for SimTerrain::processEvent) and was reverted | row filled or reason given |
| IDA Free second opinion (owner's OK 2026-11-20; **shelved by the owner 2026-11-21**: do not run) | **needs the owner first:** IDA Free and its cloud decompiler need a My Hex-Rays account (Hex-Rays FAQ, 2026-11-20); the owner downloads the Linux `.run` installer into `data/tools/` and signs in. Then: install IDA Free, load retail 1.000, export the decompiler output for the functions that stopped at the stop rule (blockers.csv, DIFF lists of the class runs) and compare with Ghidra's; send only the retail 1.000 exe (no recon/, tribes/) | output stored under data/, a count of functions where it reads differently |
| ~~names for the AST node functions of `gram.cpp`~~ DONE 2026-11-25 (PROGRESS_LOG 47th session) | 73 rows named from the relink map (36 functions, 37 `__tpdsc__` type descriptors) | `apply_recon_names.py` |
| an UNPLACED file is diffed before it is judged (**multiplier**, 2026-11-24) | `port_file.py` printed "0 exact, UNPLACED" for `GRAM.CPP` and it was put back; `funcdiff.py OBJ SYM ADDR SIZE` with the address `match_status.csv` holds for the Tribes file showed 99.8%. `port_file.py` should try that address itself for an UNPLACED function (column `tu` = the Tribes path) and print the similarity. Also: `funcdiff.py` marks `mov dword ptr [X], 0xffffffff` as differing (the -1 is normalised as an address on one side only); a swaps line with an upper-case `.CPP` breaks the placement check. Gate: the 614 swapped files score as before. **DONE 2026-11-30** (port_file.py prints `UNPLACED (99.8% at 0x...)` from the match_status address, shown on GRAM.CPP with its row forced to UNPLACED: 100.0% at 0x5ceb04; funcdiff.py compares a negative immediate as a value; swaps.py, find_ready, offset_pairs, addr_comment_lint, parallel_wrap and port_file match `.CPP` case-insensitively. Gate: tu_report.py rows of the 1300 swapped objects before/after identical (12386 rows: 10240 EXACT, 185 CALLS, 524 DIFF, 1437 UNPLACED; none of the three fixes touches tu_report); funcdiff old vs new on 109 DIFF functions: 108 identical, 1 gained (+2.4 points, the -1 case), none lost; limit: port_file's candidates come only from match_status rows of the same `tu`, so a function match_status does not hold (glidesfc hack*) stays plain UNPLACED) |  |
| ~~`standin_sweep.py --named`: the second-tier mark~~ DONE 2026-11-30 (127th; column `2nd tier`, `--second`; gate 3 of 3 rows by hand in round 2, round 1 read 0 because 119 of the 159 functions sit in files without address comments: found by symbol now; result: 4 functions, 3,169 B, all in PlayerManager.cpp, 5 rows) (**multiplier**, 2026-11-30; STATUS T3) | A row counts the open functions that use the stand-in; it does not say which of them are already function-exact and kept out of the relink only by that name (`second_tier.py`: 159 functions, 42,641 B). One more column, the second-tier functions per row, and the rows ranked by it. Gate: for three rows picked by hand the column equals a grep of the stand-in over the files of second_tier.py's list. |
| ~~`record_run.py --not-run`~~ DONE 2026-11-30 (127th; option `--not-run 0xLO-0xHI NAME WHY` and a `not_run` record of the block; gate: the esshapeinst row byte-identical on a scratch copy, one round; matcher.md names the record) | A run that turns out to be no class and no file of its own (esshapeinst = the tail of esDamage.cpp) got its `tables/not_class_runs.csv` row by hand: 3 requests. One option that writes it from the report. Gate: the esshapeinst row as it stands. |
| ~~`part_move.py`: an exact function from a draft into a partial file~~ DONE 2026-11-30 (127th; `scripts/part_move.py DRAFT 0xADDR PART`, gate `probes/part_move_gate.py`, two rounds: block, draft, swaps list and head range byte-identical 4 of 4, the whole part 2 of 4 (a head's free text and the include choice stay the lead's); 5 to 6 s a move; the draft needs a `// 0xADDR` line above the function) (**multiplier**, 2026-11-30) | The lead moved four exact functions (Orbit 0x405518, Fly 0x48c0dc, Tank 0x430730, Herc 0x49c204) with four inline Python scripts and a `sed` over the head comments (requests 36 to 44 of the 126th session), and file and swaps line were 4 min apart (skill `starsiege-only`, step 2b). One command: move the block between two `// 0xADDR` lines, leave the "moved to" line, correct the part's head range, run `swap_preflight.py`, and only on PASS change the swaps line in the same call. Gate: the four moves of recon a5b7adf..HEAD reproduced byte for byte. |

- **Tool proposals from the 53rd session's review (2026-11-25; owner asked for them; measured with `session_review.py`: 101 requests, reading the
  context again 58% of the cost, writing it 26%, output 16%; tool results only 148k characters: the count of requests and the heredocs
  cost, not the output read).** In order of what they save per class run; none built yet:
  P1 DONE 2026-11-25 (accept_run.py --all). `accept_run.py NAME --all`: check, stop on a WARNING, merge, `check_state --full`, `--post` in one command (4 requests -> 1, three runs a day).
  P2 DONE 2026-11-25 (record_run.py). the agent's report ends with a fenced `records` block (new starts, blocker, class_runs fields, stand-ins, quirk text) and a recording tool
     writes the rows, the log entry and the STATUS line with the next W-/C- id (4 requests and the largest outputs of the session -> 1).
  P3 `class_prep.py CLASS`: brief, range, Tribes/fork/debug-build lines, sibling reports, size rule (skill 3a) and the agent prompt, on one screen
     (9 requests before the Shields agent started -> 1 or 2).
  P4 DONE 2026-11-26 (70th: scripts/commit_both.py; stops on a failed or stale gate, a bad table, STATUS over 9,000 B). one commit command: status_update, table_lint, both commits with the attribution lines, backup (5 long commands that day).
  P5 DONE 2026-11-25 (session_review.py --agents; the column "tokens" is in the runs cell). agent tokens in `session_review.py` and a column "tokens" in `class_runs.csv`: the agents are the largest spend and are not measured.
  P6 a yield forecast per queued class, scored on the 90 runs of `class_runs.csv` (functions by size, foreign members that are padding in
     recon/include, unnamed callees): AimReticle cost two agents for 1.9 KB because its large functions wait on Vehicle/Weapon headers.
  P7 `tables/header_requests.csv` filled from the reports, so the `headers` agent works them in one batch before the classes that need them.
  P8 session_start: the "must act" lines (open requests, a failed check, dirty repos) first, under 30 lines; the rest to the log.
  ~~P9~~ DONE (closed 2026-11-30, 134th: the cap is in matcher.md/headers.md since 2026-11-28 (about 50 requests or 120k), the quiet loop is
     `try_func.py`; measured: the 134th headers agent at 42 requests, largest context 106k, against contexts to 405k before) P9 (from P5's first figures: the three matcher agents 11,797k units against the lead's 2,381k; contexts to 405k): cap an agent job at about
     60 requests (matcher.md: report and stop at N requests; the lead starts a fresh one with the report), and make the per-function loop
     quiet (one command that compiles, diffs and prints 5 lines). **multiplier**: the largest saving on the list.
  Skills: a short lead checklist split off `starsiege-only` (it is 9.5k characters at every load); the review of a session as a skill.
- ~~**`session_start.py` takes 137 s**~~ DONE 2026-11-25 (56th): 41 s after the exchange_check hash cache (L-015). Sections timed:
  exchange_check 25 s, next_targets 14 s, the rest under 1 s together. `--quick` would save about 15 s more but can miss a file changed
  without a new manifest; not taken for a check run once per session.
- **DONE 2026-11-25 (`scripts/record_run.py`; since 2026-11-26 it says when a report has no `class_run` record, and `work_coverage.py --reports` lists reports without a row). The hand rows of a class run by a tool** (2026-11-25): after `accept_run.py --post` the lead still writes five rows by hand (function_starts_extra,
  blockers, class_runs, workarounds, the quirk row), twice that day with a heredoc: one recording tool (not written yet) that takes them as arguments and
  gives the next W- and C- id. Check `TOOL_INDEX.md` first.
- **DONE 2026-11-25. Placeholder name sweep** (2026-11-24): renames made before `tables/placeholder_names.csv` with no old name in the code (e.g. the shield
  method names from shieldState.h in six Vehicle files, recon 4554014; twin renames): read them from `git log -p` in recon and add the rows.
  Done 2026-11-25: recon 4554014 (4 method rows; the 2 class rows were there). **Done 2026-11-25 (56th): the rest** by
  `scripts/probes/placeholder_scan.py` (11 rows: findObject, 4 ESDamage methods, 5 ESShapeInstance methods, fTranslucentZTest; 0 left
  but padding). Plain stand-in names without a pattern are found by commit messages only; none left in the messages read.
- **DONE 2026-11-25 (58th, 59th). Workaround sweep of the logs** (2026-11-24): read PROGRESS_LOG and blockers.csv for workarounds (macro, cast, shadow header, stand-in,
  "until the header") that are not yet rows of `tables/workarounds.csv`, and add them; resolved ones too, with the fix.
  **Half done 2026-11-25 (58th):** the live code swept instead (recon .cpp/.h with "stand-in", "until the header", "shadow": 48 files,
  all but three families already rows); W-024 esDamage, W-025 actionCoordinator_p1, W-026 AimRet_p1 (a swapped part, corrects W-022)
  added. **Log half done 2026-11-25 (59th):** 34 keyword lines of PROGRESS_LOG without a W- id read; W-027..W-029, W-031 resolved and
  W-030 (Turret twin structs), W-032 (Object275 = ActionCoordinator, four files; fix named) open added. DONE; casts leave no marker.
- ~~**Three recon names with no table row**~~ done 2026-11-25 (retail bytes by `retdis.py`): getEyeTransform and onSimCameraOrbitEvent start
  4 B earlier (0x430df4, 0x4070d0: the recon addresses were wrong, fixed in function_names_recon.csv and tank_p2g.cpp; a stale draft row
  of 0x430df4 dropped); 0x458864 is a real start the split missed (row 0x458824 covered both 64 B constructors): `function_starts_extra.csv`
  row (recon_reported). Now 1391 of 1391 applied.
- **Recon names sat unapplied** (147th): `apply_recon_names.py` runs only at the end of `carry_names_retail.py`; 232 rows of earlier sessions were applied by chance on 2026-12-02. Cheap: one call in `commit_both.py` after the lint. Also: `tables/notes_acknowledged.csv` has CRLF line ends, so a rewrite with `\n` changes every line (write it with the csv default).
- **Preflight messages** (147th): `swap_preflight.py` reads the objects of the last check, so a part whose callee changed its signature in the same command prints `unresolved external` (aiManeuver_p18 after p7; the full check passed); an address written `0x4260ec` prints the usage text with no reason. Cheap: say both in the message.
- **Pins by bytes** (147th): `find_pins.py` locates a communal by its bytes, so of two byte-identical inline destructors (0x42d96c, 0x42d9ec) it names the first, and a run report carried the wrong one; the relink would not have shown it (HANDOFF_MATCHING trap 18). Cheap: for a destructor or inline virtual print the address in the class's retail vtable slot, and run `vtable_check.py` on the part. Also: `blockmap.py` and `retdis.py` run from the repo root without `-I` (from `work/` they stop on `import calibrate` or the tables path).

- (2026-12-02, friction) A variant round on an inline of a private header: bcc32 takes `#include "x.h"` from the include path, not from the
  source's folder, so a scratch copy of the header is ignored (16 variants came out equal before it was seen). Until `variant_sim.py` can vary a
  header, paste the header into each variant (`recon/program/tools_aiman5/turnlimit/gen.py` does it).
- (2026-12-03, friction, wf_tagged) `class_queue.py` lists `Persistent::TaggedClass<X>` rows (communal runs: create/dump/initFields/deleting dtor + descriptor, emitted where `X::t` is defined; 0x4cf060-0x4d51bc holds ~200 GUI classes' runs) as class runs; they are no parts, they come in by `tools/communal_pins.txt` with the file that defines `t`. Mark them non-rows. A script for the `X::t` definitions and the five pin lines per class is possible (`recon/program/tools_wf_tagged/comm_bytes.py`, report wf_tagged_2026-12-03.md).

## 4. Noted, not packaged
| item | what | when |
|---|---|---|
| Communals in `tu_report.py` | inline and template functions are checked only by the relink | when a relink failure points at one |
| Split map for engine class runs | tie the unnamed engine class runs (Redbook, DebriefDelegate, ...) to files | with S1 (partial files need no file name) |
| File bounds from references | `file_bounds.py` cannot give a file's bounds alone (2026-11-20); the INIT/EXIT records (`tables/startup_anchors.csv`: one static initializer per file) were not tried as boundary marks | when S1 loses time on bounds |
| Runtime banner | done 2026-11-22: the 1998-banner builds are C++Builder 3 (bcc32 5.3) builds, confirmed with the compiler itself, now installed as `C:\CB3` (BORLAND_QUIRKS T1, `TOOLCHAIN.md`) | closed |
| Source check with the second compiler (**multiplier** for PK and S1) | `scripts/probes/source_check.py FILE`: our bcc32 5.3 output searched in the five 5.3 pre-releases. A stuck function found there has the developers' source (stop: compiler state); one missing where the file's baseline is high has not (simVolumetric's five and simGuiFancyList's seven: test every new spelling against both oracles). The Vehicle and Herc parts compile under 5.3 (2026-11-30, 132nd) but their baselines are 0-2 functions: the tool says nothing there | with every PK blocker and every DIFF function of a class run |
| C10: settled as compiler state 2026-11-22 (row kept for its tests; toolPlugin, 14,459 B waiting on two functions that no spelling can fix; owner 2026-11-22: they are `functional` and the file stays out of the relink) | `dBshow.exe` (1998-09-11, `data/github/kingtomato_tribes.tools_extract/TribesModels_3DSMax/dbshow/`) holds toolPlugin.cpp with `tbarCallback` at frame 0xc after the same `consoleCallback` (PROGRESS_LOG 2026-11-22 "Check this"). One round, then stop: (1) compile with `-k-` and pair again (`probes/tool_frames.py`); (2) compare the file's literal pool and what stands before its first function in `dBshow.exe`, in retail and in ours; (3) `c10_context.py` with dBshow's flags: does the on/off set of the 27 cases change; (4) a precompiled header in use moves `FlistToolButtons` (0x14 to 0x1c, retail 0x54) but not `tbarCallback`: try what the image holds (`#pragma hdrstop`, one common header for the library; `recon/notes/c10_pch_multifile_2026-11-22.txt`) | with PK toolPlugin |
| `dBshow.exe` in `toolbin_index.py` | the index takes binaries under 1 MB and one flag set; `dBshow.exe` needs release flags plus `-pc -DDEBUG -x -k -r-` (`probes/tool_flags_sweep.py`). With it `--match` shows where the Sept 1998 engine source differs from a recon file; the only unreconstructed files it names are grdRender, streamio, simGuiScrollCtrl, persist | when one of those four is worked |
| Quirk L3 (was package E2) | what kept unreferenced code in the 1999 link. Costs nothing since 2026-11-21 (the delinked parts carry keep references, `BORLAND_QUIRKS.md` L3); only the historical question is open | with a new lead (a Dynamix makefile, a linker response file) |
| Missing-code scan again (was S2) | `scripts/missing_code_scan.py` over the DIFF functions of unswapped recon files | when a class run leaves a file with many DIFF functions |
| ~~**blocker (STATUS C)** `standin_sweep.py` block rule~~ DONE 2026-11-30 (129th; two rounds: block ends at the first column-0 `}`, and a one-line class no longer captures later file-scope lines; 96 -> 85 rows, `--second` 0 false rows; docstring) | a block runs from a `// 0xADDR` line to the NEXT one. In a draft with few such lines (PlayerManager.cpp since the 128th session: `part_move.py` needs the line) the block of 0x41ccc0 covers lines 568-1488, and `--second` prints 6 rows / 2 functions that no name holds back (PROGRESS_LOG 128th). Fix: end a block at the function's closing `}` in column 0, or use the symbol method when the next address line is not the next function. Gate: the three hand rows of the 127th and chooseTeam = no row; two rounds | before the next `--second` reading |

## 5. What to report at the end of a session
The figures block (`python3 -I scripts/status_update.py`), headline and second tier apart; per package the gate line or the stop
reason; the two commit hashes.
