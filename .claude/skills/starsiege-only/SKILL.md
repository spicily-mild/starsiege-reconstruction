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
   plugins, classes the `.cs` scripts name: names and intent come almost free). Leave the giant switches
   (`ESBasePlugin::consoleCallback` 47 KB, `DatPlugin::consoleCallback` 32 KB) for the `functional` tier.
2. **Brief.** `.venv/bin/python -I scripts/make_brief.py CLASS` writes `work/briefs/<CLASS>.md` (RTTI, vtable, strings and callees
   per function, Tribes headers of the bases, Ghidra decompilation). Read it instead of the project.
   Its "Twin code" section (2026-11-20) lists functions of the range a twin job already wrote: the agent copies them (85 of
   the 119 twin runs lie inside queued classes). Its "Script evidence" section (since 2026-11-20) lists the console commands handled in the range (command id, case address,
   the exe's usage text with parameter names), script argument -> member offset rows and guessed names, from the scripting
   project's tables at retail addresses (`tables/*_retail.csv`, made by `scripts/retail_tables.py`). It names plugins and
   classes the RTTI does not.
3. **Decide the file's bounds before writing.** A class run is not the 1999 file. The brief's "File extent" section
   (`scripts/file_bounds.py`) gives the vtable users (a class's first constructor is usually the file start), a lower-bound
   range and how far the file may reach. It is a hint (measured: right or too narrow in 70% of 184 swapped files, too wide in
   25%): read the functions between the range and `may reach` (other classes of the same file, template functions, thunks) and
   the data from the first literal to the last vtable. Record the bounds and the evidence in the file's first comment.
4. **Layout from retail evidence** (`scripts/class_layout.py`, `class_vtable.py`, `xref.py --member`, the RTTI size), written in
   a private header `recon/include/<file>.h` that nothing else includes, with the evidence in a comment. A change to a shared
   header goes through the `headers` owner. No owner answer is needed for a layout or a guessed name.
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
   partial files `<file>_pN.cpp` at function starts (`docs/HARNESS.md`, section "Partial files": a part's literals must end on a
   dword in retail; the part with the key virtual emits the vtable). When no cut is possible (GuiFancyList: literals end
   mid-dword and the vtables follow all literals), park the line with its reason (`python3 -I scripts/swaps.py park NAME "why"`).
8. **Record** after each passing check: PROGRESS_LOG entry (what retail shows, what was inferred, the command that shows it),
   names in `tables/function_names_recon.csv`, a row in `tables/differences_1999.csv` per 1999 difference, new compiler
   behaviour in `docs/BORLAND_QUIRKS.md`, `python3 -I scripts/status_update.py`, commit both repos.

## Compiler forms that decided pilot functions (details: BORLAND_QUIRKS §1, C25-C27)
- The operand order of a relational compare is kept: `a > b ? ...` and `b < a ? ...` load in opposite order.
- `bool r = true; if (!f()) r = false;` gives `mov bl,1 / test / jne / xor ebx,ebx`; `bool r = f();` does not.
- `if (a >= b) return false; return true;` gives `jl / xor eax,eax / ret / mov al,1`; `return a < b;` gives `setl`.
- Nested `if`s and `&&` compile differently (C27); a named `Point2I` copy differs from a temporary.
- A frame larger than ours usually means inline accessors with by-value parameters or returns in the 1999 headers.
- A one-operand difference that is a member offset or an allocation size is a layout difference (C9), not code.

## Twins (functions with an already matched near-twin; cheap-model work, ONE agent at a time)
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
3. Lead accepts: `diff` of the agent's swaps copy against `tools/swaps.txt`; `python3 -I scripts/parallel_wrap.py` (rebuilds the
   new and changed recon files, prints exact/total and the candidate lines, re-checks `functional` claims with funcdiff -S);
   merge the lines; `tools/check_state --full`; on a failure `relink_triage.py`, then revert or park (never leave it failing).
   Then `.venv/bin/python -I scripts/names_from_recon.py <draft files>` (names table), `second_tier.py`, the function starts
   (`missing_starts.py --csv work/ms.csv`, `function_starts.py work/ms.csv`: starts of swapped objects and of exact functions in
   unswapped drafts go to `tables/function_starts_extra.csv`; a start an agent only reports is added by hand as `recon_reported`
   after `retdis.py` shows it; the next `check_state --full` splits the status rows), `status_update.py`,
   log entry, a row in `tables/blockers.csv` for the largest exact run that could not go in, commit both repos.
4. **No second pass by the agent on functions at the stop rule** (Weapon: +644 B for a whole pass). The lead takes ONE look at
   the function that blocks the most exact bytes (`tables/blockers.csv`), `funcdiff -s` then `--slots` first: compactSlots fell to
   the frame layout in three variant runs.
File-end markers seen (use them for bounds): a GUI class ends with nine 8-byte Responder thunks and a 252-byte block; a file's
template instances (Vector<T> dtor/ctor/resize triples of 48/28/152 B), its static constructor/destructor pair and its type
descriptors come last; a plugin's commands (`Script evidence`) mark its file; a function called from only one place outside the
range belongs to the caller's file. Yields that day (bytes into the relink per agent run): SaveGame 7.7 KB, Weapon 3.2 KB in two
runs, HUD 2.8 + 0.5 + 4.1 KB, Vehicle orders 2.5 KB, InputConfig 3.2 KB (after a delinker rule); about a third of the bytes
written went in on the first pass, the rest waits in `tables/blockers.csv` and the second tier.

## Reporting
The headline counts only code inside swapped files. Function-exact code that is not integrated is the second tier
(`.venv/bin/python -I scripts/second_tier.py`, table `tables/second_tier.csv`, a line in the STATUS figures block). Report both,
never add them.
