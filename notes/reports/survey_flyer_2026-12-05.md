# Survey Flyer 0x43705c-0x442998 (174th session, 2026-12-05)

Status-table unstarted functions in the window: 52 (31892 B). Strict figures measured with try_func on 2026-12-05.

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x43705c | 56 |  | draft_diff | 38.3 | 72.3 | flyer_p1a.cpp | findDef: 7 spellings, best 42.9% at stop rule; Tank::findDef 0x42ea54 same puzzle (same 38.3%), shared cause unknown |
| 0x437094 | 616 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x4372fc | 528 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43750c | 256 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x437f0c | 396 | Flyer::Vehicle_vfunc_67 | draft_same_shape | 100 |  | flyer_rb4.cpp | not in relink: data preflight fails, rb4 pool ends on the pad byte 0x6b9437 where rb7 (swapped) starts a literal mid-dword; twin Tank::initialize 0x42f884 is draft |
| 0x438098 | 284 |  | draft_same_shape | 100 |  | flyer_rb4.cpp | same blocker as initialize (rb4 data overlap with rb7); twin Tank::onAdd draft |
| 0x4381cc | 380 |  | draft_diff | 58.1 | 100.0 | flyer_qf.cpp | -S REGISTERS-ONLY, compiled 373 B vs retail 377 B; functional candidate (not in functional.csv); twin Tank::inspectRead 0x42fce8 is draft |
| 0x438428 | 676 | Flyer::onSimActionEvent | draft_diff | 97.8 | 98.9 | flyer_ub1.cpp | close; not looked into by a variant round per records |
| 0x4386e4 | 1576 |  | draft_diff | 81.7 | 95.4 | flyer_vg1.cpp | onSimRenderQueryImage; bf_flyer_a report; largest draft of the A part |
| 0x43901c | 16 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43902c | 60 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x439068 | 28 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x439084 | 96 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x4390e4 | 84 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x439138 | 112 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x4391dc | 12 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x4391e8 | 84 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x4399b4 | 624 | Flyer::SimMovement_vfunc_46 | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x439c24 | 72 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x439c6c | 1336 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43a1a4 | 2124 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43a9f0 | 368 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43b080 | 16 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43b090 | 16 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43b290 | 612 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43b53c | 1576 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43bb64 | 292 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43bc88 | 144 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43bd18 | 724 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43bfec | 348 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43c148 | 644 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43c410 | 964 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43c7d4 | 1300 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43cce8 | 460 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43ceb4 | 436 |  | draft_diff | 92.2 | 96.9 | flyer_rc4.cpp | sub_43ceb4 (guess 0.1); not in swaps |
| 0x43d068 | 1480 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43d904 | 3224 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43ec28 | 2252 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x43f4f4 | 1108 |  | draft_diff | 93.4 | 95.2 | flyer_uc2.cpp | sub_43f4f4 (guess 0.1) |
| 0x4400a0 | 404 |  | draft_diff | 76.1 | 98.2 | flyer_qg.cpp | head comment: only register choice differs (ebx/esi swap); functional candidate |
| 0x440234 | 388 |  | draft_diff | 88.0 | 98.3 | flyer_qg.cpp | same register swap; functional candidate |
| 0x440d30 | 2796 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x441d04 | 936 | Flyer::readPacketControlled | draft_diff | 75.3 | 96.2 | flyer_vi4.cpp | readPacketControlled |
| 0x4421d4 | 1092 | Flyer::setVehicleType | draft_diff | 54.5 | 80.7 | flyer_p4b.cpp | setVehicleType (identical in flyer_vi5.cpp); retail has no ebp frame, add esp,-0x40 locals, id spilled; its id tables/literal pool block the tail part |
| 0x442618 | 188 | Flyer::processArguments | draft_same_shape | 100 |  | flyer_p4b_x1.cpp | not in relink: data pool 0x6b966c holds setVehicleType pod-node literals before processArguments literal; blocked by setVehicleType |
| 0x4426d4 | 276 | Flyer::writeRecordedControls | draft_same_shape | 100 |  | flyer_p4b_x1.cpp | same blocker (literal order, setVehicleType) |
| 0x4427e8 | 180 | Flyer::readRecordedControls | draft_diff | 85.9 | 85.9 | flyer_p4b_x1.cpp | body equals retail up to its ret; the 85.9% is the compiled symbol extending into the end block (265 B vs 178 B) of the same object; same blocker as its neighbours |
| 0x44289c | 72 |  | not_checked |  |  |  | end block of the TaggedClass<Flyer> object (static init/destruct) is inside the p4b_x1 object but try_func has no symbol to select it; not measured |
| 0x4428e4 | 16 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x4428f4 | 104 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x44295c | 32 |  | unwritten |  |  |  | no body in any recon file (text scan hint ignored) |
| 0x44297c | 28 | Persistent::TaggedClass<Flyer>::Persistent::AbstractClass_vfunc_1 | not_checked |  |  |  | end block of the TaggedClass<Flyer> object (static init/destruct) is inside the p4b_x1 object but try_func has no symbol to select it; not measured |

Bytes by state: {'draft_diff': 7232, 'unwritten': 23416, 'draft_same_shape': 1144, 'not_checked': 100}

## Next units
1. fresh_write, 11768 B: 0x43b290-0x43d904 (12 functions: 43b290, 43b53c, 43bb64, 43bc88, 43bd18, 43bfec, 43c148, 43c410, 43c7d4, 43cce8, 43d068, 43d904). Never written; tick (swapped) calls 43bd18/43cce8/43d068 and rc3 calls 43d904 only as names. Split in 2-3 briefs by the Tank twin order; needs flyer_ub.h/flyer_rc.h member names only.
2. fresh_write, 5048 B: 0x43ec28 (2252) and unpackUpdate 0x440d30 (2796). Neither has a body; packUpdate 0x4409dc and the packet readers are swapped or drafted, so the net layout is known.
3. fresh_write, 3900 B: 0x439c6c (1336), 0x43a1a4 (2124), 0x43a9f0 (368), 0x439c24 (72) between the helper set and the p4c part.
4. spelling_round, 1736 B: setVehicleType 0x4421d4 (54.5% strict) which blocks processArguments, writeRecordedControls, readRecordedControls (644 B same-shape) and the end block; two stop-rule rounds already used, needs a model of the no-ebp frame with spilled id.
5. swap_ready, 680 B: initialize 0x437f0c and onAdd 0x438098 (same-shape); needs a placement decision for the pad byte at 0x6b9437 shared with flyer_rb7 (merge rb4 and rb7 data or a pin).
Also: findDef 0x43705c (56 B) park (stop rule, same puzzle as Tank::findDef); 4381cc, 4400a0, 440234 are register-only functional candidates (not in functional.csv).

## Stale records
- tables/class_runs.csv Flyer row says the 2.3 KB tail waits on setVehicleType at 70%: measured 54.5% strict (80.7% -S).
- flyerleft report says p4b_x1 is "3 of 3 EXACT"; today readRecordedControls reads DIFF 85.9% only because the compiled symbol runs into the end block; the body matches to its return.
- class_runs rows we_flyer_b / bf_flyer_c "0x43ceb4-0x43ff3c (13 functions)" as open: 43ceb4 is a 92.2% draft, the rest of that span is swapped.
- Text-scan `named` rows (0x43901c, 0x4391dc, 0x4399b4, 0x43b290, 0x43b53c, 0x43bd18, 0x43cce8, 0x43d068, 0x43d904 and others) have no body of their own: files only mention them (callers, headers or the neighbour function).
- flyer_qg head comment figures (76.1/88.0 strict) confirmed.

## Not covered
Tank twin matching per function was not checked in detail: the Tank swapped functions are small helpers (25 swap lines); the Tank twins by order (initialize, onAdd, inspectRead, findDef) are drafts, so no Flyer unwritten function was found with a matched twin. Tribes leads not searched. 0x44289c and 0x44297c not measured (no selectable symbol).
