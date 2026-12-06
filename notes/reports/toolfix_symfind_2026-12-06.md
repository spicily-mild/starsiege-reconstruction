# scripts/symfind.py (2026-12-06, builder report)

Tool: `find(obj, addr, name=None, size=None, src=None, text=None, placement=True) -> (symbol or None, how, candidates)`; CLI
`python3 -I scripts/symfind.py OBJ 0xADDR [NAME] [--size N] [--src F] [--text 0xA] [--no-placement]`. Ways 1 placement, 2 src-comment,
3 name (name / name-noargs / name-last), 4 bytes, 5 guess; first that leaves ONE symbol wins; a tie never returns a symbol.

## Gate (round 1 + one fix round; both used)
`SS_WORK=work/t191/symfind python3 -I scripts/probes/symfind_gate.py [EVERY=20]` -> GATE PASSED at 20 and at 3.
- every 20th line: 408 publics of 68 files: right 383, wrong 0, none 25 (6.1%). Ways: src-comment 52, name-noargs 241, name-last 16, bytes 73, guess 1.
- every 3rd line (stronger): 3425 publics of 448 files: right 3228, wrong 0, none 197 (5.8%); ways: src-comment 336, name 5, name-noargs 2280, name-last 166, bytes 440, guess 1.
- none = 100 percent "tie (bytes)": identical-bytes functions (stubs, thin forwarders) that no way can tell apart; correct to refuse.
Fix round (found by measurement, one change each):
1. every-3rd run first showed WRONG 1: name-last on netCSDelegate_p1 0x66c13c (table names the destructor's address "CSDelegate::CSDelegate",
   the constructor matched). Now name-last also needs the public's size within 10% of the table/retail size.
2. rows run (below): stale notes "// 0x43080c loadSoundAnimEvents: exact since ..." above another function made src-comment answer with
   that function (tank_p1.cpp, staticShape_p1.cpp). Now a src-comment answer is refused when the tables name the address and no name ends
   like the symbol (sub_ADDR placeholders ignored).
3. guess: positional compare.compare replaced by difflib ratio on the bytes. DID NOT reach draft_classes' choice (see below): kept, measured.

## Rows the other tools skipped (`--rows`, informational; 306 rows, 124 sources compiled in the scratch folder, 29 rows have no source/compile)
| set | resolved ways 1-4 | guess | none |
|---|---|---|---|
| twin rows of second_tier (target_sweep lost 2) | 13 of 13 (src-comment 2, name 9, bytes 2) | 0 | 0 |
| draft_same_shape (funcdiff gate set b) | 134 of 136 (placement 6, src-comment 30, name 94, bytes 4) | 0 | 2 (object without _TEXT publics) |
| functional (set c) | 78 of 91 (src-comment 15, name 59, bytes 4) | 12 | 1 |
| draft_classes sym_by=best | 26 of 37 (src-comment 13, name 13) | 7 | 4 (3 nothing matched, 1 tie) |
Draft best rows: all 26 resolved by ways 1-3 agree with draft_classes' symbol. The 9 disagreements are all rows whose function is NOT in the
object any more (moved to another part file, or the table name is a placeholder): 4 none, 5 guess. By hand (funcdiff similarity draft vs
symfind): 0x45ff3c 29.3 vs 26.9, 0x451100 28.9 vs 15.5, 0x515d70 15.9 vs 6.0, 0x43080c 26.9 vs 15.9, 0x46492c 22.2 vs 19.4, 0x550f8c 81.3 vs
(guess was setDataField 14.9, after the difflib change writeObject): draft_classes' choice is better in all 6, and the draft's pick is itself
meaningless where the function is not in the file. So way 5 misses its own bar: do not take symfind's guess; draft_classes keeps its funcdiff
best-of-six for a row symfind returns "guess"/"none" on. 0x42f884 is a tie in symfind (draft and symfind pick the same symbol, 12.0).

## Call sites that would change (the lead wires it in; no tool edited)
- scripts/probes/funcdiff_reloc_gate.py:46-62 (mangled(), cand = prefix match, "no symbol" skip) -> find(obj, addr, nm, size, src).
- scripts/draft_classes.py:179-206 (name_candidates + the size-pool "best" in do_row) -> find(...); on how == "guess"/None keep the pool code.
- scripts/target_sweep.py:282-287 (twin_tasks: base-name compare, "twin symbol not found") -> find(obj, addr, sym, size); :194 (symbol not found) stays.
- scripts/quirk_triggers.py:260 (_sym: the @Class@$bctr form) and :274 (diff_rows(.., _sym(r['name']), ..), "no symbol/rows") -> find(obj, a, r['name'], sizes.get(a), src).
Not measured: quirk_triggers' 3 skipped rows (its draft_diff row set is not on disk here).

## Left out (counts)
no _TEXT publics: 2 draft rows; 29 rows with no source or no compile; 0 gate rows dropped. Functions that are not _TEXT publics (communals, inline) cannot be found.
Way 2 reads only names in a signature within 6 lines under a column-free "// 0xADDR" comment.

## Findings (about our records)
1. tables/function_names_recon.csv (or retail) names 0x66c13c "CSDelegate::CSDelegate" but the swapped netCSDelegate_p1 has the destructor there (`python3 -I scripts/symfind.py work/m4/netCSDelegate_p1.obj 0x66c13c` -> name-last returned the constructor before fix 1; `funcdiff.py work/m4/netCSDelegate_p1.obj bdtr 0x66c13c` identical).
2. tables/draft_classes.csv sym_by=best rows for 0x43080c, 0x451100, 0x42f884, 0x46492c, 0x45ff3c, 0x515d70, 0x550f8c hold a symbol of a function that is not the row's (moved out of the file): `python3 -I scripts/probes/symfind_gate.py --rows | grep DISAGREE`.

## Friction
- calibrate.parse_omf keys publics by name only and gives no extents; symfind recomputes them (a shared helper would help).
- scripts/ holds other builders' _next files; nothing of mine collided.
