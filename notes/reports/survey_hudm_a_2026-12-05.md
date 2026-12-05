# Survey hudm_a: HUD meter group, first half, retail 1.000 0x513e70-0x51c474 (2026-12-05, 174th session)

Window: 34308 B, 136 functions in the status table; 58 unstarted (20964 B). Names are guesses (0.2-0.3) from the class-run drafts.
Measured now with try_func (strict, then -S) on the drafts simGuiHudMtrCtrl.cpp, simGuiHudRadar.cpp, simGuiHudShields.cpp, simGuiHudAimRet.cpp.
Logs: work/sv_hudm_a/measure*.log (not backed up; the figures are all here).

## Functions (addr | size | name | state | strict | -S | file | note)
| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x513e70 | 192 | HudMtrCtrl::hudSlot78 | draft_diff | 81.3 | 100.0 REGISTERS-ONLY | simGuiHudMtrCtrl.cpp | report says functional (esi/edi); NOT a row of functional.csv |
| 0x514680 | 36 | (after Ctrl::read; template/helper) | unwritten | | | | no body in any draft |
| 0x5146a4 / 0x5146d4 / 0x5146f0 | 48 / 28 / 152 | Vector<int> dtor / ctor / resize | unwritten | | | | hudmtr_2026-11-25.md: not written (template instances) |
| 0x514788 | 8 | Ctrl slot 68 (inline flag getter) | unwritten | | | | not written |
| 0x514790-0x5147d0 | 9 x 8 | Responder thunks | unwritten | | | | nine 8 B thunks, compiler output, same in 3 files |
| 0x5148cc | 1188 | HudMtrRadar ctor | draft_diff | 78.0 | 90.7 | simGuiHudRadar.cpp | blockers.csv row: sqrt operands, vtable and file-end block need the whole file |
| 0x515694 | 280 | makeRing | draft_diff | 69.6 | 96.7 | simGuiHudRadar.cpp | unknown class |
| 0x515a6c | 280 | makeArc | draft_diff | 69.6 | 96.7 | simGuiHudRadar.cpp | twin of makeRing |
| 0x515b84 | 252 | makeBars | draft_diff | 97.6 | 97.6 | simGuiHudRadar.cpp | shape |
| 0x515c80 | 240 | makeGauge | draft_diff | 97.5 | 97.5 | simGuiHudRadar.cpp | shape |
| 0x515d70 | 636 | makeWedge | draft_diff | 99.5 | 99.5 | simGuiHudRadar.cpp | closest |
| 0x5162ac | 1028 | drawSweep | draft_diff | 79.3 | 86.6 | simGuiHudRadar.cpp | |
| 0x5166b0 | 760 | drawRing | draft_diff | 69.9 | 89.5 | simGuiHudRadar.cpp | |
| 0x5169a8 | 476 | drawArc | draft_diff | 62.2 | 87.2 | simGuiHudRadar.cpp | |
| 0x517170 | 96 | distance | draft_diff | 30.0 | 60.0 | simGuiHudRadar.cpp | compiled 76 B vs retail 96 B: shape |
| 0x5171d0 | 540 | drawBlip | draft_diff | 81.9 | 89.5 | simGuiHudRadar.cpp | |
| 0x5173ec | 760 | drawBlips | draft_diff | 76.3 | 97.6 | simGuiHudRadar.cpp | register |
| 0x517874 | 2552 | HudMtrRadar::onRender | draft_diff | 65.8 | 87.9 | simGuiHudRadar.cpp | big |
| 0x518310 | 648 | HudMtrRadar::onAdd | draft_diff | 90.9 | 99.3 | simGuiHudRadar.cpp | register |
| 0x518650 | 2716 | drawTicks (free function) | draft_diff | 57.0 | 99.0 | simGuiHudRadar.cpp | register or frame |
| 0x5190ec | 296 | RadarConsts array ctor group | unwritten | | | | no symbol in the draft object; static ctor group, needs whole file |
| 0x519214-0x519254 | 9 x 8 | Responder thunks | unwritten | | | | compiler output |
| 0x519350 | 648 | HudMtrShields ctor | draft_diff | 94.3 | 94.3 | simGuiHudShields.cpp | second_tier.csv lists it (645 B) as exact: stale |
| 0x519fc0 | 272 | tickHighlight | draft_diff | 79.1 | 97.3 | simGuiHudShields.cpp | register; blockers.csv row |
| 0x51a4e8 | 924 | makeLabels | draft_same_shape | 100 | | simGuiHudShields.cpp | p3 line parked: data shifts by 4 B (drawGauge literal of unswapped file); second tier |
| 0x51a884 | 264 | drawLabels | draft_diff | 81.6 | 98.3 | simGuiHudShields.cpp | register; blockers.csv row |
| 0x51ad48 | 84 | ShieldConsts array ctor | unwritten | | | | static ctor group, needs whole file |
| 0x51ad9c-0x51addc | 9 x 8 | Responder thunks | unwritten | | | | compiler output |
| 0x51aed8 | 400 | HudMtrAimReticle ctor | draft_same_shape | 100 | | simGuiHudAimRet.cpp | exact; vtable and file-end block need the whole file; second tier |
| 0x51b0e0 | 1380 | HudMtrAimReticle::onRender | draft_diff | 59.9 | 87.9 | simGuiHudAimRet.cpp | |
| 0x51b644 | 468 | centre | draft_diff | 95.9 | 98.2 | simGuiHudAimRet.cpp | register |
| 0x51b85c | 3096 | drawLead | draft_diff | 53.5 | 82.8 | simGuiHudAimRet.cpp | big; bf_hudmtr_a_2026-12-03.md |

(the three thunk groups are 27 rows of 8 B in the answer; the three Vector<int> rows and 0x514788 are single rows.)

## Next units
1. Radar onRender 0x517874 + drawTicks 0x518650 (5268 B), spelling_round: drawTicks is 99.0 lenient, so a register/frame spelling; onRender 87.9 lenient.
2. AimReticle onRender, centre, drawLead (4944 B), spelling_round: centre 95.9, onRender 59.9, drawLead 53.5 (the latter two need structure work first).
3. Whole-file closure (4028 B), whole_only: Radar ctor 1188, Shields ctor 648, AimRet ctor 400 (exact), makeLabels 924 (exact), 0x5190ec 296, 0x51ad48 84, 27 thunks 216, Vector<int> 0x5146a4/d4/f0 + 0x514680/0x514788 272 B; counts only when the three file ends (vtable, static ctor group, thunks) are exact.
4. Radar mid drawing drafts (3564 B), spelling_round: drawSweep, drawRing, drawArc, drawBlip, drawBlips.
5. Near-exact small drafts (3160 B), spelling_round: makeRing, makeArc, makeBars, makeGauge, makeWedge (1688 B, 96.7-99.5 lenient), Radar onAdd, distance, hudSlot78 (register only), tickHighlight, drawLabels.

## Stale records
- tables/second_tier.csv 0x519350 (Shields ctor, "exact"): measured DIFF 94.3 strict now.
- hudmtr_2026-11-25.md: "0x513e70 functional": no such row in tables/functional.csv (strict 81.3, REGISTERS-ONLY).
- open_functions.py text scan marks the thunks, Vector<int> instances and 0x5190ec/0x51ad48 as "draft"/"blocker": they have no body in any draft.
- blockers.csv Radar ctor "-S 88%": measured 90.7 lenient, 78.0 strict.
- class_runs row for simGuiHudAimRet.cpp lists "0x513e70-0x524008" as its range: it holds the Ctrl, Radar and Shields work too.

## Not covered
No -s run; classes (register/shape) inferred from the strict versus -S gap. Whole-file swap placement and the vtable/end-block blockers were not re-tested. Nothing else of the window left.
