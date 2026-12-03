# Triage of the 36 requests of the 153rd run (wf_req154, read-only; nothing applied)
Sources: recon/notes/batch153/requests.txt (R-number = its line number), headers in recon/include, tools/swaps.txt, retail 1.000 via earlier reports. Preflights ran against a copy (work/wf_req154/swaps.txt, SS_WORK=work/wf_req154); no check_state. "Bytes" = retail bytes made swappable/compile. The 152nd APPLY rows (headers) were being edited meanwhile: rows touching those headers are checked against the file as read, a moved preflight is not chased.

id | target | change | verdict | bytes | evidence
---|---|---|---|---|---
R1 | projectile_re2.cpp stand-in ssApplyRadiusDamage -> 0x44bfc8 | define 0x44bfc8 (1564 B, unstarted in names_export_retail) under that mangled name or rename the stand-in | NEEDS PIN/RENAME | 1564 | split_verified has re2 at 0x44bec8..0x44bfc8; 0x44bfc8 itself has no file; only extern in re2.cpp:8/40
R2 | 0x44f188 type descriptor | mark in status table | APPLY (table row, none) | 0 | tables/export_gaps.csv:113 already `0x44f188,336,a,type descriptor` (336 B there, request says 304) -> ALREADY DONE (size differs, note only)
R3 | projectile_p.h Projectile ctor decl for 0x448810 | header request, signature unknown | UNSURE | ? | no ctor decl in projectile_p.h; 0x498f78 is a call_target start (function_starts_extra:692); signature not worked out
R4 | hudBase_p.h HudMapIcon typed pairs (+8 Point2F, +0x10 Point2F, +0x18 Point2I, +0x2c, +0x34 Point2I; +0x4c/+0x50 renames) | APPLY (layout same offsets, header has floats/ints today; HudMapView users swapped: run header_change.py, risk medium) | z1/z2 parts | hudBase_p.h:83-101 has x,y/pad10/screenX.. as separate scalars
R5 | swaps.txt add projectile_x2 44bc0c | add line | APPLY | 73 | preflight PASS (1 of 1 exact, no overlap, placement OK)
R5b | swaps.txt add projectile_rd1 44a71c | add line (same request line) | APPLY | 428 | preflight PASS
R6 | projectile_p.h pad434 -> Point3F p434; pad404 -> int f404; keep kill symbol | APPLY (projectile_p.h includers swapped; header_change.py) | feeds rd2 kill | projectile_p.h:103 pad404[4], :114 pad434[12] still present
R7 | projectile_q4 onHit query type=-1 mask=0x2000 | check | UNSURE (check item, not a change) | 408 | no tool run; onHit 0x44b5b8 already swapped? check by grep of projectile_q4 query fields
R8 | projectile_rd2 (kill) 83.8% DIFF, private projectile_rd.h | none | DROP (informational; waits for R6 + fresh pass) | 0 | rd2 not in swaps
R9 | swaps add esCSDelegate_rl1 45eed0 6c41f0 | add line | APPLY | 2945 | preflight PASS (3 of 3 exact, text 0x45eed0-0x45fa51, data 0x6c41f0-0x6c4288, no overlap)
R10 | fold rl1 spellings into esCSDelegate.cpp | optional | DROP (after R9 rl1 is the swapped file; folding is cosmetic) | 0 | 
R11 | tank_p2.cpp getEyePosition named Point3F r | draft spelling | APPLY (agent-owned file edit) | small | tank_p2.cpp exists; tank_p2a..p2g already in swaps, p2.cpp is the draft
R12 | tank_p2.cpp sub_431064 getNode, no local i | functional spelling | APPLY (same file, low) | small | as R11
R13 | tank_p2.cpp sub_432790 SimContainer *z=0; findObject(...)->addObject (98.9%) | spelling | APPLY (same file) | small | as R11
R14 | hudBase_p.h add HudMapView::issueOrder(float,float) 0x512460 and centerInParent() 0x50e35c | header add, today only in private hudMapOrd_p.h:163-164 / hudMapZoom_p.h:163 | APPLY (with R4) | 373 (ri3) + centerInParent | not in include/hudBase_p.h (grep)
R15 | hudBase_p.h rename stand-in 0x50dce8 maskAt -> updateHover(bool, Point2I); maskAt = 0x50e0c8 | rename | APPLY (with R4, R14) | 992 | hudBase_p.h:159 maskAt is 0x50e0c8; the 0x50dce8 stand-in named maskAt lives in the private hudMap*_p.h copies
R16 | ri3 includes console.h: pin Vector<const char*> communals; swaps line needs DATA 6dda27 | add line with data | APPLY (pins: the lead checks the communals with the real check) | 373 | preflight PASS with `simGuiHudBase_ri3.cpp 512460 6dda27` (data 0x6dda24-0x6ddb24, no overlap)
R17 | BORLAND_QUIRKS candidate: global Vector via local pointer keeps address in register | doc note | APPLY (docs line, no bytes) | 0 | for inspectRead (82.4%)
R18 | esDamage.h addPart(int id, int kind, int tag, float health, int armorOf, int field8) | header change | APPLY (esDamage.h:166 today `(id, kind, field8, armorOf, health, tag)`; esDamage_rk.h/rk1 already use the new order; esDamage_p2/p2x1 and vehicle_p.h:267 sub_463538 touch it: together, risky) | 0x463538 part of rk1 (>=500 B) | esDamage_rk1.cpp:46 uses new order
R19 | 0x4630a8 must be non-static `int firstNodeMaterial(TS::Shape*, int)` in a later part | note for the part | APPLY (note, no header) | ~100 | no declaration of firstNodeMaterial in headers
R20 | dumpContains 0x46375c 422 B not swapped (out-of-line inlines) | needs a file with onAdd | UNSURE (fresh pass) | 422 | agent could not emit inlines after it
R21 | vehicle_p.h int at +0x740 inside pad72a for Flyer 0x43f9d0 | header add (widest fan-out) | UNSURE (do last; vehicle_p.h:738 pad72a[0x750-0x72a]) | ? | retail reads [ebx+0x740]
R22 | flyer_rc.h: FlyerTrack grows past 0x34, merge into flyer_p.h/q/qg | header merge | UNSURE (RISKY, ~8 swapped includers; with R27) | ? | flyer_rc.h present
R23 | Vehicle::isRemote returns int/UInt32 | untested idea | DROP (no test, no change) | 0 | 
R24 | Weapon.h WeaponArrayMountEvent inline ctor `{ type=0x44a; flags.set(1); flags.set(8); }` then flyer_rb5 drop manual stores | header add | APPLY | processEvent 0x437b6c (size not checked) | Weapon.h:367-380 has no ctor; tank_p.h:364 has it (the private tank_p.h copy); may need @$xt$9SimObject/@$bdele$qpv pins
R25 | vehicle_p.h VehicleDef +0x188/+0x1a8 strings in Flyer::onPreLoad 0x438fcc | header or overlay | UNSURE (aimRate at vehicle_p.h:198; rb8 uses private overlay; same as 152nd R12) | 80 | rb8 swapped in swaps:1303 (0x438f94)
R26 | flyer_rb4 swap order: rb7 first then rb4 data 6b941c | swaps line | UNSURE (rb7 already in swaps:1302 with 6b9437; rb4 not in swaps; preflight not run: needs the lead one line at a time) | ~1200 (0x437f0c-0x4381b4, 680 B) | swaps:1299-1303 hold rb1,rb2,rb6,rb7,rb8 only
R27 | add flyer_rb.h as successor of flyer_q.h (sae +0xb30, axisE/F, thrustCac, sound ids) | header merge | UNSURE (RISKY with R22: do as one header_change.py FLYER) | ? | flyer_rb.h present
R28 | joinDelegate_ro2 0x537194 exact, fails preflight | re-split x5/ro2 data | NEEDS PIN/RENAME (data re-split) | 399 | preflight FAIL re-run: data [0x6e38b4,0x6e38c8) overlaps x5 [0x6e3810,0x6e38b8) (swaps:1211) and _DATA 0x6e38a6 not a multiple of 4 (O3)
R29 | showList: addAddress/setVisible use 2nd cast result (GuiServerScrollList) | not solved | UNSURE (agent item) | ? | informational finding
R30 | joinDelegate.cpp setupAddDialog: third control reuses `label` | draft fix | APPLY (draft edit) | small | 
R31 | vehicle_p.h add warnEmptySlots(int,int,float) 0x479c2c and inline getMountSlot (names guesses 0.3) | header add | APPLY (vehicle_p.h fan-out: batch with R21) | ? | not present (grep)
R32 | playOrderSound 0x4799f8 stack order is (int unk, float a, float b) | header fix of declared order | APPLY (with R31) | ? | vehicle_p.h declares float a, float b, int unk
R33 | 0x4799f8 needs callee stand-ins 0x467010 (60 B) and 0x6a9464 | naming first | NEEDS PIN/RENAME | 60 + ? | 0x467010 unstarted
R34 | simGuiHudAimRet.cpp #include hudManager_p.h; drawMarkers body from tools_wf_hudmtr/drawMarkers_variant.txt (96.1%) | include | ALREADY DONE (include at simGuiHudAimRet.cpp:16); variant file exists: APPLY drawMarkers body | drawMarkers (size not checked; 96.1% strict, not exact) | 
R35 | not worked: drawLead 0x51b85c, drawContacts 0x51ca50, drawNavPoint 0x51d428, renderShape 0x521678 (5188 B), WeapDisplay::render 0x51fea8 | fresh agent | UNSURE (assignment, not a change) | 5188+ | 
R36 | permuter output under recon/notes/permuter | none | DROP | 0 | informational

## Counts (R-numbers 1-36; R5b split off R5, so 37 rows)
APPLY: R4,R5,R5b,R6,R9,R11,R12,R13,R14,R15,R16,R17,R18,R19,R24,R30,R31,R32 and R34 (drawMarkers body) = 19
ALREADY DONE: R2,R34 (include only) = 2
DROP: R8,R10,R23,R36 = 4
NEEDS PIN/RENAME: R1,R28,R33 = 3
UNSURE: R3,R7,R20,R21,R22,R25,R26,R27,R29,R35 = 10

## Apply in this order (bytes unlocked, highest first)
1. R9 esCSDelegate_rl1 swaps line `45eed0 6c41f0`: 2945 B, preflight PASS, no header, no risk.
2. R6 projectile_p.h (p434, f404) + R5/R5b swaps lines x2 (73 B), rd1 (428 B, both PASS): 501 B at once; R6 then lets rd2 (kill) be rerun. header_change.py projectile_p.h.
3. R4+R14+R15+R16 (hudBase_p.h HudMapIcon pairs, issueOrder/centerInParent, updateHover rename; ri3 line with data 6dda27, preflight PASS): ri3 373 B swappable at once, 0x50dce8 992 B after the rename. Medium risk (HudMapView parts swapped): header_change.py.
4. R18 (+ R19) esDamage.h addPart order: rk1 (0x463460/0x463538/0x463648) goes in; touches esDamage_p2/p2x1 and vehicle_p.h:267: do together, risky.
5. R24 Weapon.h inline ctor, then flyer_rb5 (processEvent 0x437b6c).
6. R34 drawMarkers variant (96.1%, not exact yet) and R11-R13 tank_p2 spellings: spelling edits in agent-owned drafts, small bytes.
7. R26 flyer_rb4 (680 B), after R22/R27 flyer header merge (RISKY, one header_change.py FLYER).
8. R1 0x44bfc8 (1564 B) and R28 ro2 (399 B, data re-split of x5) need a pin/split decision first.
9. R21/R31/R32 vehicle_p.h (widest fan-out): last, with R25.
10. R35 the five unworked hud functions (5188 B+): one fresh agent.
