# Survey: Tank, 0x42dafc-0x43705c (174th session, read-only)

Range: 167 functions, 38,240 B; swapped (matching) 112 functions 12,568 B; unstarted 55 functions 25,672 B (range_state.py).
Split of the 25,672 unstarted B, measured now: never written 13,904 B (30 functions, plus 2 type descriptors 188 B counted apart);
draft with a body, stuck 11,480 B (22 functions, 21 at 18.7-98.2% strict); exact but not placed 100 B (Tank::~Tank 0x42ee70).
The status table says `unstarted` for all of them; 15 drafts are at 95% or better strict-or-lenient.
Measured with try_func.py (strict, then -S, -s); symbols by substring.

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x42dafc | 1060 | tankHullContact | draft_diff | 66.1 | 97.0 (-s 83.5) | tank_vj1.cpp | slot_frame; FP hull collision response, only caller slot-46 chain |
| 0x42df20 | 4 | (inline) | unwritten | | | | fresh |
| 0x42df24 | 332 | Tank slot 46 | unwritten | | | | tank1 report: thunk into the 0x4316a4 chain |
| 0x42e070 | 236 | sub_42e070 | unwritten | | | | declared only in tank_vj1 |
| 0x42e15c | 544 | | unwritten | | | | FP hull helper |
| 0x42e37c | 1300 | | unwritten | | | | FP hull helper (also called by steering) |
| 0x42e890 | 40 | Vector<CollisionSurface> ctor | unwritten | | | | template instance, Projectile 0x44b91f and SimContainer share it |
| 0x42e8b8 | 48 | its dtor | unwritten | | | | same |
| 0x42e8e8 | 72 | its setSize | unwritten | | | | same |
| 0x42e930 | 48 | its helper | unwritten | | | | same |
| 0x42ea54 | 56 | Tank::findDef | draft_diff | 38.3 | 72.3 | tank_p1.cpp | shape (global list walk); small, fresh spelling |
| 0x42ea8c | 764 | Tank::reset | draft_diff | 95.1 | 98.0 | tank_p1.cpp | register |
| 0x42ed88 | 76 | Tank::Tank() | draft_diff | 97.3 | 97.3 | tank_p1.cpp | shape |
| 0x42edd4 | 156 | Tank::Tank(int,int) | draft_diff | 82.8 | 92.0 | tank_p1.cpp | register |
| 0x42ee70 | 100 | Tank::~Tank | draft_same_shape | 100 | 100 | tank_p1.cpp | no record of why it is not placed; hole 0x42ee70-0x42eed4 beside swapped tank_p1a; needs swap_preflight |
| 0x42f884 | 448 | Tank::initialize | draft_diff | 98.0 | 99.6 | tank_p1.cpp | register |
| 0x42fce8 | 380 | Tank::inspectRead | draft_diff | 55.9 | 90.3 (-s 89.2) | tank_p1.cpp | slot_frame; tankleft: two Point3F locals not reproduced |
| 0x42ff44 | 980 | Tank::processEvent case 0x40b | draft_diff | 18.7 | 17.1 | tank_p1.cpp | shape; far off |
| 0x430330 | 836 | onSimRenderQueryImage | draft_diff | 97.4 | 98.3 | tank_ua1.cpp | register; partial file, not in swaps |
| 0x43080c | 240 | loadSoundAnimEvents | draft_diff | 96.5 | 98.8 | tank_p1.cpp | register; Herc twin has the same code |
| 0x4309c0 | 16 | | unwritten | | | | fresh |
| 0x4309d0 | 16 | | unwritten | | | | fresh |
| 0x4309e0 | 100 | SimGui::HudManager type descriptor | not_code | | | | tank_p1 head: emitted by the dynamic_cast |
| 0x430a44 | 140 | (HudManager label) | unwritten | | | | status-table label, unverified |
| 0x430ad0 | 96 | | unwritten | | | | same |
| 0x430b30 | 28 | | unwritten | | | | same |
| 0x430b4c | 88 | Tank type descriptor | not_code | | | | vehicle_vm_p.h: TD at 0x430b4c |
| 0x430ba4 | 4 | | unwritten | | | | fresh |
| 0x430ba8 | 4 | Vehicle_vfunc_61 | unwritten | | | | trivial slot |
| 0x430bac | 8 | Vehicle_vfunc_63 | unwritten | | | | trivial slot |
| 0x430bb4 | 20 | Vehicle_vfunc_65 | unwritten | | | | trivial slot |
| 0x430bc8 | 8 | Vehicle_vfunc_68 | unwritten | | | | trivial slot |
| 0x431064 | 944 | Tank::sub_431064 | draft_diff | 98.2 | 99.1 | tank_p2.cpp | register |
| 0x431480 | 304 | Tank::initShapeNodes | draft_diff | 92.6 | 97.9 | tank_p2.cpp | register |
| 0x4316a4 | 3204 | slot 46 callee chain | unwritten | | | | tank2 report: skipped, x87 hull physics |
| 0x432328 | 456 | Tank::setMode | draft_diff | 81.8 | 93.7 | tank_p2.cpp | register |
| 0x432790 | 476 | Tank::sub_432790 | draft_diff | 97.8 | 98.5 | tank_p2.cpp | register |
| 0x432ae0 | 16 | static ctor of Vector<int> tankDamageLists | unwritten | | | | the global is declared in tank_p2, no function of its own; the same copy serves Vehicle |
| 0x432af0 | 16 | its static dtor | unwritten | | | | same |
| 0x432b00 | 48 | Vector<int> instance | unwritten | | | | vehicle_m1 head: 0x4738f4 reuses this instance |
| 0x432b30 | 28 | same | unwritten | | | | same |
| 0x432b4c | 152 | | unwritten | | | | fresh |
| 0x432cd8 | 380 | Tank::sub_432cd8 | draft_diff | 88.2 | 96.4 | tank_p4.cpp | register |
| 0x432e54 | 768 | | unwritten | | | | called from tank_vj2; fresh |
| 0x43337c | 876 | sub_43337c | draft_diff | 79.1 | 97.9 (-s 91.2) | tank_vj2.cpp | slot_frame |
| 0x43372c | 412 | Tank::sub_43372c | draft_diff | 86.4 | 99.2 (-s 98.3) | tank_p4.cpp | slot_frame; blockers.csv: Vehicle turn-rate inline site |
| 0x4338c8 | 1236 | steering | unwritten | | | | blockers.csv: same turn-rate inline (aiManeuver_p* at 98-99.7%); needs that model |
| 0x433d9c | 1688 | steering | unwritten | | | | tank4 report: not written |
| 0x434788 | 544 | Tank::sub_434788 | draft_diff | 79.1 | 93.0 | tank_p4.cpp | register |
| 0x4349a8 | 584 | Tank::sub_4349a8 | draft_diff | 78.3 | 89.7 (-s 82.3) | tank_p4.cpp | slot_frame |
| 0x434bf0 | 1312 | | unwritten | | | | called from tick and sub_432cd8; fresh |
| 0x435478 | 560 | Tank::sub_435478 | draft_diff | 86.7 | 94.1 | tank_p3.cpp | register |
| 0x435b7c | 736 | Tank::packUpdate | draft_diff | 95.8 | 98.3 | tank_p3.cpp | register |
| 0x435e5c | 2472 | unpackUpdate | unwritten | | | | tank_p3 head: builds a SimEvent 0x405 and calls processEvent; fresh, packUpdate twin is the guide |
| 0x436914 | 212 | readPacketControlled | draft_diff | 95.8 | 98.6 | tank_p3.cpp | register |

## Next units
1. Hull-collision chain, 0x42df20-0x42e37c (2,420 B unwritten) + 0x4316a4 (3,204 B) + 0x42dafc draft (1,060 B): 6,684 B; fresh_write; floating-point code, one matcher for the chain with tank_vj1 as start.
2. Register-only drafts at 92-98%: 0x431064, 0x432790, 0x430330, 0x43080c, 0x42f884, 0x435b7c, 0x436914, 0x431480, 0x435478, 0x432cd8: 5,136 B; spelling_round; each already within -S reach, no new model.
3. Steering block 0x4338c8, 0x433d9c, 0x434bf0, 0x432e54: 5,004 B; model_first; the Vehicle turn-rate inline (blockers.csv, aiManeuver_p35/p17/p29, also Herc) must be pinned first.
4. unpackUpdate 0x435e5c: 2,472 B; fresh_write; packUpdate and readPacketControlled are near-exact guides.
5. Ghost-step drafts 0x43337c, 0x43372c, 0x434788, 0x4349a8, 0x432328: 2,872 B; spelling_round, slot-frame class (0x43372c waits on the same turn-rate model as unit 3).

## Stale records
- class_runs.csv row 6 (file B): says 0x431064 99.8%, initShapeNodes 93.9%, setMode 93.6%, 0x432790 97.4%; now 98.2, 92.6, 81.8, 97.8 strict.
- class_runs.csv row 7 (file C): 0x432cd8 89%, 0x434788 46%, 0x4349a8 82.3%, packUpdate 96.8%; now 88.2, 79.1, 78.3, 95.8 strict.
- tankleft report (row 226): 0x431064 42.8%, 0x432790 10.1%, initialize 37.9%, getEyePosition 90.0% (now swapped as tank_ra1, 0x430cc4); now 98.2, 97.8, 98.0.
- tank_p1.cpp head: lists 0x430330 and the slot-46 thunk as not written; 0x430330 has a draft in tank_ua1.cpp (97.4%), 0x42dafc one in tank_vj1.cpp (66.1%).
- tables/match_status.csv shows Tank::~Tank 0x42ee70 as unstarted at 100 while it is SAME-SHAPE and without any swaps line or blocker.
- The text scan (open_functions) marks 0x42df24, 0x42e37c, 0x432e54, 0x432cd8 and others as draft by address mentions in comments; 0x42df24, 0x42e37c, 0x432e54 have no body.

## Not covered
- Why 0x42ee70 is not swapped (no preflight run; no record found).
- 0x430a44, 0x430ad0, 0x430b30 (HudManager labels): content not examined.
- Strict figures for the two unwritten static-init functions 0x432ae0/0x432af0: no body exists.
