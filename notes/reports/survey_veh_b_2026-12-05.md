# survey veh_b 2026-12-05: Vehicle file second half and Vehicle AI members, window 0x470894-0x481f34

Read-only survey (174th session). 94 functions the status table calls unstarted, 44,368 B. Measured now with try_func.py (strict, then -S).
Totals by state (bytes): draft_diff 27,740 (35 functions incl. 0x471854 whose figures come from a record), draft_same_shape 1,332 (5), unwritten 13,676, not_code 1,620.
Window note: 0x47dae4 (vehicle_p2j) and 0x47e7a8 (vehicle_p2k) are active lines of tools/swaps.txt (1186, 1191), so they are not in the unstarted list; the AI members left are aiSetMountInputs, aiRangeScale, aiUpdateTarget, aiAcquireNearby.
The packUpdate 0x47f4b0 draft (vehicle_p3.cpp) is not an unstarted row; measured strict 98.8, -S 99.1 (blockers row 12).

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x470894 | 2812 | Vehicle::sub_470894 | unwritten |  |  |  | fresh: per-step control/fire update of the controlled vehicle (vehicle_m2.cpp head comment); no twin looked up |
| 0x471520 | 492 | Vehicle::initShapeNodes | draft_diff | 79.2 | 94.2 | vehicle_m2.cpp | vtable slot 60; veh7: also owns mid-dword literals |
| 0x471854 | 1680 | Vehicle::sub_471854 (damage event handler) | draft_diff | 54.7 | 87.1 | tools_we_veh_b/vehicle_qb_sub_471854.draft.txt | draft is a .txt outside code/, includes do not resolve from a scratch copy: figures from we_veh_b report; header requests block it |
| 0x471ef0 | 128 | Vehicle::sub_471ef0 | draft_diff | 77.6 | 98.0 | vehicle_m2.cpp | veh7 lists it at -S 97-99.6; literal owner |
| 0x471f70 | 628 | Vehicle::sub_471f70 | draft_diff | 91.9 | 99.6 | vehicle_m2.cpp | -S 99.6, no variant round recorded in my greps; spelling_round candidate |
| 0x472394 | 756 | Vehicle::sub_472394 | draft_diff | 56.2 | 87.6 | vehicle_m2.cpp | veh7 78.7% -S (stale: now 87.6) |
| 0x472688 | 156 | Vehicle::sub_472688 | draft_diff | 74.1 | 98.1 | vehicle_m2.cpp | veh7: -S 97-99.6; literal owner |
| 0x472724 | 472 | Vehicle::sub_472724 | draft_diff | 95.2 | 97.3 | vehicle_m2.cpp | veh7: owns mid-dword literal |
| 0x4728fc | 4088 | Vehicle::explode (guess) | unwritten |  |  |  | fresh: explode, owns the literal at 0x6c6001 (veh6); vehicle_m1.cpp has only a comment |
| 0x4738f4 | 592 | Vehicle::sub_4738f4 | draft_diff | 90.0 | 93.9 | vehicle_m1.cpp | veh6: 93.9% -S, matches record |
| 0x473f88 | 320 | Vehicle::sub_473f88 | draft_diff | 75.5 |  | vehicle_m1.cpp | REGISTERS-ONLY by -S; no row in functional.csv (veh6: this/new-object registers) |
| 0x4740c8 | 3232 | Vehicle::sub_4740c8 | draft_diff | 80.4 | 98.0 | vehicle_m1.cpp | 3,232 B; also owns mid-dword literals (veh6) |
| 0x474d98 | 296 | Vehicle::announce | draft_diff | 98.4 | 99.5 | vehicle_m1.cpp | owns the empty-string literal (veh6); closest to exact |
| 0x474ec0 | 864 | Vehicle::sub_474ec0 | draft_diff | 91.7 |  | vehicle_m1.cpp | REGISTERS-ONLY by -S; no row in functional.csv (veh6) |
| 0x475220 | 1460 | Vehicle::sub_475220 | draft_diff | 56.8 | 98.1 | vehicle_p0.cpp | veh5: two m_dot calls pass pointers through stack temporaries (slot/frame) |
| 0x475b18 | 680 | Vehicle::sub_475b18 | draft_diff | 70.5 | 97.7 | vehicle_p0.cpp | veh5: register roles |
| 0x4760ac | 368 | Vehicle::sub_4760ac | draft_diff | 45.8 | 56.6 | vehicle_p0.cpp | veh5 recorded 85% (Point2F temporary): measured now 56.6 -S, stale or worse spelling in file |
| 0x4766cc | 4000 | Vehicle::readPacketControlled | unwritten |  |  |  | fresh: reader twin of writePacketControlled 0x47621c (swapped as p0d); structure notes in vehicle_p0.cpp head |
| 0x477b68 | 120 | Vehicle::sumComponentMass | draft_diff | 97.8 | 97.8 | vehicle_p0.cpp | veh5: the 0.0 store before xor esi,esi |
| 0x477be0 | 116 | Vehicle::sumComponentF18 | draft_diff | 97.6 | 97.6 | vehicle_p0.cpp | same as 0x477b68 |
| 0x477c54 | 108 | Vehicle::maxComponentSize | draft_diff | 82.6 |  | vehicle_p0.cpp | REGISTERS-ONLY; no functional row |
| 0x477d44 | 740 | Vehicle::initComponentState | draft_diff | 95.4 | 97.7 | vehicle_p1.cpp |  |
| 0x478054 | 112 | Vehicle::updateComponentMask | draft_diff | 89.5 |  | vehicle_p1.cpp | REGISTERS-ONLY; no functional row |
| 0x478128 | 324 | Vehicle::mountComponent | draft_diff | 90.9 | 92.8 | vehicle_p1.cpp |  |
| 0x4782a4 | 516 | Vehicle::findScriptFn | draft_same_shape | 100 |  | vehicle_x4.cpp | SAME-SHAPE; swaps blocker: "::" literals (6 B) not dword aligned in _DATA (O3), needs the next function in the same part (vehaleft); p1.cpp version is 92.3/98.3 |
| 0x4784a8 | 484 | Vehicle::resolveScripts (fire_vehicleScriptCallback) | draft_same_shape | 100 |  | vehicle_p1.cpp | SAME-SHAPE; waits on a literal-block part 0x47953c-0x4799f8 (blockers row 15: literals start/end mid-dword) |
| 0x4786fc | 456 | Vehicle::withinLimits | draft_diff | 83.1 |  | vehicle_p1.cpp | REGISTERS-ONLY; no functional row |
| 0x4788c4 | 260 | Vehicle::withinTeamLimits | draft_diff | 93.0 |  | vehicle_p1.cpp | REGISTERS-ONLY; no functional row |
| 0x4789c8 | 488 | Vehicle::limitError | draft_diff | 83.6 |  | vehicle_p1.cpp | REGISTERS-ONLY; no functional row |
| 0x478bb0 | 276 | Vehicle::teamLimitError | draft_diff | 93.2 |  | vehicle_p1.cpp | REGISTERS-ONLY; no functional row |
| 0x478cc4 | 72 | findGhostPlayer | draft_same_shape | 100 |  | vehicle_p1.cpp | SAME-SHAPE; named exact in blockers row 15, waits for the literal-owner part (a string in _DATA) |
| 0x478d0c | 212 | Vehicle::sub_478d0c | draft_diff | 91.8 | 98.4 | vehicle_p1.cpp |  |
| 0x478de0 | 208 | Vehicle::weaponMass | draft_diff | 48.1 | 98.7 | vehicle_p1.cpp | strict low, -S 98.7: frame/slot kind of difference likely |
| 0x478eb0 | 224 | Vehicle::placeAtNavigator | draft_diff | 69.5 | 85.1 | vehicle_p1.cpp |  |
| 0x478f90 | 876 | Vehicle::placeAtNavigatorClear | draft_diff | 72.8 | 83.3 | vehicle_vm1.cpp | draft in vehicle_vm1.cpp (824 B vs 876 B retail); uses the 0x47a3d8 container-query Vector group |
| 0x47953c | 260 | Vehicle::setDisplayName | draft_diff | 83.3 | 89.2 | vehicle_p1.cpp | blockers row 15: would own the literal block 0x6c6168-0x6c61a0 |
| 0x4798f4 | 96 | Vehicle::aiArtilleryFired | draft_same_shape | 100 |  | vehicle_p1.cpp | SAME-SHAPE; literals start or end mid-dword (blockers row 15) |
| 0x479954 | 164 | Vehicle::aiArtilleryFire (send_ArtilleryOutOfAmmo) | draft_same_shape | 100 |  | vehicle_p1.cpp | SAME-SHAPE; same literal-owner block as 0x4798f4 |
| 0x4799f8 | 564 | Vehicle::playOrderSound | unwritten |  |  |  | fresh: described in vehicle_p1.cpp head (pilot voice line, two RandomGen reads); blockers row 15 literal block |
| 0x479c2c | 376 | Vehicle::warnEmptySlots (guess) | draft_diff | 72.1 | 93.0 | tools_wf_veh/vehicle_rp_warnEmptySlots.draft.txt | stand-in free function, measured from a scratch copy; wf_veh at stop rule: retail keeps the found flag as a char in memory |
| 0x479da4 | 304 | Vehicle::onPreLoad | draft_diff | 85.4 |  | vehicle_x3.cpp | x3 is REGISTERS-ONLY by -S (p1.cpp copy 99.0 -S); no functional row |
| 0x479edc | 224 | Vehicle::addIgnoredId | draft_diff | 87.1 | 97.1 | vehicle_p1.cpp |  |
| 0x47a13c | 76 | static initialiser of file A | unwritten |  |  |  | 76 B: RandomGen 0x71f464 seeded, global Vector 0x71f860, 0x71f870; needs the globals defined (veh4) |
| 0x47a188 | 20 | static destructor of file A | unwritten |  |  |  | 20 B, pair of 0x47a13c |
| 0x47a19c | 572 | type descriptors | not_code |  |  |  | 572 B: type descriptors (@$xt$ SimMovement, Persistent::..) in _TEXT after file A code (veh4 report); delinked from retail |
| 0x47a3d8 | 48 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a408 | 28 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a424 | 152 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a4bc | 48 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a4ec | 28 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a508 | 152 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a5a0 | 48 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a5d0 | 28 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a5ec | 152 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a684 | 48 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a6b4 | 28 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a6d0 | 148 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a764 | 48 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a794 | 28 |  | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4) |
| 0x47a7b0 | 152 | Vector<TargetEntry> (PairB) resize | unwritten |  |  |  | Vector<T> template instance (ctor 48 / dtor 28 / resize ~150 B), five element types; never written, not isolable (wf_veh, veh4); called from Vehicle +0x31c users (0x46b50a, 0x477ce2): the pin that failed m4a2 |
| 0x47a848 | 8 | communal/holder | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47a850 | 100 | holder function | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47a920 | 40 | holder function | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47ab08 | 28 | communal dtor | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47ab24 | 96 | holder function | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47ab84 | 28 | communal dtor | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47ac94 | 28 | communal dtor of ESRegenEvent | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47ad08 | 28 | communal dtor ESDestroyEvent (pin 47ad08) | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47ad24 | 96 | static ctor of file A tail | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47ad84 | 28 | static dtor of file A tail | unwritten |  |  |  | type-descriptor/holder/communal block 0x47a848-0x47ad84; p1 comment: stays delinked, no body written; not individually checked |
| 0x47a8b4 | 108 | SimMarker type descriptor | not_code |  |  |  | type descriptor data in _TEXT (aitails, PROGRESS_LOG 6839, blockers row 91 pointers); delinked |
| 0x47a948 | 448 | SimCanvas/Cursor/Event descriptors | not_code |  |  |  | type descriptor data in _TEXT (aitails, PROGRESS_LOG 6839, blockers row 91 pointers); delinked |
| 0x47aba0 | 80 | Order type descriptor | not_code |  |  |  | type descriptor data in _TEXT (aitails, PROGRESS_LOG 6839, blockers row 91 pointers); delinked |
| 0x47abf0 | 164 | OrderAttack type descriptor | not_code |  |  |  | type descriptor data in _TEXT (aitails, PROGRESS_LOG 6839, blockers row 91 pointers); delinked |
| 0x47acb0 | 88 | ESDestroyEvent type descriptor | not_code |  |  |  | type descriptor data in _TEXT (aitails, PROGRESS_LOG 6839, blockers row 91 pointers); delinked |
| 0x47aecc | 84 | GWCanvas type descriptor | not_code |  |  |  | type descriptor data in _TEXT (aitails, PROGRESS_LOG 6839, blockers row 91 pointers); delinked |
| 0x47ada0 | 4 | inline virtual of Vehicle (4 B) | unwritten |  |  |  | four-byte inline virtual, communal, emitted by the whole file (p1 head); no body |
| 0x47ada4 | 4 | inline virtual of Vehicle (4 B) | unwritten |  |  |  | four-byte inline virtual, communal, emitted by the whole file (p1 head); no body |
| 0x47ada8 | 4 | inline virtual of Vehicle (4 B) | unwritten |  |  |  | four-byte inline virtual, communal, emitted by the whole file (p1 head); no body |
| 0x47adac | 4 | inline virtual of Vehicle (4 B) | unwritten |  |  |  | four-byte inline virtual, communal, emitted by the whole file (p1 head); no body |
| 0x47adb0 | 4 | inline virtual of Vehicle (4 B) | unwritten |  |  |  | four-byte inline virtual, communal, emitted by the whole file (p1 head); no body |
| 0x47adb4 | 4 | inline virtual of Vehicle (4 B) | unwritten |  |  |  | four-byte inline virtual, communal, emitted by the whole file (p1 head); no body |
| 0x47adb8 | 72 | Vehicle::vfunc_69 | unwritten |  |  |  | 72 B inline virtual, communal; no body |
| 0x47ae00 | 204 | SimGui::Event dtor + Cursor dtor + descriptor | unwritten |  |  |  | comment only in vehicle_p2b0.cpp (aitails): communal dtors that need file A uses to emit |
| 0x47af20 | 88 | SimMarker::~SimMarker | unwritten |  |  |  | comment only in vehicle_p2b0.cpp; a stack SimMarker did not emit it |
| 0x47af78 | 60 | SimMarker inline virtual 1000000 + Resource<GFXBitmapArray> dtor | unwritten |  |  |  | comment only in vehicle_p2b0.cpp |
| 0x47ba48 | 712 | Vehicle::aiAcquireNearby | draft_diff | 73.2 | 95.9 | vehicle_p2h.cpp | class_runs veh3 says 90.7% -S (stale); 9 spellings, 3 permuter rounds |
| 0x47d2c8 | 1540 | Vehicle::aiSetMountInputs | draft_diff | 93.9 | 96.5 | vehicle_p2i.cpp | vehaip2i: edx/ecx joins, setae (C117-like); stop rule |
| 0x47d8cc | 112 | Vehicle::aiRangeScale | draft_diff | 58.7 | 93.3 | vehicle_p2i.cpp | retail keeps this/o in edi/ebp, addresses in ebx/esi; spellings A-C worse |
| 0x47d93c | 424 | Vehicle::aiUpdateTarget | draft_diff | 91.6 | 98.2 | vehicle_p2z.cpp | veh2: -S 97.0 (now 98.2); stop rule |
| 0x47e500 | 52 | Vehicle (52 B, between aiChooseTarget p2j and 0x47e534) | unwritten |  |  |  | fresh, small; not looked at (gap after p2j end 0x47e4f4) |
| 0x47f0c4 | 76 | Vehicle::OrderRetreat type descriptor | not_code |  |  |  | blockers row 91: type descriptor (retdata), emitted for the whole TU |
| 0x47fd5c | 5668 | Vehicle::unpackUpdate | draft_diff | 30.6 | 48.4 | vehicle_unpackUpdate.draft.cpp | partial draft (first part only, ~1,660 B of 5,668 B); rest unwritten (vehcunpack) |
| 0x481388 | 1476 | Vehicle::read | draft_diff | 35.1 | 86.0 | vehicle_p3.cpp | retail spills this to [ebp-4]; blockers row 13; permuter timed out at 600 s |
## Next units (largest first)
1. fresh_write, 11,464 B: explode 0x4728fc (4,088), readPacketControlled 0x4766cc (4,000; reader twin of the swapped writer 0x47621c), sub_470894 (2,812), playOrderSound 0x4799f8 (564). Needs nothing new; notes are in the head comments of vehicle_m2.cpp, vehicle_p0.cpp, vehicle_p1.cpp. Class as fresh: no body anywhere, callees named. (Also 0x47e500, 52 B, and the static pair 0x47a13c/0x47a188 need the file's globals defined.)
2. fresh_write, 5,668 B: Vehicle::unpackUpdate 0x47fd5c. A first part exists (strict 30.6, -S 48.4); the remainder is unwritten. Needs the asm read (Ghidra inverts the isFlagged nesting, veh1) and the slot-loop register order (vehcunpack). Counts only when the whole function is exact.
3. spelling_round, about 3,170 B in nine REGISTERS-ONLY drafts (0x473f88, 0x474ec0, 0x477c54, 0x478054, 0x4786fc, 0x4788c4, 0x4789c8, 0x478bb0, 0x479da4) plus the near-exact ones (-S >= 97: 0x474d98, 0x471f70, 0x472724, 0x477b68, 0x477be0, 0x477d44, 0x47d2c8). First step: add the nine functional.csv rows, they have none. Needs nothing first.
4. header_first, 1,680 B: 0x471854 (damage event handler, 54.7 strict). The we_veh_b report lists header requests (vehicle_p.h, esDamage); the draft is a .txt in tools_we_veh_b and needs them before it compiles from code/.
5. swap_ready, 1,332 B: findScriptFn 0x4782a4 (vehicle_x4.cpp), resolveScripts 0x4784a8, findGhostPlayer 0x478cc4, aiArtilleryFired 0x4798f4, aiArtilleryFire 0x479954, all SAME-SHAPE. Needs placement work: literals that start or end mid-dword; a part 0x47953c-0x4799f8 would own the block 0x6c6168-0x6c61a0, which needs setDisplayName (83.3) and countLiveComponents exact first (blockers rows 15 and 93).
Not a unit: Vector<T> groups, communal dtors and holders 0x47a3d8-0x47af78 (about 2,060 B unwritten, whole_only: not isolable, they are emitted by file A's uses); type descriptors (1,620 B) are not code.

## Stale records
- class_runs veh5: 0x4760ac "85%" and veh3 aiAcquireNearby "90.7% -S"; measured 56.6 -S and 95.9 -S (strict 45.8 / 73.2).
- class_runs veh7: 0x472394 78.7% -S; measured 87.6 (strict 56.2).
- class_runs veh4: "unwritten 0x478f90, 0x479c2c": drafts exist (vehicle_vm1.cpp 72.8/83.3; tools_wf_veh 72.1/93.0). veh1: unpackUpdate "unwritten": a partial draft exists.
- class_runs rows vehicle_p2j and p2k (and veh2 "unwritten 0x47dae4, 0x47e7a8"): both parts are swapped now.
- class_runs vehicle_p2i: 91.5/92.7 funcdiff; strict now 93.9 (aiSetMountInputs).
- functional.csv has only two Vehicle rows (0x47b56c, 0x47e648); nine REGISTERS-ONLY drafts in this window have none.
- vehicle_p1.cpp head still says "NOT WRITTEN" for 0x478f90 and 0x479c2c (drafts exist elsewhere).
- w.csv states come from a text scan: descriptors and Vector groups show as draft/blocker; none of those has a body (checked by the p1 and p2b0 head comments).
- vehcleft said port_file read DIFF 12.8; try_func strict now 35.1 (-S 86.0, unchanged).

## Not covered
The "navm renames in vehicle_m5" lead is outside this window (0x467d54 range). Rows 0x47a848-0x47ad84 (holders, communal dtors) were classed from head comments and the aitails report, not looked at one by one; they are unwritten, state not individually verified. 0x471854 and 0x479c2c drafts are .txt files: 0x479c2c measured from a scratch copy (72.1/93.0), 0x471854 not (figures from we_veh_b). 0x47e500 (52 B) not looked at.
