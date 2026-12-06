# part_move.py repairs, 2026-12-06 (scripts/part_move_next.py)

Gate: `python3 -I scripts/probes/part_move_next_gate.py` (about 2 min): GATE PASSED, 25 checks, all on scratch mirrors (work/t191/part_move/gate).
Original scripts/part_move.py is byte-identical (git diff empty). One round only.

## Per defect
1. Block without `// 0xADDR` line: `--sig TEXT` (sig_block). Unique column-0 line with TEXT followed by a body; the tool writes `// 0xADDR Qualified::name`. Case snowfall.cpp 0x54b7c8: old REFUSED "0 function blocks"; new finds the block, writes the line, preflight FAIL (1 of 40 B of _DATA differs at 0x6e7003, the known data problem). Nothing written on FAIL.
2. Missing declarations: on a compile error the tool prints the identifiers the compiler names (Undefined symbol, not a member, Type name expected) plus names on the error lines that the draft declares; `--carry NAME` (find_decl) copies struct/class/union/enum/typedef/extern/static-inline function with its comment lines, once. A block inside a draft `namespace X {` gets the namespace around it in a NEW part. Case hostDelegate of recon 1aa5360 -> new part: without --carry it names ActiveArrayAcc_hd, entries, NamedEntry; with `--carry NamedEntry --carry ActiveArrayAcc_hd` the _TEXT is 561 B, identical (fixups masked) to the compile of committed hostDelegate_x1f.cpp. Its preflight still FAILS (unresolved external setMode: the draft body, which the hand move edited to setNumCols; not the tool).
3. Trailing `//` comment: block_end tested `endswith(';')`/`!= '{'`/`!= '}'` on the raw line; now through nc() (comment stripped, string-aware). Seeded on a draft (4 variants): old refused 3 of 4, new PASS 4 of 4 with the same part text.
4. Head list: LIST_RE accepts `: a, b)` and ` (a, b)`; the name goes in at its address among listed names that are blocks of the part (else last). Tested: both forms, a name before a listed one, unrecognised head keeps the printed line.

## Regression
(a) old gate four cases with the new tool: block/draft/swaps 4 of 4, whole part 2 of 4 (as before). (c) five historical moves rebuilt from git (vehicle_m3a, fearGuiTextFormat_p2, herc_p1e, tank_p1e, hercf_w10_p4): old and new identical in part, draft, swaps, first line, status, 5 of 5, all PASS. (d) real recon/ and tools/swaps.txt unchanged.

## Also added
`SS_PM_TEST` (default work/part_move): the test copy's folder. Draft, part and swaps list were already freely placeable, so no SS_ROOT was needed.

## Left out
--carry of class members, macros, static data; a carried declaration's own dependencies (the report names them, call again); namespace wrap for existing parts; head lists with free text. The old tool inside the gate (regression c) still writes its test copies into work/part_move (git-ignored).

## Findings
- The 190th hand move of hostDelegate_x1f also invented a stand-in name compareNames_530f68 and rewrote the body (setMode -> setNumCols): the tool cannot produce those; they stay --include / body edits. Command: `python3 -I scripts/probes/part_move_next_gate.py b2`.
- The `--carry` hits on a compile error can include locals (`entries`): the compiler names them; harmless noise.

## Friction
- swap_preflight writes work/preflight/<stem>, shared by all builders; same stems would collide.
- Main-repo commit hashes and recon hashes share prefixes in `git log --all`; mapping a recon commit to its main commit needed the swaps history.
