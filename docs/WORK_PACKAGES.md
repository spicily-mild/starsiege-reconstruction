# Work packages (rewritten 2026-11-18, tenth session: open packages only)

Read `CLAUDE.md`, then `docs/STATUS.md`, then this file. Each package: goal, steps, **gate** (the output that proves it done),
**stop rule**. Strategy and reasons: `MATCHING_BUILD_PLAN.md` §0a. The finished packages (A1-A3, B1, B2, C1, C2, D1-D3, the
shared-string half of E2) and the facts list of that time are in `PROGRESS_LOG.md`, entry "tenth session: WORK_PACKAGES.md as it
stood before the rewrite"; nothing in them is left to do.

## 1. How to work (every package)
1. **Start:** `tools/check_state --full > work/check_full.log 2>&1` in the background (about 1 min). It must end with
   `ALL CHECKS PASSED`, `PREP: 0 of N swaps fail` and `N recon files swapped in at once ... , 0 of them outside .reloc` (with the
   comma), where N is the file count of the STATUS figures block. If not: stop, `python3 -I scripts/relink_triage.py`, report.
2. **A claim needs its gate.** Paste the gate line in the report. "Compiles", "EXACT" in a per-function diff or "should work" are
   not gates. A failed attempt recorded honestly is a good result.
3. **Stop rules are real.** On a stop: one dated `PROGRESS_LOG.md` entry (tried, still differs, best state), tree left passing
   (`git checkout tools/swaps.txt` if needed), next package.
4. **Escalate instead of guessing** (question at the top of STATUS, stop the package) only for: deleting something you did not
   create, running anything from `data/`, an already swapped file that stops passing. Class layouts from retail evidence and
   guessed names need no owner answer (CLAUDE.md).
5. **Never:** call anything "recovered source"; copy from `tribes/` or `recon/` into `docs/` or `tables/` beyond quoting evidence;
   push; commit `tools/swaps.txt` unless `--full` passed with it; run an exe from `data/` or the code-only exe; store a password.
6. **Cost habits:** long commands to a log in `work/`, summary only. Filter `tables/*.csv`, `data/ghidra_export*`, `work/*.log`.
7. **End of a package:** `handoff` skill steps 2-6 (figures, STATUS, PROGRESS_LOG, commit both repos, `sh tools/backup_repos.sh`).

## 2. Facts that steer the open work (measured 2026-11-18, tenth session)
- **What is left.** `match_status.csv`: 7,909 functions unstarted, 1,941,850 B. By split kind: game 1,211,164 B, engine
  574,004 B, unknown 156,682 B. Of the game part, 1,180,224 B is in class runs whose classes no Tribes file defines.
- **The back-port queue is short.** `scripts/next_targets.py` lists 35 Tribes files not in the relink, about 150 KB together
  (about 5 points of game code). The other unstarted engine code is in Tribes files that do not compile (65) and in class runs the
  split map has not tied to a file (Redbook, DebriefDelegate, Glide::Surface, ...).
- **Size.** Unstarted functions: 6,324 under 256 B (471 KB), 1,246 of 256 B-1 KB (600 KB), 307 of 1-4 KB (571 KB), 32 of 4 KB or
  more (299 KB). 339 functions hold 45% of what is left.
- **The E1 candidates are one Starsiege file with a Tribes sibling.** The event classes 0x420fa8-0x42286c sit inside one game
  block 0x41b64c-~0x424090 (`PlayerManager`, 58 functions, then the events, `PreLoadEvent` with 28 functions, `CDAudio`), about
  35 KB. Only `PlayerAddEvent`/`PlayerRemoveEvent` exist in Tribes (`darkstar/Main/Code/MainPlayerManager.cpp`); Tribes'
  `program/code/PlayerManager.cpp` is the sibling for developer intent. A whole-file swap of 35 KB is not a pilot; hence F1.
- **Backup:** `sh tools/backup_repos.sh` writes git bundles of both repos to `/mnt/c/starsiege_backup` (outside the WSL disk image,
  same physical disk). Nothing is pushed.

## 3. Open packages, in order
| id | package | gate (short) |
|---|---|---|
| F1 | function-granular swaps: **DONE** (partial files, `HARNESS.md` last section) | `--full` passed with gwtool split in two |
| E1 | pilot on Starsiege-only code: **DONE**, decision: Starsiege-only code is the main line (PROGRESS_LOG, tenth session) | 36 functions swapped; 1,096 B function equal |
| E1b | finish the `PlayerManager` file (0x41b64c-~0x424090) whole, then the brief generator and size-sorted queue (plan §6a) | `--full` passes with the whole file |
| G1 | the `functional` status: **DONE** (`tables/functional.csv`, read by `ssdiff status --from-relink`) | 1 function recorded (0x41c5e4) |
| B3 | back-port queue (`next_targets.py`), as filler between the above | per file: `--full` passes with it |
| E2 | quirk L3 (what kept unreferenced code in the 1999 link) | quirk L3 closed in `BORLAND_QUIRKS.md` |
| H1 | agents and parallel work: **DONE** (agent definitions, per-agent work folders, flock) | tested with two runs at once |
| T1 | status rows partly in swapped code: split them (plan in §3 T1; touching ranges already merged) | no partly covered row larger than one function |
| P1 | official patch notes as name and intent evidence for 1.000 (waits on the owner for the text; then a cheap-work item, §4a) | `tables/patch_notes.csv` filled, names recorded |

### F1. Function-granular swaps: DONE 2026-11-18 (tenth session; rules in `HARNESS.md`, last section)
Goal: a file whose functions are only partly reconstructed can still be integration-verified. A swaps line names a recon source
that holds only a contiguous run of retail functions (a "partial file"); everything around it stays delinked.
Steps: (1) Make one partial source from a file already known to match (e.g. two functions of a swapped file, compiled alone) and
check `--prep-only`, then `--full`; this tests the mechanism with no reconstruction risk. (2) Note what the delinker needs: the
run's `_DATA` (string literals of those functions only), vtables the partial object would emit as communals (a partial object
must not emit a vtable the 1999 file emitted elsewhere: keep the key virtual out of it, or check where the communal lands), and
`_INIT_`/`_EXIT_` records. (3) Record the rule in `docs/HARNESS.md` and the backport skill.
Gate: `check_state --full` ALL CHECKS PASSED with at least one partial-file line. Stop rule: if the communal placement cannot be
made to work in two sessions, record why and restrict partial files to runs with no virtuals and no `_DATA`.

### E1b. Next: the whole Starsiege PlayerManager file, then §6a tooling
**State at the eleventh session's handoff (2026-11-19):** all members functional except `processEvent` 0x41e00c; the merge
checklist and a processEvent overview are in `docs/E1B_PLAYERMANAGER_MAP.md` (last two sections). The paragraph below is older.
State after the parallel run of 2026-11-18: all event classes are swapped in as partial files; 32 member functions are byte-equal
(`tables/functional.csv`, files `PlayerManager_w*.cpp`); open are the rest of the 58 members, the three near misses (0x41cac8, 0x41de4c,
0x41d86c), the static initializer, the destructors, CDAudio, and the merge into one source and header. Use the `parallel-run` skill.
Start from `recon/program/code/PlayerManager_p1..p3.cpp`, `PlayerManager_wip.cpp` and `recon/include/PlayerManagerEvents.h`.
Remaining: the 58 `PlayerManager` functions from 0x41b64c (layout from retail; `updateScores` gives +0x44..+0x4b8), the events after
0x421b88, `PreLoadEvent` (28 functions), `CDAudio`, the static initializer 0x422974 (`t` objects), the template communals and the
dtors at 0x423d24-0x423f74. Search the 1999 scripts (`data/extract/pick_nov13/data1_files/scripts/*.cs`, `data/archive/...`) for a
function's strings first. Merge the partial files into one `PlayerManager.cpp` when it is whole. Gate: `--full` passes with it.
Function map with roles (join 0x41cd88 `player::onAdd`, leave 0x41d61c `player::onRemove`, scoreboard, mission flow): `docs/E1B_PLAYERMANAGER_MAP.md`.
Chat is a separate 1999 file (0x557634-0x559f34, `ChatEvent`/`ChatDispatcher`/`ChatScheduler`, plus `ChatPlugin`): a later target.
Then plan §6a: brief generator (decompile, strings, callers, script hits, nearest Tribes file) and the size-sorted queue.

### E1. Pilot on Starsiege-only code (plan §0a M5b): DONE 2026-11-18 (tenth session), result and decision in PROGRESS_LOG
Two data points, so the answer is not biased towards small functions:
- **(a) small:** the event `pack`/`unpack` pairs of 0x420fa8-0x42286c (Starsiege-only; layouts from the `unpack` stores and
  the Tribes sibling `MainPlayerManager.cpp` for the style). Up to 20 functions.
- **(b) large:** one 1-4 KB function of a game class with a clear role (e.g. a `PlayerManager` member, or a HUD control).
Record per function: compile attempts, minutes, result (`matching`, closest diff, or the cause). Swap in through F1.
**Decision rule (fixed before the pilot):**
- (a) matches at median <= 3 attempts and (b) matches within one session: build the §6a brief generator and size-sorted queue
  next; Starsiege-only code becomes the main line, back-porting the filler.
- (a) matches but (b) does not after 15 variants: small and middle functions by matching, large ones by G1 (`functional`) first.
- (a) needs more than 6 attempts per function at the median: stop; record the causes; the plan returns to compiler-behaviour work
  (quirks) before more Starsiege-only reconstruction.
Gate: the numbers and the decision in one PROGRESS_LOG entry, plan §0a updated.

### G1. The `functional` status: DONE 2026-11-18 (tenth session). Add a row to `tables/functional.csv` (`addr, file, reason, checked`); `check_state --full` sets the status; the figures show the count separately.
Rule (plan §9a, made checkable): a function is `functional` when (1) its recon C++ compiles with the calibrated flags,
(2) `scripts/funcdiff.py OBJ SYM ADDR -S` shows no added, removed or changed instruction other than register choice, stack slot
and instruction order inside one basic block, or else each remaining hunk is explained in the recon comment (e.g. "1999 compiler
picks `lea` here"), (3) the call targets and member offsets equal retail's (`funcdiff` aligns them), and (4) the reason it does
not byte-match is written in the recon comment and in `match_status.csv` column `last_fail_class`. It is never counted as matching.
A play check (the relinked exe run with the function swapped) upgrades nothing by itself and needs input automation first.
Steps: let `scripts/status_update.py` (or the tool that writes `match_status.csv`) accept a list `tables/functional.csv`
(`addr, file, reason, checked`) and set the status from it; report the count separately in the figures block.
Gate: one function recorded `functional` and shown in the figures block. Stop rule: none (small tooling task).

### T1. Status rows that lie partly in swapped code (added 2026-11-19, thirteenth session; owner: make a plan)
Problem: `tables/match_status.csv` has rows that are one "function" in the split map but several retail functions (split-map kinds
`class-merged`, `class-run`, `?gap`). The relink sync credits a row only when it lies whole inside swapped code. Measured
2026-11-19: 44 non-matching rows overlapped swapped code by 28,850 B; merging touching ranges (done, `ssdiff.py`) credited 26 of
them (+16,896 B); the rest overlap only partly, the largest 0x60bd00 (9,428 B, 5,726 B of it inside ts_material + ts_matRender).
Plan: (1) a script that lists the partly covered rows (the measurement above, as `scripts/status_overlaps.py`); (2) split each such
row at retail function starts (`work/out1000/functions.csv` from analyze_binary, or `data/ghidra_export_retail` via gfn.py), keeping
names from `function_names_retail.csv`; the split map row (`tables/split_map.csv`) splits the same way (toolchain owner, since the
delinker reads it); (3) re-run `check_state --full` and compare the headline: it may only rise by bytes now inside swapped ranges.
Gate: `--full` passes and the overlap script prints no partly covered row larger than one function. Stop rule: if the delinker
needs the old rows, keep the split in match_status only and record why. Saves tokens later: the headline stops undercounting, so
sessions stop investigating "why did the figure not move".

### P1. Official patch notes as evidence for 1.000 (added 2026-11-18; DONE 2026-11-19: steps 1, 2 and 4 in `tables/patch_notes.csv`, 51 notes; step 3 open)
**DONE (thirteenth session 2):** gate met: `tables/patch_notes.csv` has every note of the 1.002/1.003/1.004 readmes, each with retail functions or "none found" (35 with addresses, 12 "none found", 4 absence-only). Step 3 (changed-function pairing for 1.002) not done: the patched exe has a shifted layout. See PROGRESS_LOG.

**2026-11-19 (twelfth session):** the notes are recovered byte-exact from the patches without running them: `scripts/rtpatch.py`
(stdlib port of rtptool; the readmes are compressed type-2 records), text in `data/patches/readmes/<patch>/` (readme_1 = 1.002,
readme_2 = 1.003, readme_3 = 1.004, Mission_Editor_Readme.html, patched readme.txt/htm). Patched exes in `data/patches/out/`
(1.002 also as `data/builds/Starsiege_1002_patch.exe`; official 1.004 = the Action Pack exe). The "Needs from the owner" below is
done; go to the steps. It is a cheap-work item (§4a).
Goal: use Dynamix's patch notes (1.000 -> 1.002/1.003/1.004) to name and explain retail 1.000 code. This changes no target bytes; it
serves names, roles and the "is this bug intended" question.
- **Have:** the official patches in `data/archive` (`s1000to1003usa.exe`, `s1000to1004_usa.exe`/`_uk.exe`, `s1002to1003usa.exe`,
  `s1002to1004_oem.exe`, `s1003to1004_usa.exe`, vault `sspatch1002US.exe`), RTPatch format (`patchw32.dll`). Their notes are
  `README_1.txt`..`README_3.txt`, packed and compressed inside them; no installed copy is in `data/`. `DynamixStarsiege/readme.txt`
  is the community 1.003r/1.004r release (not Dynamix notes).
- **Needs from the owner (one of):** the README files from an installed, patched game on an old PC; or the owner runs
  `s1000to1003usa.exe` and `s1003to1004_usa.exe` on a scratch copy of the 1.000 install (sessions never run the patch programs),
  which also gives official 1.003/1.004 exes; or public copies of the 1999 notes. Put them under `data/patch_notes/`.
- **Steps once the text is there:** (1) one row per note in `tables/patch_notes.csv` (`version, note, strings/terms, retail
  functions, confidence`); (2) match each note's terms against retail strings and functions (`scripts/blockmap.py`,
  `scripts/xref.py`, the retail console-command and script-callback tables); (3) where a patched exe exists, list the functions
  that changed per patch step (instructions compared as in `scripts/diff_1004.py`) and pair notes with changed functions;
  (4) record names as guesses with the note as evidence (recon comment, `differences_1999.csv` names column, PROGRESS_LOG);
  (5) mark retail bugs a later patch fixed as "intended in 1.000" in the recon comment, so nobody "fixes" them from Tribes.
- **Uses:** naming Starsiege-only functions (with the scripts, E1b); explaining retail-only differences (e.g. the ScrollCtrl/Control
  members absent in retail and the demo but present before and after); choosing which 1.004 functions need work later (1.004 work
  stays paused until 1.000 is complete).
Gate: `tables/patch_notes.csv` exists with every note of the available READMEs, and each note has retail functions or "none found".
Stop rule: notes that name nothing findable get "none found"; no guessing beyond the strings.

### B3. Back-port queue (filler)
Run `python3 -I scripts/next_targets.py` and take the top unparked file; the backport skill has the loop. Known leads: ts_shadow
(5 to fix) then baseShadowRenderImage (an extra 1999 function 0x6615d8); simVolumetric (frames 0x74 larger); simPlanet (6);
fxRenderImage, simTelnetPlugin, simGuiTextList (1 each); simGuiScrollCtrl.cpp (int thumb code); `SimLight` layout (unlocks
simObjectPersTags); tedwindow (`SimTed` 760 B, offsets 4 lower); simCoordDB's 1999 `findIntersections` (helper 0x57d484).
Gate per file: in `tools/swaps.txt` and `--full` ALL CHECKS PASSED.

### E2. Quirk L3
What kept unreferenced code in the 1999 link while ILINK32 drops an unreferenced object. Gate: `BORLAND_QUIRKS.md` L3 closed with
an experiment. Stop rule: two experiments without a lead, record and park.

## 4a. Cheap work list (owner, 2026-11-18: high-value targets are the default; this list is for when the owner asks for cheap work)
Each item is small, self-contained and low on tokens; take one, finish it with its check, commit, then the next. Add new ones here,
strike done ones (move the line to PROGRESS_LOG). Done in the tenth session: agent definitions, `functional` status, 1999-difference
rows, retail-address tables, parallel-agent settings, handoff-doc fold, class history, four one-fix back-ports.
**Blocker / multiplier rule (owner, 2026-11-19):** items marked **blocker** (they stop or mislead value work) or **multiplier** (they
make every package cheaper in TOKENS; saving only wall-clock time does not count) are done as soon as the value work needs them, not only when cheap work is asked for. Mark new items when found.
| item | what | check |
|---|---|---|
| P1 step 3 | P1 notes DONE (thirteenth session). Left: functions changed per patch step (rebuilt 1.002 exe; pair functions as `scripts/diff_1004.py` does), paired with the notes | each changed function listed with a note or "none" |
| console table rows | `tables/console_commands_retail.csv` rows at 0x6110bc (LS::flushTextures, LS::addTerrainTexture ...): none of those strings is in the 1.000 exe; find which build the rows came from and fix or mark them | rows fixed or marked, source named |
| parallel-run review | the 51 names and 67 `differences_1999.csv` rows the 2026-11-18 parallel run recorded unreviewed: check each against retail | each row confirmed, corrected or marked |
| missing function starts | DONE 2026-11-19 (sixteenth session, PROGRESS_LOG (5)): 623 confirmed starts from the swapped objects + 295 call-target starts in `tables/function_starts_extra.csv`, split by `ssdiff sync_relink`; `blockmap.py`'s `MORE STARTS?` is only 59% precise / 47% recall, use `scripts/function_starts.py` instead. Left: starts in unswapped code that no call reaches (about 29% of the truth set was neither a call target nor a ret+padding point) | -
| RemapArt from its own source | `data/inbox_picks/dynamix_source/remapArt.cpp` is the Dynamix source of `RemapArt.exe` (Action Pack and beta1 builds, 1996 banner; INBOX_REVIEW §2). Compile it with the calibrated flags against the Tribes headers and compare its functions with the shipped exe (`find_in_retail.py --exe`-style search or `funcdiff.py`): the first test of the flags on original non-Tribes source. Stop if it needs headers Tribes lacks | functions found byte-equal in the exe, or the differing flag named |
| Tribes demo exe | `data/inbox_picks/tribes_demo/Tribes.exe` (build strings Jul 27 / Aug 9 1999; Borland, 1998 runtime banner). Reference only. Add it to `class_history.py` (class sizes after retail), and count how many functions of already-swapped Tribes files are byte-equal in it (how far the public Tribes source is from an Aug 1999 build) | a row per class in the history; one count logged |
| console built-ins | 15 console built-ins (`echo`, `exec`, `eval`, `cls`, `debug`, `export`, `deleteFunctions`, ...) are in the 1.000 exe but not in `tables/console_commands_retail.csv` (registered another way): find the registration and add the rows | rows added with retail call sites |
| `name_in_1000` check | the 68 names of `tables/cs_command_reference_retail.csv` with `name_in_1000` = n whose short name is not in the exe either (ME::, LS::, list/popup, 10 others): find what 1.000 registers instead, or mark absent; the scripting agent needs the answer (AGENT_PLAN_SCRIPTING §1) | each name: retail name or "absent in 1.000" |
| one-fix back-ports | top of `scripts/next_targets.py` with `fix` = 1 and few unplaced (stop if it turns out to need a class layout: log the lead, see simWorld, LS_IO) | `--full` ALL CHECKS PASSED |
| newly compiling files | simGuiCanvas (12 to fix), simGame (6), simInputDevice (4), simInputPlugin (3), simInput (7): `port_file.py NAME`, take the smallest diffs first | `--full` ALL CHECKS PASSED |
| `in_1004` unknowns | the 18 rows of `differences_1999.csv` still `unknown` (evidence only; 1.004 work is paused, so low priority) | row filled or reason given |
| retail tables | DONE 2026-11-18: 14 tables have `_retail` copies (`scripts/retail_tables.py`); function columns map well, sites inside changed functions less (e.g. definition_fields 25/445, ted call sites 0/84): improving those needs instruction-level alignment | - |
| check_state speed | time only, NOT a token saver (the check runs in the background, its output is read as 3 lines): leave it for a cheap-work day (owner, 2026-11-19: tokens are the limit, not time). Cache the delinked library parts (STATUS: could halve `--full` again) | same verdict lines, time measured |
| guessed names | names from reconstruction go in `tables/function_names_recon.csv` (applied by `scripts/apply_recon_names.py`, also run by `carry_names_retail.py`); 20 pilot names in. Still open: low-confidence names the `.cs` scripts or strings can confirm | name and evidence logged |
| split map fixes | DONE 2026-11-18 as a table: `tables/split_verified.csv` (230 files, written by `check_state --full` via `scripts/split_verified.py`) overrides `split_map.csv` where they disagree (179 of 230 swaps did); rewriting split_map rows themselves is not cheap | - |

## 4. Noted, not packaged
| item | what | when |
|---|---|---|
| Agent definitions (H1) | DONE 2026-11-18: matcher and verifier describe the backport-skill loop and the check_state gate; toolchain owns the delinker and linker rules; splitter marked superseded (file kept). | - |
| Parallel agents (H1) | DONE 2026-11-18: `SS_WORK`/`SS_SWAPS`/`SS_RELINK` and a `flock` in `check_state` (`HARNESS.md`, Parallel agents). | - |
| 1999 differences | DONE 2026-11-18: the prose of `HANDOFF_MATCHING.md` §6 is in `tables/differences_1999.csv` (22 rows, evidence from the recon comments) | - |
| Communals in `tu_report.py` | inline and template functions are checked only by the relink | when a relink failure points at one |
| Split map for engine class runs | tie the unnamed engine class runs (Redbook, DebriefDelegate, ...) to files | after F1 (partial files need no file name) |
| Handoff docs | DONE 2026-11-18: `HANDOFF_REVIEW.md` and `HANDOFF_UPDATE_2026-11-16b.md` folded into `PROGRESS_LOG.md` (verbatim, at the end); kept: `HANDOFF.md` (naming pipeline), `HANDOFF_MATCHING.md` (matching track), `STATUS.md`, `NEXT_SESSION_PROMPT.md` (used by the handoff skill). | - |
| Runtime banner (F6 of the old list) | which compiler release the 1998-banner builds used | any time |

## 5. What to report at the end of a session
The figures block (`python3 -I scripts/status_update.py`); per package the gate line or the stop reason; the two commit hashes.
