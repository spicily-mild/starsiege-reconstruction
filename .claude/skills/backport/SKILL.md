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
   check sizes with `scripts/sizeof_probe.py HDR --members CLASS` against retail RTTI. Retail 1.000 RTTI sizes, bases and
   vtable addresses: `grep 'NAME,' work/out1000/classes.csv` (`tables/rtti_classes.csv` is **1.004**: its vtables are not retail).
   When only the spelling is in question (which cast, temp or statement order reproduces a Borland pattern), put the candidates
   in a variants file and run `.venv/bin/python scripts/try_variants.py NAME FILE VARIANTS [--show REGEX] [--keep LABEL]`
   (one line per variant; FILE is restored afterwards).
4. When port_file prints `add to tools/swaps.txt: ...`, add that line, then `tools/check_state --m4` (recon compile + one
   integration relink) while iterating and `tools/check_state --full` (about 4 min) before committing. Both must end with
   `ALL CHECKS PASSED`; the integration line must contain `, 0 of them outside .reloc` (with the comma).
   After the relink, `.venv/bin/python scripts/reloc_pages.py`: every page fully inside recon files must keep retail's `.reloc`
   order; one that differs means the file's fixup targets differ from the 1999 object even though its bytes match.
5. If a relink fails: `python3 -I scripts/anchor_shift.py` shows the first shifted anchor; that points at the culprit.
6. Record every 1999 difference (what retail shows, what you inferred, the address) in `docs/PROGRESS_LOG.md` and in a comment in
   the recon file. Then `scripts/swap_coverage.py` for the new figure, commit both repos (top level and `recon/`), never push.

## Traps (HANDOFF_MATCHING.md §8 has the full list)
- Before any relink of a new batch: `.venv/bin/python scripts/delink_retail.py --swaps work/m4/all.swaps --prep-only` lists every placement
  failure, data overlap and communal-ownership conflict (trap 18) in seconds. After a failed relink: `python3 -I scripts/swap_shift.py`.
- `VERDICT: ILINK32 DROPPED gNN.obj`: the swap isolated a delinked block that nothing references (dead code), and ILINK32 leaves
  such objects out silently. Park that swap (comment it in swaps.txt with the reason); trap 17.
- A relink that fails with a large constant shift: bisect by commenting single new swaps lines; `python3 -I scripts/anchor_shift.py`
  gives the first moved address, `grep 'gNN.obj: text' work/m4/all.log` maps it to the delinked block.
- UNPLACED is not "absent from retail". `work/out1000/functions.csv` merges short functions into a neighbour or its constant
  pool (a 1-byte empty function, a 7-byte one after a float constant). Before deleting a function, read tu_report's `hint:`
  lines (retail extent longer than compiled, next functions UNPLACED) and the trailing bytes in `funcdiff` (code after the
  constants). ts_camera: all 6 "missing" functions were there; ts_CelAnimMesh's empty `validateFace` (8 B before `render`)
  too. A relink that shifts by a few bytes right at the file's start or end usually means such a function was cut off.
- `_DATA xN` (pattern occurs N times, e.g. a header string every file has): port_file places it itself when one hit lies between
  the neighbouring swapped files' data and has pointers the file's own code uses; otherwise it lists the candidates.
- Borland reloads a reference/pointer local before every use. A temp that is stored but whose target is then written
  directly through `this` matched as `T &r = (T &)member; (T &)member = v;` (ts_camera getTOS); try_variants finds such forms.
- Borland compiles code after a `return` (no dead-code removal): Tribes code made unreachable later still shows up as extra bytes.
- Don't edit `recon/include/` or `scripts/delink_retail.py` while check_state runs (a hook blocks it; lock `work/.check_state.lock`).
- `_DATA` must also occur whole: differences there are usually `__FILE__` (compile from the library folder; recon_build does),
  unused globals, or strings.
- Communals (inline/template functions) are not in tu_report; the swap relink checks them. Identical communals can be swapped by
  the byte fill (trap 13).
- A Tribes original that needs a 1999 header change stops compiling against `recon/include`; the recon copy is what builds.
- Regex searches over bytes: use a lookahead `(?=...)`; capstone stops at an undecodable byte (skip one and continue).
- Never call anything "recovered source"; recon/ and tribes/ are private; never run `work/bin/*.codeonly.exe`.
