# scripts/draft_classes.py repair (2026-12-06, 191st builder, one round)

Gate: `python3 -I scripts/probes/draft_classes_gate.py` (SS_WORK defaults to work/t191/draft_classes; cold cache ~20 min; `--no-full` reuses the last full run). Result: GATE PASSED, every check ok:
(a1) 66 functional rows naming register/slot/frame/-S: tool wrong 0; (a2) blockers 10 of 12 (misses 0x4f830c, 0x4bf000 as before); (b0) --functional --check on the 93 real rows: 3 failed, all explained;
(b) seeded copy (96 rows): the 3 seeds fail (0x5319b0 other function, 0x44bc58 missing file, 0x45cecc one statement removed), 0 real rows unexplained; (c) const seeds 3 of 3 const, control exact;
(d) 0x4f0a20 register/operand-order; (e) 7 hand rows ok; (f) full run 380 rows vs table 380: 4 changed, all with a cause.

## Per defect
1. Lost-draft check: `--functional --check [--list CSV]` (+ `--out`). check_row() (draft_classes.py), main(). Seeds all fail. Real failures (findings 1-2). Slot class is exempt from the size test (0x5a0f18 frame 0x104 vs 0xc widens displacements, +29 B, same 96 insns).
2. const: seeds in scratch copies of exact sendConnectInfo 0x45cecc (offset 0x17c->0x17d, pairs(5)->(7), 200->100): all const. The class works; "0 of 380" was a fact of the drafts (a number difference sits in a different row shape). Docstring says so. Note the old table had ONE const row (0x40682c, see finding 3).
3. operand-order: addr_order() + reg_map(): such rows leave the mapping and name their compiled offsets. 0x4f0a20 now register/operand-order ("1 rows: at +0x18"). Only that row changed class/sub because of it.
4. `first` for a compiled-only tail now reads "after 0x4427e8 | ..." (was -0x1); detail of 0x4f5584 / 0x4692b0: ONE test (a row contradicts the mapping built from the rows before it), prints the mapping so far or "identity" and the contradicting pairs with counts; 0x4692b0 = "2 rows contradict ... ecx>edx x2" (retail merges into edx).
5. Cache key = md5 of the source content (draft_classes.py get_obj). Headers are NOT in the key (the 0x40682c row of the table came from an object older than the source edit; see finding 3); not added, a header edit needs a new SS_WORK.
6. Seven hand rows in the gate (4 swap, 3 local). They found a real tool fault: reg_map skipped only the pushes at the very start, so a prologue `push ebp; mov ebp,esp; push esi; push edi`, an epilogue `mov esp,ebp`, and a `ret N` (funcdiff shows it as (bad) rows) made swaps read local. Fixed (whole prologue/epilogue skipped; (bad) db 0xc2 taken as ret). 0x4ef76c local -> swap; the 3 other swap rows unchanged.

## Left out (report only)
21 rows: 18 not-an-existing-cpp, 3 no-symbol. Of the 18: 12 are `.cpp` paths without the `recon/` prefix ("program/code/herc_p2.cpp": Turret x4, Herc x8; 10 resolve under recon/, 0x49bae0 and 0x4a33c0 are in the table already by another row): joining ROOT/recon in main() would reach 10 new rows. 5 are .txt drafts and 1 has an empty file column (0x487ac4): they need a wrapper .cpp. No-symbol: 0x438428 Flyer::onSimActionEvent (flyer_ub1.cpp), 0x44c5e4 Projectile::hitTarget (projectile_w1.cpp), 0x50e8ec collectIconsAll (simGuiHudBase_vc3.cpp): the name gives no symbol and no public lies within 40% of the size; a `symbol` column would reach them.
53 best-by-size candidates beyond the 6 nearest: trying all of them (scratch copy, `pool[:99]`, --no-compile) changed 1 of 46 best rows (0x515d70 structure d2 281 -> 259, still structure): not worth reaching.

## Findings
1. functional.csv 0x4214d8, 0x421608: their function is under `#if 0` in PlayerManager_p3.cpp (line 132): `--functional --check` fails them (no symbol of the size / class structure d2 82). Rows say "compiles exact".
2. functional.csv 0x419354: the compiled symbol is 121 B: 29 B (two stubs) follow its ret; the first 92 B are register-only by the row's reason; check fails (size +29). `python3 -I scripts/draft_classes.py --one recon/program/code/compType_p2.cpp '@componentTypeShortId$qqrpp8MountRef' 0x419354`.
3. tables/draft_classes.csv: 0x40682c is const (0x3db2b8c7|0x3db2b8c2) but the source was fixed in the same 190th commit; now register/local. 0x519350 exact in the table, structure now (simGuiHudShields.cpp lost 61 lines). The table needs a regeneration (lead).
4. functional.csv 0x44c720 now passes (restored as projectile_w2b.cpp by the 190th); the first report's finding 3 is closed.
5. 0x47e648 reads register/local from `cmp edx,edi` vs `cmp edi,edx` (operand order of a cmp, not an address): not a renaming either; left as is.

## Not done / still left out
No cache invalidation on header change. Structure with d2<=4 is accepted by --check only when the reason says so (no real row needed it). Size tolerance 10% is a choice.

## Friction
- pgrep -f on a script name also matches the waiting shell; a gate that prints at the end through a pipe shows nothing for 15 minutes (print flush would help).
- funcdiff still shows `ret N` as (bad) rows; draft_classes works around it in two places.
