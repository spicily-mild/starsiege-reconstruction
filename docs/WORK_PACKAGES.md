# Work packages (rewritten 2026-11-20, eighteenth session: open packages only)

Read `CLAUDE.md`, then `docs/STATUS.md`. **The order of work is the "Next" list of STATUS and nowhere else**; this file holds, for
each item of that list, its goal, steps, **gate** (the output that proves it done) and **stop rule**. Open it for the package
you are about to work. Finished packages (F1 partial files, E1 pilot, G1 `functional` status, H1 agents, P1 patch notes) and the
older facts are in `PROGRESS_LOG.md` ("WORK_PACKAGES.md as it stood before the rewrite", tenth and eighteenth session).

## 1. How to work (every package)
1. **Start:** `tools/check_state --full > work/check_full.log 2>&1` in the background (about 2 min) and
   `python3 -I scripts/session_start.py`. The check must end with `ALL CHECKS PASSED`, `PREP: 0 of N swaps fail` and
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
7. **End of a package:** `handoff` skill steps 2-6 (figures, STATUS, PROGRESS_LOG, commit both repos, `sh tools/backup_repos.sh`).

## 2. Facts that steer the open work (measured 2026-11-20, eighteenth session)
- **Headline by day:** 13.26% (11-17), 34.003% (11-18), 42.415% (11-19), 42.928% (11-20). The Tribes back-port line is used up:
  `next_targets.py` lists 27 files not in the relink, 19 of them our own unfinished recon files; the 8 Tribes rows left have at
  most 3 exact functions each.
- **What is left:** 6,728 unstarted functions, 1,566,852 B: class runs with no Tribes file 1,413,360 B, rows in Tribes-named
  files 83,888 B, gaps 69,604 B. By size: 5,341 under 256 B (401,101 B), 1,126 of 256 B-1 KB (542,897 B), 247 of 1-4 KB
  (445,290 B), 14 of 4 KB or more (177,564 B). `class_queue.py`: 709 untouched class runs, 877,008 B, 541,646 B of it in
  functions of at most 1 KB.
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
| S1 | Starsiege-only main line: one class run at a time, skill `starsiege-only` | per class: log entry with written / exact / functional / swapped; `--full` passes | per function: two rounds of variants |
| S2 | missing-code scan over DIFF functions of unswapped recon files | one table from one script; every hit worked or logged | per hit: two rounds |
| TW | twin integration, classes A, B, C (`starsiege-only/twin-integration.md`), one cheap agent | per run: `--full` passes or `skip` logged | 2 tries per run; pause above about 250 tokens/B |
| E1b | whole `PlayerManager` file (0x41b64c-~0x424090) | `--full` passes with the whole file | needs a model of quirk C25 first |
| PK | parked puzzles: simGuiFancyList, simVolumetric, toolPlugin, shellOpenPlugin | `--full` passes with the file | only with a new idea; one bounded attempt each |
| B3 | back-port queue (`next_targets.py`), filler | per file: `--full` passes with it | needs a class layout: log the lead, next |
| E2 | quirk L3 (what kept unreferenced code in the 1999 link) | L3 closed in `BORLAND_QUIRKS.md` | two experiments without a lead |
| T1 | status rows that lie partly in swapped code: split them | no partly covered row larger than one function | delinker needs the old rows: split in match_status only |
| Z1 | end state for a collaborator (when the owner says so) | a fresh session resumes from `docs/START_HERE.md` alone | none |

### S1. Starsiege-only main line
Goal: readable, named, laid-out C++ for Starsiege-only classes, byte-exact and integrated where that comes cheaply.
Steps: the loop of `.claude/skills/starsiege-only/SKILL.md` (queue, brief, file bounds, layout, whole file in address order, per-function
check, partial files, records). Choose runs by cheapness as well as size: many small functions, many strings, names the `.cs`
scripts or the patch notes confirm (`class_queue.py`; top on 2026-11-20: Tank 37,564 B, the Weapon classes 16,440 B, SaveGame
13,300 B, ESPluginInstance 23,668 B, the HUD dialogs 20,344 B).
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

### S2. Missing-code scan (from the simCoordDB lesson, seventeenth session: +9,148 B)
For every DIFF function of an unswapped recon file compare instruction counts under `funcdiff.py -s`; where retail has more,
the first `+` hunk is a 1999 test or call the draft lacks. Build it as ONE script over the functions `port_file.py NAME --all`
reports as not exact (the files of `next_targets.py` with `from` = recon; `tables/tu_report.csv` is of 2026-11-18 and stale),
printing one table: file, function, retail and our instruction counts, the first `+` hunk. Then work the hits in small chunks.
Gate: the table in PROGRESS_LOG and each hit fixed (`--full` passes) or logged. Stop rule: two rounds per hit.

### TW. Twin integration (paused 2026-11-20 at about 210 tokens/B)
Left: class A about 57 runs / 1.7 KB, B (vptr stores) 22 / 1.7 KB, C (literals) 8 / 2.5 KB (`scripts/twin_classify.py`). Recipe
and lessons: `.claude/skills/starsiege-only/twin-integration.md`; skips and open addresses (0x4c4fb0, 0x40a1ac unverified):
PROGRESS_LOG seventeenth (3)-(5). Two twin files sit inside simVolumetric's range (0x66091c, 0x660584): drop their lines if that
file ever swaps whole. Classes B and C need a recipe step each (vtable emission, literal placement) before a cheap agent runs them.
Also open: 534 unstarted functions (33.9 KB) with a matched twin were found by BSim; 237 went through jobs (192 SAME-SHAPE).

### E1b. The whole Starsiege PlayerManager file
All members are function-exact or `functional` except `processEvent` 0x41e00c (97.1% under -S, 79 B longer: spill choices, quirk
C25; nested ifs, C27, tried 2026-11-20 without change) and `missionStart`. Map, merge checklist and the processEvent overview:
`docs/E1B_PLAYERMANAGER_MAP.md`. Needs a model of C25 first (`scripts/probes/ra_tests`). Chat is a separate 1999 file
(0x557634-0x559f34), a later S1 target. Gate: `--full` passes with the whole file.

### PK. Parked puzzles (reasons: `python3 -I scripts/swaps.py list`)
simGuiFancyList 43 of 50 (left: onMouseDown, scrollSelectionVisible, findColumnHit, onRender, renderColumn, onRenderColumnHeader,
resizeChildren); simVolumetric 35 of 40 (frames 0x74 larger); toolPlugin (quirk C10, frame 0x104 vs 0xc); shellOpenPlugin (trap 17,
waits on quirk L3 = E2). Run S2 over them first: a missing 1999 test looks like a register puzzle. Otherwise only with a new idea.

### B3. Back-port queue (filler)
`python3 -I scripts/next_targets.py`, top unparked Tribes file, `backport` skill. Leads: ts_shadow (5 to fix) then
baseShadowRenderImage (an extra 1999 function 0x6615d8); simPlanet (6); fxRenderImage, simTelnetPlugin, simGuiTextList (1 each);
simGuiScrollCtrl.cpp (int thumb code); `SimLight` layout (unlocks simObjectPersTags); tedwindow (`SimTed` 760 B, offsets 4 lower).

### T1. Status rows that lie partly in swapped code
`tables/match_status.csv` has rows that are several retail functions (split-map kinds `class-merged`, `class-run`, `?gap`); the
relink sync credits a row only when it lies whole inside swapped code. Plan: (1) `scripts/status_overlaps.py` lists the partly
covered rows; (2) split each at retail function starts (`tables/function_starts_extra.csv`, `scripts/function_starts.py`), the
split map row the same way (toolchain owner); (3) `--full` and compare the headline: it may only rise by bytes inside swapped
ranges. Gate: no partly covered row larger than one function.

### Z1. End state (started when the owner says so)
Goal: someone else, or a later session with no memory of this work, can resume. Steps: `docs/START_HERE.md` (what the project
is, what is proven, how to rebuild and check, where every table comes from, what is open and why); regenerate the stale tables
(`tu_report.csv`); `second_tier.py`; every parked file with its reason; the exchange export refreshed; both repos bundled and
`data/` backed up off this disk (`scripts/backup_data.py DEST`, needs the owner's location); a final `check_state --full`.
Gate: a fresh session given only `docs/START_HERE.md` reaches ALL CHECKS PASSED and names the next step. Start it when the
owner says so, whatever else is open (the session counter was removed by the owner, 2026-11-20).

## 4a. Cheap work list (owner, 2026-11-18: for when the owner asks for cheap work)
Each item is small, self-contained and low on tokens; take one, finish it with its check, commit, then the next. Add new ones
here; move done ones to PROGRESS_LOG.
**Blocker / multiplier rule (owner, 2026-11-19):** items marked **blocker** (they stop or mislead value work) or **multiplier**
(they make every package cheaper in TOKENS; saving only wall-clock time does not count) are done as soon as the value work needs
them, not only when cheap work is asked for. Mark new items when found.
| item | what | check |
|---|---|---|
| file-end markers in `file_bounds.py` (**multiplier**; done 2026-11-20, missed the gate for hard cuts) | measured on 284 whole swapped files (`scripts/probes/end_markers.py`, two rounds): a block of >= 2 type descriptors with no function between is a file's last item in 30 of 48 (62%), one descriptor 140 of 388, INIT 6 of 71, EXIT 8 of 53; printed as `end hint` lines only. Open: descriptors split by status rows (Tank 0x4309e0-0x430b4c, four in 0x170 B) do not form a block; Vector triples and GUI thunk blocks not measured | score in the docstring |
| gate wording check | `relink_triage.py` on a PASSING relink lists `.data` 6,201 and `.rsrc` 156 differing bytes (p_scane, p_rastdc: retail `DDRAW` text where the relink has zeros) while the verdict says 0 outside `.reloc`, and it prints no anchor section on a pass. Find out in the verdict code what is masked and say it in `docs/HARNESS.md`; not explained in this session | two lines in HARNESS.md |
| ~~verifier on haiku~~ **DONE 2026-11-20: 11 of 11, `verifier.md` model set to haiku** | the second half of the cheaper-model item: one claim re-check with `verifier` on haiku against the lead's own check | counts logged |
| element type at HudManager +0x260 | unparks `simGuiHud2_p1` (460 B): the Vector<T> whose dtor copy is 0x50a204; read HudManager 0x509690/0x509d18/0x430a44 | part unparked |
| ~~cheaper matcher pilot~~ **DONE 2026-11-20: sonnet passed (SaveGame p1), `matcher.md` model set to sonnet** | `matcher` and `verifier` inherit the main model. Run ONE S1 class (or S2 hit) with `matcher` on sonnet and compare exact functions per class with the main model's pilots; `verifier` on haiku for one claim re-check. Keep the cheapest that passes (memory: cheapest agents) | counts logged; agent files updated |
| ~~later-communal drop rule~~ **DONE 2026-11-20** (PROGRESS_LOG nineteenth) | A swapped object that defines a communal whose retail copy lies LATER in link order in a delinked block (InputConfig: `Vector<const char*>` dtor/ctor/resize, retail 0x4233d0/0x423400/0x42341c) grows the relink; a pin only works for an earlier copy (trap 18). Add a rule to `delink_retail.py`/the relink: drop the swapped object's copy when a later delinked piece exports the same name. Owner: toolchain. Test: inputConfig.cpp 40c8c0 6b556c passes `--full` (then check its BSS shift -376 at 0x71d394, PROGRESS_LOG nineteenth) | rule in delink_retail.py, inputConfig swapped |
| stale tu_report (**blocker** for S2 figures) | `tables/tu_report.csv` is of 2026-11-18; the figures block prints its totals. Regenerate (`scripts/tu_report.py`, in the background, to a log) or drop the line | figures line current |
| P1 step 3 | functions changed per patch step (rebuilt 1.002 exe; pair functions as `scripts/diff_1004.py` does), paired with the notes | each changed function listed with a note or "none" |
| console table rows | `tables/console_commands_retail.csv` rows at 0x6110bc (LS::flushTextures, LS::addTerrainTexture ...): none of those strings is in the 1.000 exe; find which build the rows came from and fix or mark them | rows fixed or marked, source named |
| parallel-run review | the 51 names and 67 `differences_1999.csv` rows the 2026-11-18 parallel run recorded unreviewed: check each against retail | each row confirmed, corrected or marked |
| function starts no call reaches | left from the 2026-11-19 item: starts in unswapped code that are neither a call target nor a ret+padding point (about 29% of the truth set); `scripts/function_starts.py` | starts added with their evidence |
| RemapArt from its own source | `data/inbox_picks/dynamix_source/remapArt.cpp` is the Dynamix source of `RemapArt.exe`. Compile it with the calibrated flags against the Tribes headers and compare with the shipped exe: the first test of the flags on original non-Tribes source. Stop if it needs headers Tribes lacks | functions found byte-equal in the exe, or the differing flag named |
| Tribes demo exe | `data/inbox_picks/tribes_demo/Tribes.exe` (Jul 27 / Aug 9 1999). Reference only. Add it to `class_history.py`; count how many functions of already-swapped Tribes files are byte-equal in it | a row per class in the history; one count logged |
| console built-ins | 15 console built-ins (`echo`, `exec`, `eval`, `cls`, `debug`, `export`, `deleteFunctions`, ...) are in the 1.000 exe but not in `tables/console_commands_retail.csv`: find the registration and add the rows | rows added with retail call sites |
| `name_in_1000` check | the 68 names of `tables/cs_command_reference_retail.csv` with `name_in_1000` = n whose short name is not in the exe either: find what 1.000 registers instead, or mark absent; the scripting project needs the answer | each name: retail name or "absent in 1.000" |
| one-fix back-ports | top of `scripts/next_targets.py` with `fix` = 1 and few unplaced (stop if it needs a class layout: log the lead) | `--full` ALL CHECKS PASSED |
| newly compiling files | simGuiCanvas (12 to fix), simGame (6), simInputDevice (4), simInputPlugin (3), simInput (7): `port_file.py NAME`, smallest diffs first | `--full` ALL CHECKS PASSED |
| `in_1004` unknowns | the 18 rows of `differences_1999.csv` still `unknown` (evidence only; 1.004 work is paused) | row filled or reason given |
| guessed names | low-confidence names in `tables/function_names_recon.csv` that the `.cs` scripts or strings can confirm | name and evidence logged |
| check_state speed | time only, NOT a token saver: cache the delinked library parts. Leave it for a cheap-work day | same verdict lines, time measured |

## 4. Noted, not packaged
| item | what | when |
|---|---|---|
| Communals in `tu_report.py` | inline and template functions are checked only by the relink | when a relink failure points at one |
| Split map for engine class runs | tie the unnamed engine class runs (Redbook, DebriefDelegate, ...) to files | with S1 (partial files need no file name) |
| File bounds from references | `file_bounds.py` cannot give a file's bounds alone (2026-11-20); the INIT/EXIT records (`tables/startup_anchors.csv`: one static initializer per file) were not tried as boundary marks | when S1 loses time on bounds |
| Runtime banner | which compiler release the 1998-banner builds used | any time |

## 5. What to report at the end of a session
The figures block (`python3 -I scripts/status_update.py`), headline and second tier apart; per package the gate line or the stop
reason; the two commit hashes.
