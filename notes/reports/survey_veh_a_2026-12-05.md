# survey veh_a 2026-12-05: Vehicle file A, first half, 0x466f1c-0x470894

Window: 88 functions in the status table; 55 matching (9,552 B, 17 swapped parts), 33 unstarted (29,736 B). Measured with try_func (strict, then -S on a DIFF), $SS_WORK = work/sv_veh_a (measure.log).
The `state`/`files` column of open_functions.py was wrong for 15 of the 33: it says "draft" for functions that have no body anywhere (only calls or comments name them).

## Summary by kind
- never written: 15 functions, 24,120 B (ctor, dtor, 0x468078, 0x468950, 0x469938, 0x469fa0, processEvent, baseMessageEvent, baseActionEvent, the net/inspect block, setTarget, 0x4704a4, 0x4670c0)
- draft with a DIFF: 18 functions, 5,616 B (all at or near a recorded stop rule; none SAME-SHAPE)
- exact but not in the relink: none among the 33 (the exact ones of the window are already swapped, or are the matching ones 0x46cd58, 0x468e78 etc. outside the unstarted list)

## Functions
| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x4670c0 | 56 | findVehicleDefinition | unwritten | | | | declared in vehicle_p.h, no body; id lookup in a definition list; fresh |
| 0x4670f8 | 2292 | Vehicle::Vehicle | unwritten | | | | ctor, calls ESDamage ctor 0x462f60, VehicleCollisionImage 0x46d2b8; veh10 report; fresh, large |
| 0x4679ec | 872 | Vehicle::~Vehicle | unwritten | | | | undoes the ctor member by member, Vector dtor instances in the file end block; fresh |
| 0x468078 | 1560 | Vehicle slot 67 (onAdd-like) | unwritten | | | | "squad", loadAIData, orders file; literal mid-dword at 0x6c5c3c..42 |
| 0x4688fc | 84 | Vehicle::sub_4688fc | draft_diff | 51.5 | 69.7 | vehicle_m5.cpp | node of a part; 7 callers in file A |
| 0x468950 | 1236 | Vehicle::buildDamageLookup | unwritten | | | | writable literal "Aux_**" patched in place (quirk C41) |
| 0x468e24 | 84 | Vehicle::vfunc_58 | draft_diff | 87.5 | 96.9 | vehicle_m5.cpp | slot 58, rotates a vector |
| 0x469174 | 316 | Vehicle::sub_469174 | draft_diff | 31.9 | 76.6 | vehicle_m5.cpp | nav marker list, Vector<NavInfo> |
| 0x4692b0 | 44 | Vehicle::sub_4692b0 | draft_diff | 81.8 | 100 | vehicle_m5.cpp | REGISTERS-ONLY; no row in functional.csv |
| 0x4692dc | 220 | Vehicle::sub_4692dc | draft_diff | 86.8 | 100 | vehicle_m5.cpp | REGISTERS-ONLY; no row in functional.csv; ends mid-dword (0x6c5c4d) so cannot be swapped alone |
| 0x469938 | 1640 | Vehicle per-step tick | unwritten | | | | sounds 0x706ed/0x706ee; fresh |
| 0x469fa0 | 1372 | Vehicle onAdd-like | unwritten | | | | "MissionCleanupGroup", "PlayerPSC", "orbitCamera" |
| 0x46a71c | 368 | Vehicle::onDeleteNotify | draft_diff | 88.8 | 98.1 | vehicle_m5.cpp | blockers row 16: stop rule, 13 spellings, inline SimEvent zeroing registers |
| 0x46a88c | 672 | Vehicle::processEvent | unwritten | | | | switch with Borland exception frame, dispatches to 0x46ab2c etc. |
| 0x46ab2c | 2376 | baseMessageEvent | unwritten | | | | called from Herc, Tank, Flyer files; no body |
| 0x46b6f8 | 3544 | baseActionEvent | unwritten | | | | called from Herc, Tank and vehicle_p1; no body |
| 0x46c4d0 | 780 | Vehicle::sub_46c4d0 | draft_diff | 89.2 | 97.8 | vehicle_m4.cpp (m4.new same) | trigger-like event |
| 0x46c7dc | 340 | Vehicle::processQuery | draft_diff | 95.9 | 99.0 | vehicle_m4.cpp (m4.new same) | zero stores of the light query |
| 0x46cdc0 | 768 | placeAtDropPointCaller | draft_diff | 44.9 | 68.5 | vehicle_vm2.cpp | first draft (bf_veh 2026-12-03), index -2 branch a stand-in; class_runs rows 267/298/313 still say "not worked" |
| 0x46d6c4 | 1040 | Vehicle::inspectRead | unwritten | | | | veh8 report; fresh |
| 0x46dad4 | 1696 | Vehicle::inspectWrite | unwritten | | | | its literals start 0x6c5e9b, which blocks 0x46fe20.. from swapping |
| 0x46e174 | 3420 | SimNetObject slot 27 | unwritten | | | | fresh |
| 0x46eed0 | 476 | Vehicle::getUpdatePriority | draft_diff | 96.4 | 98.8 | vehicle_m3.cpp | slot 23 |
| 0x46f0c8 | 68 | Vehicle::getEyePosition | draft_diff | 54.5 | 95.5 | vehicle_m3.cpp | slot 72, returns Point3F by value |
| 0x46f244 | 200 | Vehicle::sub_46f244 | draft_diff | 80.0 | 81.5 | vehicle_m3.cpp | lock-on test |
| 0x46f30c | 1336 | Vehicle::setTarget | unwritten | | | | builds TargeteurChangedEvent 0x452 / DamageChangedEvent 0x451 inline; emits communals |
| 0x46f844 | 380 | Vehicle::sub_46f844 | draft_diff | 72.7 | 88.3 | vehicle_m3.cpp | veh8: two rounds on loop shape, no movement |
| 0x46f9c0 | 372 | Vehicle::sub_46f9c0 | draft_diff | 45.1 | 83.0 | vehicle_m3.cpp | same family as 0x46f844, not retried |
| 0x46fca4 | 224 | Vehicle::sub_46fca4 | draft_diff | 86.1 | 96.7 | vehicle_m3.cpp | |
| 0x46fd84 | 156 | Vehicle::sub_46fd84 | draft_diff | 38.5 | 78.9 | vehicle_m3.cpp | three byte stack temporaries (veh8 report) |
| 0x4701c4 | 84 | Vehicle::sub_4701c4 | draft_diff | 97.1 | 97.1 | vehicle_m2.cpp | one mov difference in inline ok() of Ref424 |
| 0x470218 | 652 | Vehicle::getMountPosition | draft_diff | 47.7 | 88.7 | vehicle_m2.cpp | inline RandomGen::getInt: max in a stack slot (same as GuiHeadAnimate::onRender, blockers row 65) |
| 0x4704a4 | 1008 | Vehicle fire-mask handler | unwritten | | | | server fires, client plays; callees 0x4952d4 0x495354 0x495520 0x49557c now exact in Weapon files |

## Next units
1. 0x468078, 0x468950, 0x469938, 0x469fa0, 0x46a88c (6,480 B), fresh_write. Never written; literals in 0x6c5c3c-0x6c5cb8 are mid-dword so a part 0x468078-0x46a71c needs all of them exact (plus 0x4692dc and 0x46a71c) before it swaps: whole_only in effect.
2. 0x46d6c4, 0x46dad4, 0x46e174 (6,156 B), fresh_write: inspect/net block, needs vehicle_m3.h layout only; inspectWrite's literals (0x6c5e9b) also unblock the exact 0x46fe20/98/ff84.
3. 0x46ab2c, 0x46b6f8 (5,920 B), fresh_write: event handlers with many callers already written against them; needs nothing first.
4. 0x4670f8, 0x4679ec, 0x4670c0 (3,220 B), fresh_write; ctor/dtor need the Vector template instances of the end block, so probably whole_only.
5. 0x46f30c + 0x4704a4 (2,344 B), fresh_write (setTarget communals note).
The 5,616 B of DIFF drafts are at stop rules except 0x46f9c0, 0x46fd84, 0x46cdc0 (spelling_round candidates).

## Stale records
- class_runs.csv rows 267, 298, 313, 332 and the veh9 head say 0x46cdc0 "not worked"; vehicle_vm2.cpp holds a draft (DIFF 44.9%, bf_veh 2026-12-03).
- class_runs row 21 and veh10 report: 0x4688fc DIFF is still true; 0x4692b0 and 0x4692dc are called "functional" but tables/functional.csv has no row.
- The blockers row for "vehicle manager reloads" is partly resolved (5 of 7, swapped as m5e/m5f/m5g); only onDeleteNotify 0x46a71c is left.
- open_functions.py shows "draft" for 15 unwritten functions (text hits are calls or comments).

## Not covered
Tribes/sibling twins for the unwritten functions were not searched; the net block and ctor were not checked against sources.py.
