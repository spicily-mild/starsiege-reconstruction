---
name: backport
description: Back-port one Tribes source file to its 1999 Starsiege version until it byte-matches retail and swaps into the relink. Use when the task is to port, match or swap in a TU (ts_material, ircClient, simTreeView, gwCanvas, simBase, ...), or to diagnose a failed check_state.
---

# Back-port a file to the 1999 version (HANDOFF_MATCHING.md §6, condensed)

All commands run from the project root. Long ones go to a log in `work/`, run in the background; show only the summary.

## Loop for one file NAME
1. `.venv/bin/python scripts/port_file.py NAME --init` copies `tribes/darkstar/<Lib>/code/NAME.cpp` to `recon/<lib>/code/`
   (first time only), builds it to `work/m4/NAME.obj`, prints the functions that are not EXACT/CALLS with their first difference,
   the find_whole line, and the `tools/swaps.txt` line to add once everything matches. Later runs: drop `--init`.
   `--all` lists every function; `--disp` / `--disp-all` add the member-offset table (compiled vs retail).
2. For one differing function: `.venv/bin/python scripts/funcdiff.py work/m4/NAME.obj SYMBOL-SUBSTRING [-C N]`
   (aligned compiled | retail disassembly, only the differing hunks; it places the function the way tu_report does).
   Retail behaviour beyond that: `scripts/gfn.py data/ghidra_export 0xADDR` (careful: Ghidra export uses **1.004** addresses).
3. Edit the recon file until the table is empty. Class layout changes go to `recon/include/` (searched before Tribes headers);
   check sizes with `scripts/sizeof_probe.py HDR --members CLASS` against retail RTTI.
4. When port_file prints `add to tools/swaps.txt: ...`, add that line, then `tools/check_state --m4` (recon compile + one
   integration relink) while iterating and `tools/check_state --full` (about 4 min) before committing. Both must end with
   `ALL CHECKS PASSED`; the integration line must contain `, 0 of them outside .reloc` (with the comma).
   After the relink, `.venv/bin/python scripts/reloc_pages.py`: every page fully inside recon files must keep retail's `.reloc`
   order; one that differs means the file's fixup targets differ from the 1999 object even though its bytes match.
5. If a relink fails: `python3 -I scripts/anchor_shift.py` shows the first shifted anchor; that points at the culprit.
6. Record every 1999 difference (what retail shows, what you inferred, the address) in `docs/PROGRESS_LOG.md` and in a comment in
   the recon file. Then `scripts/swap_coverage.py` for the new figure, commit both repos (top level and `recon/`), never push.

## Traps (HANDOFF_MATCHING.md §8 has the full list)
- Don't edit `recon/include/` or `scripts/delink_retail.py` while check_state runs (a hook blocks it; lock `work/.check_state.lock`).
- `_DATA` must also occur whole: differences there are usually `__FILE__` (compile from the library folder; recon_build does),
  unused globals, or strings.
- Communals (inline/template functions) are not in tu_report; the swap relink checks them. Identical communals can be swapped by
  the byte fill (trap 13).
- A Tribes original that needs a 1999 header change stops compiling against `recon/include`; the recon copy is what builds.
- Regex searches over bytes: use a lookahead `(?=...)`; capstone stops at an undecodable byte (skip one and continue).
- Never call anything "recovered source"; recon/ and tribes/ are private; never run `work/bin/*.codeonly.exe`.
