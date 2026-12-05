# Survey hudb, HUD base group 0x50c378-0x513e70, 2026-12-05 (174th session)

Measured now with try_func.py (strict, then -S) unless the note says otherwise. No retail bytes here.

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x50c378 | 268 | HudBaseCtrl::onAdd | draft_diff | 92.2 | 97.8 | simGuiHudBase.cpp | exact twin of the group otherwise; reload of [ebx+0x1e4] after the stack adjust in the second hudSlot63 call; permuter run once, no change (head comment) |
| 0x50c920 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c928 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c930 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c938 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c940 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c948 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c950 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c958 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c960 | 8 | HudBaseCtrl Responder thunk | unwritten |  |  |  | thunk of the HudBaseCtrl ctor block 0x50c118; C30: ctor/thunks only with the whole class; fresh with the ctor |
| 0x50c968 | 144 | HudSimpleText::HudSimpleText | unwritten |  |  |  | ctor, C30 (bcc emits vtable and thunks with it); not written in any file |
| 0x50d160 | 20 | inline copy block (Timer/float getter) | unwritten |  |  |  | end-block small inline copies; head comment of simGuiHudBase.cpp says not written |
| 0x50d174 | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d17c | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d184 | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d18c | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d194 | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d19c | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d1a4 | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d1ac | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d1b4 | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d1bc | 8 | HudSimpleText Responder thunk | unwritten |  |  |  | thunk block of the class (0x50d1bc goes to HudBaseCtrl::onMouseDown); C30 |
| 0x50d31c | 284 | HudMapView::HudMapView | unwritten |  |  |  | ctor, C30; wb_hudbase report: ctor and large bodies not worked |
| 0x50d438 | 620 | iconFill (GUESS 0.2) | unwritten |  |  |  | only declared in vc2/vc3 as a stand-in; needed by nearestEnemy/collectIconsAll; fresh |
| 0x50d6b8 | 768 | drawIconPlain (GUESS 0.1) | unwritten |  |  |  | only declared in z2.cpp; fresh |
| 0x50d9b8 | 660 | drawIconBitmap (GUESS 0.1) | unwritten |  |  |  | only declared in z2.cpp; fresh |
| 0x50dce8 | 992 | HudMapView::updateHover | draft_diff | 75.5 | 91.7 | simGuiHudBase_uh1.cpp | 160th run wg_hudbase_a; header hudHover_p.h |
| 0x50e0c8 | 140 | HudMapView::maskAt | draft_diff | 96.8 | 96.8 | simGuiHudBase_x4.cpp | retail compares y from memory and loads x once; ours loads y to eax (C79 tricks tried); the copy in simGuiHudBase.cpp is 41.0% |
| 0x50e154 | 328 | HudMapView::zoomStep | draft_diff | 53.6 | 79.3 | simGuiHudBase_x3.cpp | private header hudMapZoom_p.h; one round (wb_hudbase) |
| 0x50e2a4 | 184 | HudMapView::centerMap | draft_diff | 32.0 | 51.2 | simGuiHudBase_x2.cpp | draft far off; simGuiHudBase.cpp copy 28.1% |
| 0x50e35c | 180 | HudMapView::centerInParent | unwritten |  |  |  | x3 head names it but defines only zoomStep; wb_hudbase: NOT WRITTEN (virtual slot 0x80, centre each axis, globalToLocalCoord); fresh |
| 0x50e41c | 228 | projectAndPlace (GUESS 0.2) | draft_diff | 38.3 | 83.7 | simGuiHudBase_uh2.cpp | free function with the control first; header lacks the member (REQUEST) |
| 0x50e500 | 328 | iconRange (GUESS 0.2) | draft_same_shape | 100 |  | simGuiHudBase_vc1.cpp | parked line in swaps.txt (161st: static bool mapCheat placed as BSS 0x6dd775 overlapping guiActionList_p1); swap_preflight now prints PASS here without a prep.log (bss 0x6dd775 free) so the reason may be stale: recheck with a real prep.log; the global belongs to the file data owner |
| 0x50e648 | 676 | nearestEnemy (GUESS 0.2) | draft_diff | 97.4 | 97.4 | simGuiHudBase_vc2.cpp | 161st run bf_hudbase_a; first difference not a register one; needs iconFill 0x50d438 as real function for the final link |
| 0x50e8ec | 3864 | collectIconsAll (GUESS 0.2) | draft_diff | 12.0 | 32.9 | simGuiHudBase_vc3.cpp | rough draft with free stand-in helpers; whole-giant-function; rewrite after iconFill and helpers exist |
| 0x50f894 | 448 | labelOverlapOf (GUESS 0.2) | draft_diff | 93.2 | 98.9 | simGuiHudBase_w3.cpp | free function, header member missing (REQUEST) |
| 0x50fc7c | 96 | placeAllLabels (GUESS 0.2) | draft_diff | 58.0 | 89.9 | simGuiHudBase_ui1.cpp | retail evaluates the iconPtrs data twice, extra edi; permuter 3 rounds no hit (file head) |
| 0x50fcdc | 400 | labelPlace (GUESS 0.2) | draft_diff | 13.7 | 93.1 | simGuiHudBase_ui1.cpp | jump table order matched; retail has no spill of the unused first argument, frame 0x50 vs ours; the w4 copy is 13.0% |
| 0x50fe6c | 84 | measureLabel (GUESS 0.2) | draft_diff | 74.6 | 98.5 | simGuiHudBase_ui1.cpp | retail keeps the Resource pointer in esi, one extra mov |
| 0x50ff94 | 552 | HudMapView::onPreRender | unwritten |  |  |  | named in hudBase_p.h (slot 43) only; not worked (bf_hudbase_b); fresh, map maths with unknown fields |
| 0x5101bc | 320 | HudMapView::onRender | unwritten |  |  |  | named in hudBase_p.h (slot 30) only; not worked; fresh |
| 0x5102fc | 1348 | unnamed HudMapView body | unwritten |  |  |  | not worked in any run; fresh |
| 0x510840 | 1460 | unnamed HudMapView body | unwritten |  |  |  | not worked in any run; fresh |
| 0x510df4 | 452 | unnamed HudMapView body | unwritten |  |  |  | not worked in any run; fresh |
| 0x510fb8 | 764 | unnamed HudMapView body | unwritten |  |  |  | not worked in any run; fresh |
| 0x5112b4 | 200 | drawAllIcons (GUESS 0.2) | draft_diff | 89.2 |  | simGuiHudBase_w2q_drawall.cpp | -S: REGISTERS-ONLY; the head says functional but there is no row in tables/functional.csv; drawIconLabel is a stand-in for 0x51137c |
| 0x51137c | 512 | drawIcon (GUESS 0.2) | draft_diff | 43.8 | 57.9 | simGuiHudBase_vd3.cpp | retail copies icon->screen to a Point2I local first, frame 0x54 vs 0x44; one round only (bf_hudbase_b), not at the stop rule |
| 0x511f34 | 232 | HudMapView::onWake | draft_same_shape | 100 |  | simGuiHudBase_vd2.cpp | swap_preflight FAIL: its data [0x6dd98c,0x6dda28) overlaps the widened data of swapped vd1 (0x6dd894-0x6dd994) and ri3 (0x6dda24-0x6ddb24); 4 data bytes differ at 0x6dd98d. Needs the data re-placed by the lead (as in bf_hudbase_b); vd2 includes console.h (communals to pin) |
| 0x51201c | 92 | HudMapView::onRemove | draft_same_shape | 100 |  | simGuiHudBase_vd2.cpp | same blocker as onWake (also in simGuiHudBase_m8.cpp, same-shape) |
| 0x512078 | 104 | HudMapView::resetView | draft_same_shape | 100 |  | simGuiHudBase_vd2.cpp | same blocker; the simGuiHudBase.cpp copy is 63.3% |
| 0x5120e0 | 176 | HudMapView::getMouseCursorTag | draft_same_shape | 100 |  | simGuiHudBase_vd2.cpp | same blocker; the simGuiHudBase.cpp copy is 52.6% |
| 0x5121bc | 396 | HudMapView::onMouseDown | unwritten |  |  |  | named in hudBase_p.h (slot 51) only; not worked; calls maskAt; fresh |
| 0x512348 | 72 | HudMapView::selectById | draft_diff | 73.7 | 87.7 | simGuiHudBase.cpp | retail keeps the stack argument in memory (head comment); first-run draft |
| 0x512390 | 208 | HudMapView::hitKind | draft_diff | 57.8 | 84.4 | simGuiHudBase.cpp | first-run draft, not revisited |
| 0x5125d8 | 316 | HudMapView::getHelpTag | draft_diff | 94.9 |  | simGuiHudBase_m8q_helptag.cpp | -S: REGISTERS-ONLY (retail keeps the random value in ecx, divides by ebx); head says functional, no row in functional.csv |
| 0x512a88 | 220 | shutdown helper (named in esMain comments) | unwritten |  |  |  | esMain comments only name it as a shutdown helper; fresh |
| 0x512b94 | 1848 | flushMapView (GUESS 0.2) | unwritten |  |  |  | only extern-declared by PlayerManager/playDelegate files; strings Building map / $Gui::RebuildMap; fresh |
| 0x5132cc | 48 | Vector<Icon> instance piece | unwritten |  |  |  | template instance triple at the file end (head comment); emitted by the compiler when the class uses Vector, not separately written |
| 0x5132fc | 28 | Vector<Icon> ctor | unwritten |  |  |  | template instance triple at the file end (head comment); emitted by the compiler when the class uses Vector, not separately written |
| 0x513318 | 156 | Vector<Icon> instance piece | unwritten |  |  |  | template instance triple at the file end (head comment); emitted by the compiler when the class uses Vector, not separately written |
| 0x5133b4 | 48 | Vector<Icon*> instance piece | unwritten |  |  |  | template instance triple at the file end (head comment); emitted by the compiler when the class uses Vector, not separately written |
| 0x5133e4 | 28 | Vector<Icon*> ctor | unwritten |  |  |  | template instance triple at the file end (head comment); emitted by the compiler when the class uses Vector, not separately written |
| 0x513400 | 152 | Vector<Icon*> instance piece | unwritten |  |  |  | template instance triple at the file end (head comment); emitted by the compiler when the class uses Vector, not separately written |
| 0x513498 | 8 | HudMapView Responder thunk | unwritten |  |  |  | thunk block at the file end; C30 |
| 0x5134a0 | 8 | HudMapView Responder thunk | unwritten |  |  |  | thunk block at the file end; C30 |
| 0x5134a8 | 8 | HudMapView Responder thunk | unwritten |  |  |  | thunk block at the file end; C30 |
| 0x5134b0 | 8 | HudMapView Responder thunk | unwritten |  |  |  | thunk block at the file end; C30 |
| 0x5134b8 | 8 | HudMapView Responder thunk | unwritten |  |  |  | thunk block at the file end; C30 |
| 0x5137a4 | 508 | HudMtrCtrl::HudMtrCtrl | draft_same_shape | 100 |  | simGuiHudMtrCtrl.cpp | status table class label HudComboBox is wrong, it is the HudMtrCtrl ctor; C30: a ctor in a partial file drags vtable and thunks, so only with the whole class (blockers.csv row for simGuiHudMtrCtrl.cpp); .new.cpp copy also same-shape |
## Totals (69 functions, 21,144 B the status table calls unstarted)
- never written: 46 functions, 10,688 B. Of these 3,372 B are ctors, Responder thunks and Vector instance pieces (C30 / compiler-emitted), the rest 7,316 B ordinary fresh work.
- draft, stuck: 17 functions, 9,016 B (all strict DIFF; 3 are REGISTERS-ONLY or near it). Biggest: collectIconsAll 3,864 B at 12.0%.
- exact (SAME-SHAPE) but not in the relink: 6 functions, 1,440 B: 4 in vd2 (604 B, data overlap), iconRange (328 B, parked), HudMtrCtrl ctor (508 B, C30).

## Next units
1. fresh_write, 4,896 B: the render group 0x50ff94, 0x5101bc, 0x5102fc, 0x510840, 0x510df4, 0x510fb8. No draft anywhere. Needs the HudMapView member declarations in hudBase_p.h (drafts use free functions with the map first; REQUEST open since 152nd).
2. model_first, 4,484 B: iconFill 0x50d438 (620) then collectIconsAll 0x50e8ec (3,864, 12.0%). The draft uses free stand-ins for helpers; write iconFill first, then rebuild the big body from the decompile.
3. fresh_write, 4,072 B: flushMapView 0x512b94, onMouseDown 0x5121bc, 0x512a88, centerInParent 0x50e35c, drawIconPlain 0x50d6b8, drawIconBitmap 0x50d9b8. Never written.
4. header_first, 1,968 B: declare the label/icon free functions as HudMapView members (labelOverlapOf, placeAllLabels, labelPlace, measureLabel, projectAndPlace, drawIcon, drawAllIcons); then spelling rounds on the ones within 89-99% under -S.
5. swap_ready, 932 B: vd2 (onWake, onRemove, resetView, getMouseCursorTag, 604 B, exact, data overlap with swapped vd1/ri3 widening: re-place the data) and iconRange 0x50e500 (328 B, preflight PASS here, recheck the parked reason with a real prep.log).
Left parked: ctors/thunks/Vector pieces (3,372 B + HudMtrCtrl ctor 508 B) wait for whole-class files (C30); maskAt 140 B, getHelpTag 316 B, drawAllIcons 200 B are at a stop rule or near it.

## Stale records
- tables/class_runs.csv and the status table class label put 0x5137a4 (508 B) under HudComboBox; it is the HudMtrCtrl ctor, same-shape 100% (strict and -S) in simGuiHudMtrCtrl.cpp and .new.cpp.
- tools/swaps.txt line 1327: parked reason for vc1 (bss overlaps guiActionList_p1): swap_preflight today prints PREFLIGHT PASS (without prep.log).
- Heads of w2q_drawall.cpp and m8q_helptag.cpp say "functional": no row in tables/functional.csv for 0x5112b4 or 0x5125d8.
- Heads of simGuiHudBase_x3.cpp name centerInParent 0x50e35c as written; it is not (only zoomStep exists).
- open_functions.py marks many rows "draft" because a file mentions the address in a comment (0x50c920 thunks, 0x512a88 esMain, 0x5132cc); they are unwritten.
- simGuiHudBase.cpp copies of maskAt, centerMap, resetView, getMouseCursorTag are older and worse (41.0 / 28.1 / 63.3 / 52.6 %) than the part files.

## Not covered
- 0x50fbbc (z1) and other already-matched neighbours are outside the 69 rows. No -S rerun for functions that print NO-SYMBOL. Rows with measured=false are unwritten (nothing to measure). Differences were not analysed beyond the head comments.
