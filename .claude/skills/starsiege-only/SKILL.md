---
name: starsiege-only
description: Reconstruct a Starsiege-only class or file (no Tribes source) from the retail 1.000 exe - pick it from the class queue, make the brief, decide the 1999 file's bounds and the class layout, write the file, swap in what matches as partial files and record the rest as function-exact. Use for the Starsiege-only main line (WORK_PACKAGES S1), a class run from class_queue.py, a make_brief brief, twin jobs and twin integration.
---

# Starsiege-only code (no Tribes file to start from)

This is the main line since the E1 pilot (PROGRESS_LOG tenth session) and the owner's decision of 2026-11-20: widest readable
coverage of Starsiege-only code, byte-exact where it comes cheaply. Tribes files go through the `backport` skill instead; its
`traps.md` and `docs/BORLAND_QUIRKS.md` apply here too. Everything written is a reconstruction; every name is a guess with a
confidence until a string, a script or a patch note confirms it.

## Loop for one class run
1. **Pick.** `python3 -I scripts/class_queue.py --top 15`. Prefer runs with many small functions and many strings (console
   plugins, classes the `.cs` scripts name: names and intent come almost free). Before a brief (2026-11-26: three of the top 15 cost a
   brief each and were not classes): `grep -i NAME tables/class_runs.csv` (a row = the file is done; its `left` column says what the
   rest is); a run that is a known file's tail goes to NOT_RUNS in `class_queue.py` with the evidence. The `Not worked` list of an
   earlier run's report (`recon/notes/reports/`) often names Tribes files next door: those come first (rule 2a). Leave the giant switches
   (`ESBasePlugin::consoleCallback` 47 KB, `DatPlugin::consoleCallback` 32 KB) for the `functional` tier.
2. **Brief.** `.venv/bin/python -I scripts/make_brief.py CLASS` writes `work/briefs/<CLASS>.md` (RTTI, vtable, strings and callees
   per function, Tribes headers of the bases, Ghidra decompilation). Read it instead of the project.
   Its "Twin code" section (2026-11-20) lists functions of the range a twin job already wrote: the agent copies them (85 of
   the 119 twin runs lie inside queued classes). Its "Script evidence" section (since 2026-11-20) lists the console commands handled in the range (command id, case address,
   the exe's usage text with parameter names), script argument -> member offset rows and guessed names, from the scripting
   project's tables at retail addresses (`tables/*_retail.csv`, made by `scripts/retail_tables.py`). It names plugins and
   classes the RTTI does not. Its "Game evidence" section (since 2026-11-22) lists, for those commands, what the lab saw the
   running game do (return values, server ends, messages; `tables/from_lab_engine_facts.csv`) and the 1.000 sweep answers
   unknown / crash / hung: behaviour to explain from the code, not to work out again; a run that is missing is asked of the lab.
   A class inside a merged run (`class:A+B+C`, the HUD meters; since 2026-11-25): `make_brief.py CLASS` takes the range from
   `file_bounds.py CLASS` (line `class range`: first vtable user to the GUI file-end marker, 4 of 4 right; without a marker only a lower
   bound, then give START END). The brief's range IS the file there; say so in the agent prompt.
2a0. **Every decision starts from our sources (owner, 2026-11-25; CLAUDE.md):** `python3 -I scripts/sources.py WORD [WORD2]` for each
   class, member, callee and signature the file needs, BEFORE writing a declaration, a stand-in, a cast or a raw offset: recon/include
   and the matched recon code, Tribes, forks, Tribes 2, the June 1999 debug build, the tables, side by side. A class already in
   recon/include is used, never re-declared as a `_dc`/`View`/pad stand-in.
2a. **Tribes first (owner, 2026-11-23: "Make sure you're using Tribes source files to inform your decisions before starting work").**
   Read the brief's "Tribes relatives" section (`scripts/tribes_relatives.py`: the class name under any namespace and the range's
   strings in `tribes/`; gate 90% first, 95% top 3). A class-name hit or several distinct strings = a Tribes file: back-port it
   (skill `backport`) and tell the agent so. A clean section is not proof (strings see under half of known pairs): also read the
   Tribes game folder for the same job under another name (`ls tribes/program/code | grep -i WORD`; its headers are NOT in the tree). SmackerCtrl was queued Starsiege-only and is Tribes `FearGui::SmackerCtrl` (19/19 exact).
   **The game headers exist as a third party's re-creation** (AlexHuck's fork; owner, 2026-11-23: "the class names etc are likely HIGHLY informed you
   need that information"). The section prints the class of the same or a similar name; read it (`python3 -I scripts/fork_names.py CLASS --body`,
   `--grep WORD` for an id, enum value or member) and take class, base, method and member NAMES from it (cite "fork header (AlexHuck)", a guess
   with its confidence); member order, sizes and constant values are decided from retail as always. `fork_names.py --survey` lists every retail class with such a relative.
3. **Decide the file's bounds before writing.** A class run is not the 1999 file. The brief's "File extent" section
   (`scripts/file_bounds.py`) gives the vtable users (a class's first constructor is usually the file start), a lower-bound
   range and how far the file may reach. It is a hint (measured: right or too narrow in 70% of 184 swapped files, too wide in
   25%): read the functions between the range and `may reach` (other classes of the same file, template functions, thunks) and
   the data from the first literal to the last vtable. Record the bounds and the evidence in the file's first comment.
4. **Layout from retail evidence** (`scripts/class_layout.py`, `class_vtable.py`, `xref.py --member`, the RTTI size), written in
   a private header `recon/include/<file>.h` that nothing else includes, with the evidence in a comment. A change to a shared
   header goes through the `headers` owner. No owner answer is needed for a layout or a guessed name.
   **A class a data `.cs` fills (owner, 2026-11-28):** retail registers such a class's fields by name, type and offset, so the
   1999 member names are known before the header is written: `python3 -I scripts/script_fields.py CLASS` (nine classes:
   ScanXEntry, EncyclopediaEntry, MissionBriefObjective, MissionBriefInfo, DropPoint, Pilot, Campaign, TrainingMission,
   IRCChannel), and `.venv/bin/python -I scripts/script_fields.py --check CLASS` once the header exists (`differs` = rename).
   `sources.py` prints the rows. For any other struct that scripts fill, read the call that registers its fields (a name string
   next to an offset) and the data `.cs` that sets them before a stand-in name is written.
5. **Write the whole file in retail address order.** Search the 1999 scripts for each function's strings first
   (`data/extract/pick_nov13/data1_files/scripts/*.cs`), then `tables/patch_notes.csv` and the scripting project's tables
   (`tables/from_scripting_*.csv`) for names and intent. No inline asm, `__emit__`, byte arrays or absolute addresses.
6. **Per function:** `cd work && ../.venv/bin/python -I ../scripts/port_file.py NAME --all`, then
   `scripts/funcdiff.py OBJ SYM ADDR -s`: read the FIRST `+` hunk before anything else (a 1999 test or call the draft lacks
   looks like a register puzzle further down; simCoordDB, seventeenth session). `scripts/try_variants.py` for spellings.
   **Stop rule: two rounds of variants that do not move the first difference: leave the function, note what differs in the
   recon comment, go on.** It still counts in the second tier if it is exact, and as `functional` (the rule in WORK_PACKAGES S1,
   `tables/functional.csv`) if only register choice, stack slots or order inside a block differ.
7. **Integrate what matches.** Whole file exact: `port_file.py NAME --apply`, then `tools/check_state --full`. Otherwise cut
   (before ANY line goes into `tools/swaps.txt`: `python3 -I scripts/swap_preflight.py SRC ADDR [DATA]`: strict compare of every
   function, who owns the range already (by address, not by file name), data placement, unresolved externals; seconds, not a relink)
   partial files `<file>_pN.cpp` at function starts (`docs/HARNESS.md`, section "Partial files": a part's literals must end on a
   dword in retail; the part with the key virtual emits the vtable). When no cut is possible (GuiFancyList: literals end
   mid-dword and the vtables follow all literals), park the line with its reason (`python3 -I scripts/swaps.py park NAME "why"`).
8. **Record** after each passing check: PROGRESS_LOG entry (what retail shows, what was inferred, the command that shows it),
   names in `tables/function_names_recon.csv`, a row in `tables/differences_1999.csv` per 1999 difference, new compiler
   behaviour in `docs/BORLAND_QUIRKS.md`, `python3 -I scripts/status_update.py`, commit both repos.
8a. **Lab proposals (owner, 2026-11-25: "Go ahead"; at most three per run, none is fine).** Ask while the run is in context: a
   proposal costs one request row now and a re-read later. Sources: the report's `Lab proposals` section, and
   `.venv/bin/python -I scripts/retail_console_vars.py --range LO:HI` (the run's `$` variables; UNKNOWN = in no script, no lab table,
   no request). Only behaviour the code cannot settle (what a value means, which state picks a branch, what the player sees), never
   what a matched function already shows. Each names the retail address and string or branch, a prediction, and what the answer
   decides (a name, a member, the meaning of a value). Before the row: `exchange_check.py X --find WORD` and `sources.py WORD`
   (Tribes may explain it). Then a row `R-nnn` to the lab in `docs/EXCHANGE_REQUESTS.md` that names the class run.

## Compiler forms that decided pilot functions (details: BORLAND_QUIRKS §1, C25-C27)
- The operand order of a relational compare is kept: `a > b ? ...` and `b < a ? ...` load in opposite order.
- `bool r = true; if (!f()) r = false;` gives `mov bl,1 / test / jne / xor ebx,ebx`; `bool r = f();` does not.
- `if (a >= b) return false; return true;` gives `jl / xor eax,eax / ret / mov al,1`; `return a < b;` gives `setl`.
- Nested `if`s and `&&` compile differently (C27); a named `Point2I` copy differs from a temporary.
- A frame larger than ours usually means inline accessors with by-value parameters or returns in the 1999 headers.
- A one-operand difference that is a member offset or an allocation size is a layout difference (C9), not code.

## Twins (functions with an already matched near-twin; cheap-model work)
`tools/bsim_build`, `tools/bsim_similar`, `python3 -I scripts/sibling_finder.py` find them; `scripts/twin_jobs.py` writes
`work/twins/jobs/jobNN.md`; agent `twin-matcher` works one job (pass `model: haiku` for a first pass, the default sonnet for
leftovers from `scripts/twin_leftovers.py`); `scripts/twin_verify.py JOB` re-checks every claim and keeps the sources in
`recon/twins/`. Integration into the relink: `twin-integration.md` in this folder (runs from `scripts/twin_classify.py`,
call names from `scripts/twin_calls.py`, results appended to `recon/twins/integrate_results.csv`).
`work/` is not backed up: anything worth keeping from a job goes to `recon/twins/` (sources, job files, results).

## Working a class with ONE agent (how the 2026-11-20 session ran; sonnet `matcher`, the lead checks)
1. Lead: queue, brief, a first look at the bounds (what precedes the first constructor, what follows the last vtable user, the
   brief's "Script evidence"). A brief's `file, at least` range was several 1999 files three times out of five: tell the agent so.
2. Agent prompt = target range, what is known about the bounds, the brief path, the private header name, nothing else: the
   standing rules (work folder, no edits outside its files, verdicts, parts, stop rule, gate, report to a file) are in
   `.claude/agents/matcher.md`. One agent per class, a fresh one per class (a second task in the same agent stopped early).
   Name ONE skill in the prompt (2026-11-30): `backport` when `make_brief.py` prints a Tribes file with the class under "Tribes
   relatives" (GuiPopUpMenu was queued Starsiege-only and was Tribes' fearGuiPopUpMenu.cpp, 14 of 14 exact in one run), else
   `starsiege-only`; popupmenu was given both and read 30 KB of skills. The lead reads the lines `make_brief.py` prints (range,
   relatives), not the brief: the agent reads that.
2b. **While the agent runs, the lead keeps the relink's inputs still (2026-11-30).** Side work stays out of `recon/include` and out
   of every file that has a line in `tools/swaps.txt`; if such a file must change, the file and its swaps line change in ONE command,
   never minutes apart (126th: the lead moved a function into simCameraFly_p1.cpp at 23:14:52 and changed that line at 23:18:50;
   the agent's full check, started in between, failed on that file after 5 min and ran a second time). Safe meanwhile: tables, docs,
   drafts that are in no swaps line, `standin_sweep.py [--named]`, reading for the next brief. An exact function goes from a draft into a
   part with `scripts/part_move.py DRAFT 0xADDR PART` (2026-11-30: part, draft and swaps line in one call, only on a preflight PASS; it
   refuses while a check runs).
3. Lead accepts (2026-11-25, two commands; `scripts/accept_run.py`, `scripts/record_run.py`, gates in their docstrings):
   `.venv/bin/python -I scripts/accept_run.py NAME --all` (the check: every function of every added part compared with retail at its swaps
   address, raw bytes; it stops before merging on a part not 100%, NO OBJECT, NOT MERGED or WARNING; else merges, runs `tools/check_state --full`
   (several minutes, log work/check_full.log) and on ALL CHECKS PASSED the `--post` step; on a failed relink it prints the `relink_triage.py`
   hint and leaves the merged lines: revert or park them, never leave it failing; `--dry` shows the steps; `--since REV` re-checks merged
   parts). Then `python3 -I scripts/record_run.py NAME` (`--dry` first): from the report's `records` block the `recon_reported` start rows (with
   retdis lines to look at), blockers.csv, class_runs.csv (with the agent's tokens), workarounds.csv, the quirk row, the PROGRESS_LOG entry,
   and a suggested STATUS line (a record that is in the tables already is skipped and printed, e.g. a start that `--post` has written as
   `confirmed`; only a contradiction refuses, 2026-11-27). By hand after it: STATUS (the State line; Next item S1), commit both repos, `sh tools/backup_repos.sh`. A byte-identical twin reads 100% at
   its sibling's address too: for twins only the relink proves the place.
3a. **Size the run (2026-11-25).** One agent finishes a file of about 7 KB (Shields: 20 functions written, 16 in, 4.5 KB). A 19 KB file
   (AimReticle) came back with 3 functions in (1.7 KB) and 9 first drafts: for a file over about 10 KB, or with functions over 2 KB, plan
   two agents from the start (run 1: the ctor, the layout and every function under 1.5 KB; run 2, fresh: the large ones, with run 1's
   report as its brief) and name the order of the functions in the prompt. Functions reported NOT WORKED are not at the stop rule:
   they go to a fresh agent; rule 4 below is for DIFF at the stop rule only.
   **The agents are the spend (measured 2026-11-25, `session_review.py --agents`):** Shields 5,318k units in 144 requests (context to 405k),
   AimReticle 4,417k and 2,062k, against 2,381k for the lead's whole session. An agent cannot `/clear`, so its cost grows with the square
   of its length: give one agent about 60 requests of work (a group of functions), not a whole large file, and a fresh agent the next group.
   Before `--merge`: read accept_run's WARNING lines (a line the report does not list), and treat an "overlaps <Class>_<addr>.obj"
   blocker as "already in the relink by a twin file" (`grep -i ADDR tools/swaps.txt`).
4. **No second pass by the agent on functions at the stop rule** (Weapon: +644 B for a whole pass). The lead takes ONE look at
   the function that blocks the most exact bytes (`tables/blockers.csv`), `funcdiff -s` then `--slots` first: compactSlots fell to
   the frame layout in three variant runs.
Vehicle classes (Tank, Herc; expect the same of Flyer and Drone) are THREE files each: A sim/events ending with a static
ctor/dtor pair, type descriptors and four inline virtuals; B eye/camera/mount starting with an Axis/Timer helper-set copy; C net and
persist ending with the TaggedClass block. A block of type descriptors ends a file in 62% of cases only (`file_bounds.py` end hints).
File-end markers seen (use them for bounds): a GUI class ends with eight or nine 8-byte Responder thunks and a 252-byte block (`file_bounds.py CLASS` finds it); a file's
template instances (Vector<T> dtor/ctor/resize triples of 48/28/152 B), its static constructor/destructor pair and its type
descriptors come last; a plugin's commands (`Script evidence`) mark its file; a function called from only one place outside the
range belongs to the caller's file. Yields on 2026-11-20/21 (vehicle classes, per agent run): Herc head 0.9 KB, Tank head 2.4, Tank B 1.8, Tank C tail 2.5, Tank C
head 0.6, Herc tail 3.4 KB (the tails and the runs with a matched sibling yield most). HUD meter files (2026-11-25): Radar 6.0 KB of 19 KB, Shields 4.5 of 7.0, AimReticle 1.7 of 19.4 on the first pass. Yields the day before: SaveGame 7.7 KB, Weapon 3.2 KB in two
runs, HUD 2.8 + 0.5 + 4.1 KB, Vehicle orders 2.5 KB, InputConfig 3.2 KB (after a delinker rule); about a third of the bytes
written went in on the first pass, the rest waits in `tables/blockers.csv` and the second tier.

## When a function is stuck (order of cheapness)
1. `funcdiff -s`: the FIRST `+` hunk (a missing 1999 call or test; a variable kept on the stack is one that is used again later, C34).
   A call whose pushes differ: `.venv/bin/python -I scripts/stack_width_check.py` (does a callee's declared stack width disagree with
   retail's `ret N`?) and `scripts/name_conflicts.py` (does a caller use another name?).
   **A caller that uses a stand-in name** (UNRESOLVED-AFTER-SWAP: `AimObj`, `BindingList_g`, `PageB_g`, `HudScoreList`, a free
   function for a member; five runs on 2026-11-23): the lead renames the stand-in in the caller's private header to the real class
   and the agent's method names, keeps `typedef Real Stand_in;`, fixes the call sites (a signature change: cast the argument, it
   makes no code), then adds the lines by hand and lets `check_state --full` decide (accept_run.py docstring). Ask every agent to
   list its UNRESOLVED-AFTER-SWAP callers in the report.
1a. A `static inline` helper of ours in the function (C108): `python3 -I scripts/inline_helpers.py --file DRAFT --all`: a Tribes inline
   scoring 0.9 or more (TMat3F::set, Point3F::interpolate, m_distf) is called instead, then strict `try_func.py` (three
   simCameraWaypoint functions went to exact this way, one try each).
2. `funcdiff --slots` (frame layout, declared sizes, C28) and `-S` (100% = registers only: first C25, C137 and the signature, step 6; then record `functional`, stop).
3. `scripts/cpp_permuter.py` (no agent, compile time only; gate 4 of 4): condition shapes, branch order, chained assignments,
   declaration order, a named local against an inline expression. Results in `recon/notes/permuter/`; apply only sensible changes.
4. The sibling class's matched spelling (Herc::tick took Tank::tick's form; Tank::read took Herc::read's `switch`).
5. The second oracle (since 2026-11-22): `.venv/bin/python -I scripts/probes/source_check.py FILE` compiles the file with bcc32 5.3
   (C++Builder 3, `C:\CB3`) and looks for each stuck function in the five pre-releases that compiler made. Found there: the source
   is the developers', the difference is compiler state: record `functional`, stop. Missing while the file's baseline line is
   high: the source is not right yet, and every new spelling can be tested against both oracles. It does not compile files that
   instantiate `Persistent::TaggedClass<T>` yet.
6. Then the stop rule. Register-only cases: the old line here, "have not moved for any source form or flag" (2026-11-21), was WRONG and stayed until 2026-12-06 (`WORK_PACKAGES.md` S3 had the correction since 2026-12-04). They moved for the C25 spill model, C137 (change the blocks BEFORE the differing one), C19 (an own loop index) and C90 (both pointers cast from the parameter); and a register difference can be a wrong SIGNATURE, not compiler state (return type, parameter or callee width: C46, C50, C139). Those are tried inside the two rounds, before `functional`. Retail's compiler is the
   stock 5.02 we have; 5.0 and 5.01 are ruled out (`docs/TOOLCHAIN.md`), so no other compiler is waited for.

## Reporting
The headline counts only code inside swapped files. Function-exact code that is not integrated is the second tier
(`.venv/bin/python -I scripts/second_tier.py`, table `tables/second_tier.csv`, a line in the STATUS figures block). Report both,
never add them.
