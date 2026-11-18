---
name: backport
description: Back-port one Tribes source file to its 1999 Starsiege version until it byte-matches retail and swaps into the relink, or bring a batch of files into the relink. Use when the task is to port, match or swap in a TU (ts_material, ircClient, simTreeView, gwCanvas, simBase, ...), to finish or extend a batch of swaps, or to diagnose a failed check_state.
---

# Back-port a file to the 1999 version

All commands run from the project root. Long ones go to a log in `work/`, run in the background; show only the summary.
A file is done when it is in `tools/swaps.txt` and `tools/check_state --full` prints `ALL CHECKS PASSED`.

## Loop for one file NAME
1. `.venv/bin/python -I scripts/port_file.py NAME --init` copies `tribes/darkstar/<Lib>/code/NAME.cpp` to `recon/<lib>/code/`
   (first time only), builds it to `work/m4/NAME.obj`, prints the functions that are not EXACT/CALLS with their first difference,
   the find_whole line, and the `tools/swaps.txt` line to add once everything matches. Later runs: drop `--init`.
   `--all` lists every function; `--disp` / `--disp-all` add the member-offset table (compiled vs retail).
2. For one differing function: `.venv/bin/python -I scripts/funcdiff.py work/m4/NAME.obj SYMBOL-SUBSTRING [-C N]`
   (aligned compiled | retail disassembly, only the differing hunks). Retail behaviour beyond that:
   `python3 -I scripts/gfn.py data/ghidra_export_retail 0xADDR` (retail addresses; `data/ghidra_export` is the older 1.004 export).
   A 1999 debug build of the same engine file may be in the Dynamix tools (VT.EXE, mpMerger.exe; reference only):
   `.venv/bin/python -I scripts/tool_compare.py --compile SRC --out work/dbg`, then `scripts/tool_compare.py OBJ EXE...`
   (a function found there shows the 1999 statement order, asserts and member offsets; PROGRESS_LOG C1b).
3. Edit the recon file until the table is empty. Class layout changes go to `recon/include/` (searched before the Tribes headers);
   check sizes with `scripts/sizeof_probe.py HDR --members CLASS` against retail RTTI: `grep ',NAME,' tables/rtti_classes_retail.csv`
   (copy of `work/out1000/classes.csv`; `tables/rtti_classes.csv` is 1.004, reference only). When only the spelling is in question (which cast, temp or statement order reproduces a
   Borland pattern), put the candidates in a variants file and run
   `.venv/bin/python -I scripts/try_variants.py NAME FILE VARIANTS [--show REGEX] [--keep LABEL]`.
4. Add the printed line to `tools/swaps.txt`, then `tools/check_state --m4` (recon compile + one integration relink, about 2.5 min)
   while iterating and `tools/check_state --full` before committing. If it does not pass: `python3 -I scripts/relink_triage.py`
   (one report: compile and placement failures, verdict, first moved file, every step in the data shift, a suggested next command),
   then `traps.md` in this folder for the section the report points at.
   After a passing relink, `.venv/bin/python -I scripts/reloc_pages.py`: every page fully inside recon files must keep retail's `.reloc`
   order; one that differs means the file's fixup targets differ from the 1999 object even though its bytes match.
5. Record every 1999 difference (what retail shows, what you inferred, the address) in `docs/PROGRESS_LOG.md` and in a comment in
   the recon file; a new compiler pattern in `docs/BORLAND_QUIRKS.md`. Then the `handoff` skill's steps 2 and 6 (figures, commit both repos).

## A batch of files
1. Candidates: `.venv/bin/python -I scripts/compile_coverage.py --all` (which Tribes files compile; objects in `work/cov/all`),
   `.venv/bin/python -I scripts/tu_report.py work/cov/all > work/tuall.log` (both are regenerated: `work/` is not copied between machines), then `.venv/bin/python -I scripts/find_ready.py work/tuall.log [--apply]` (files whose every function is EXACT/CALLS and whose code and
   data occur whole; `--apply` appends their swaps lines).
   A file shown as `PART ... _DATA xN` with N in the thousands has a `_DATA` of zeros: give it a swaps line **without** a `_DATA`
   address and run `--prep-only`; the delinker prints `_DATA placed from its fixups at ...` (B1, 2026-11-18: 8 files). `_DATA x6`/`x8`
   or `NO` with a short `.sae`/`.dtb`/`.bay` string is the shared-string case: park it.
2. Keep the working list in `tools/swaps_batch_wip.txt`; `cp` it to `tools/swaps.txt` to test. **Never commit `tools/swaps.txt` unless
   `--full` passes with it**; otherwise `git checkout tools/swaps.txt` before committing.
3. `.venv/bin/python -I scripts/delink_retail.py --swaps work/m4/all.swaps --prep-only` (seconds) before a relink, `tools/check_state --m4`,
   then `relink_triage.py`. Each step in its section 4 is one cause; fix it or park the file it names:
   `# parked (REASON): <line>`. A parked line always states the reason. `scripts/batch_swap.py` automates parking for the simple
   cases but stops when a committed file grows.
4. When `--m4` passes: `--full`, `scripts/swap_coverage.py`, a PROGRESS_LOG entry, commit both repos.

## Rules
- Never call anything "recovered source"; `recon/` and `tribes/` are private; never run `work/bin/*.codeonly.exe`.
- Don't edit `recon/include/` or `scripts/delink_retail.py` while check_state runs (a hook blocks it).
- Communals (inline/template functions) are not in tu_report; the swap relink checks them.
