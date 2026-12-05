# Survey herc 2026-12-05 (Herc class:Herc rows of 0x49a8f4-0x4a4730, and Turret 0x442d7c-0x4474e8)

Measured with try_func strict, then -S on DIFF (objects in work/sv_herc/tf). Window 1: 21 class:Herc rows, 10,308 B. Window 2: 44 rows, 13,924 B.
Records read: class_runs.csv, blockers.csv, swaps.txt, reports we_herc/wf_herc/hercleft/we_turret/wd_turret/turret_2026-11-24, head comments of herc_p1, herc_p2, turret_*.cpp.
The text scan of open_functions.py is wrong for most rows: "draft" and "named" there are mostly a header declaration or a comment mention, not a body.

## Functions
| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x442d7c | 164 | Turret::~Turret | unwritten |  |  |  | 164 B destructor; never attempted (wd_turret); fresh |
| 0x442e20 | 200 | Turret::fnResolve | draft_same_shape | 100 |  | program/code/turret_q2.cpp | exact but not in relink: shared string pool 0x6b98b8-0x6b9946 starts mid-dword; only a merged part 0x442e20-0x4435dc works and needs findDef exact and 0x4431b0 written (we_turret) |
| 0x443020 | 52 | Turret::findDef | draft_diff | 61.9 | 76.2 | program/code/turret_x3.cpp | strict 61.9, -S 76.2; records: permuter best 69.4 -S; retail indexes with shl/add per iteration (same trap as Herc::findDef); blocks the merged part |
| 0x4431b0 | 680 | Turret::sub_4431b0 | unwritten |  |  |  | 680 B, NOT WORKED: needs about 10 stand-ins (Vector grow 0x423338, Timer-like 0x55dd84); loop like Tank::initShapeNodes; its literals head0/coll0 sit in the shared pool |
| 0x44347c | 148 | Turret::onAdd | draft_same_shape | 100 |  | program/code/turret_q1.cpp | exact but not in relink: shared string pool 0x6b98b8-0x6b9946 starts mid-dword; only a merged part 0x442e20-0x4435dc works and needs findDef exact and 0x4431b0 written (we_turret) |
| 0x443510 | 204 | Turret::onRemove | draft_same_shape | 100 |  | program/code/turret_q1.cpp | exact but not in relink: shared string pool 0x6b98b8-0x6b9946 starts mid-dword; only a merged part 0x442e20-0x4435dc works and needs findDef exact and 0x4431b0 written (we_turret) |
| 0x443694 | 20 | Turret::onEvent419 | draft_same_shape | 100 |  | program/code/turret_x5.cpp | exact but not in relink: owns Turret global 0x6b9848 (first of two owned globals read at 0x444c88); data placement |
| 0x443778 | 156 | Turret::onSimMessageEvent | unwritten |  |  |  | 156 B; only declared in headers; touches string data at 0x6b9946/0x6b995a so left out of parts (turret report) |
| 0x443814 | 528 | Turret::onSimDamageEvent | unwritten |  |  |  | 528 B; only declared in headers; never attempted |
| 0x443bb4 | 132 |  | unwritten |  |  |  | 132 B; only declared in headers (turret_q.h); never attempted |
| 0x443cc8 | 536 | Turret::read | draft_diff | 96.2 | 98.9 | program/code/turret_z1.cpp | strict 96.2, -S 98.9; Persistent read of StaticShape + fields |
| 0x443ee0 | 544 | Turret::write | draft_diff | 87.5 | 97.5 | program/code/turret_z1.cpp | strict 87.5, -S 97.5 |
| 0x444100 | 600 | Turret::inspectRead | unwritten |  |  |  | 600 B; only a head comment in turret_z1.cpp names it, no body |
| 0x444358 | 480 | Turret::inspectWrite | unwritten |  |  |  | 480 B; never attempted |
| 0x444538 | 748 | Turret::packUpdate | unwritten |  |  |  | 748 B; never attempted; Herc/Tank packUpdate drafts are the model |
| 0x444824 | 1108 | Turret::unpackUpdate | unwritten |  |  |  | 1108 B; never attempted |
| 0x444dd8 | 1484 | Turret::tick | unwritten |  |  |  | 1484 B; only turret_p2a (0x444da4-0x444dd8, swapped) neighbours it; never attempted |
| 0x4453d8 | 168 |  | unwritten |  |  |  | 168 B; add to the Vector<void*> at +0x1004 (twin of swapped 0x4453a4 EditControl_g::selectionContains); fresh |
| 0x445480 | 352 |  | unwritten |  |  |  | 352 B; only declared in headers; never attempted |
| 0x4455e0 | 896 |  | unwritten |  |  |  | 896 B; aim all weapons; never attempted |
| 0x445a58 | 468 |  | unwritten |  |  |  | 468 B; average aim point partner of swapped 0x445960; never attempted |
| 0x445c9c | 812 |  | unwritten |  |  |  | 812 B; mount effect; never attempted |
| 0x445fc8 | 536 | Turret::loadFireAI | unwritten |  |  |  | 536 B; Bayes-net fire AI loader; never attempted; string/table data |
| 0x4461e0 | 400 |  | unwritten |  |  |  | 400 B; sub_4461e0 declared in turret_q.h; never attempted |
| 0x4465e4 | 172 | Turret::updateCooldownOk | draft_diff | 56.7 | 91.7 | program/code/turret_x1.cpp | strict 56.7, -S 91.7; retail keeps loop counter in ecx, weapon in edx |
| 0x446a50 | 52 | turretOrderNameToId | unwritten |  |  |  | 52 B; maps an order name using table 0x6b984c; no body in recon |
| 0x446a84 | 524 | HercPlugin::parseTurretOrder | unwritten |  |  |  | 524 B; only an extern declaration in hercPlugin_p3.cpp; no body |
| 0x446dcc | 272 |  | unwritten |  |  |  | 272 B; target visibility (SimCollisionInfo); never attempted |
| 0x446ee4 | 224 | Turret::addOwnerId | unwritten |  |  |  | 224 B; declared in turret_p.h only |
| 0x446ff8 | 120 | Turret::removeOwnerId | unwritten |  |  |  | 120 B; declared in turret_p.h only |
| 0x447070 | 88 |  | unwritten |  |  |  | 88 B; calls AbstractTaggedClass ctor/linkTag: TaggedClass<Turret> constructor |
| 0x4470c8 | 32 |  | unwritten |  |  |  | 32 B; calls ~AbstractTaggedClass: TaggedClass<Turret> destructor |
| 0x4470e8 | 72 |  | unwritten |  |  |  | 72 B; vector helper (turret report: helpers 0x446fc4-0x447260) |
| 0x447130 | 48 |  | unwritten |  |  |  | 48 B; vector helper |
| 0x447160 | 28 |  | unwritten |  |  |  | 28 B; vector helper |
| 0x44717c | 152 |  | unwritten |  |  |  | 152 B; vector helper |
| 0x447214 | 48 |  | unwritten |  |  |  | 48 B; vector helper |
| 0x447244 | 28 |  | unwritten |  |  |  | 28 B; vector helper |
| 0x447260 | 152 |  | unwritten |  |  |  | 152 B; vector helper |
| 0x4472f8 | 136 | Turret type descriptor | not_code |  |  | program/code/simGuiHudBase_vc1.cpp | typeid descriptor of Turret (vc1 comment: retail pushes the Turret descriptor 0x4472f8) |
| 0x447380 | 196 | StaticShape type descriptor | not_code |  |  | program/code/fearPlugin_cc.cpp | typeid descriptor of StaticShape (fearPlugin_cc comment, hercPlugin_p3) |
| 0x447444 | 104 |  | not_code |  |  |  | 104 B; 0x4472f8-0x447444 are type descriptors per turret report; descriptor emitted by compiler with typeid users |
| 0x4474ac | 32 |  | unwritten |  |  |  | 32 B; communal tail (not_class_runs.csv 0x4474e8 onward starts next); fresh tiny |
| 0x4474cc | 28 | Persistent::TaggedClass<Turret> dump/AbstractClass_vfunc_1 | unwritten |  |  |  | 28 B; prints "%8d %s\n" (tagged class dump); template instance |
| 0x49b5ec | 392 | Herc::initialize | draft_same_shape | 100 |  | program/code/herc_p1.cpp | exact but not in relink: owns the file's literals (data 0x6c7aa4-0x6c7ac8 occurs only with the whole Herc head file); blockers.csv herc_p1 row |
| 0x49b884 | 380 | Herc::inspectRead | draft_diff | 55.9 | 90.3 | program/code/herc_p1.cpp | strict 55.9, -S 90.3; records say 90% (that is the -S figure); stop rule in head comment |
| 0x49bae0 | 816 | Herc::onSimActionEvent | draft_diff | 98.1 | 100.0 | program/code/herc_qb.cpp | REGISTERS-ONLY, strict 98.1; permuter run by sx_herc; Tank twin tank_p1.cpp 0x42ff44 |
| 0x49be28 | 800 | Herc::onSimRenderQueryImage | draft_diff | 91.3 | 94.5 | program/code/herc_sx1.cpp | x87 + spline float body; no Tank twin written; sx_herc round, 1 draft |
| 0x49c2e0 | 240 | Herc::loadSoundAnimEvents | draft_diff | 96.5 | 98.8 | program/code/herc_p1.cpp | strict 96.5, -S 98.8 (record 98.8 is the lenient figure); owns the file literal "Herc.sae" so whole-file only; ours keeps manager in a register in the tail |
| 0x49c3ec | 16 | hercDefs static ctor | not_checked |  |  | program/code/herc_p1.cpp | global Vector<VehicleDef*> hercDefs defined; static init is not emitted as a function in the object, so no per-function check; stop rule in herc_p1 head |
| 0x49c3fc | 16 | hercDefs static dtor | not_checked |  |  | program/code/herc_p1.cpp | record: retail passes edx=0, bcc passes 2 (known DIFF); not emitted as a separate symbol, not measured |
| 0x49c40c | 88 | Herc type descriptor | not_code |  |  |  | RTTI type descriptor of Herc (herc_p1 head comment: file-end block); emitted only with the whole file |
| 0x49c464 | 8 |  | unwritten |  |  |  | 8 B; not in herc_p.h inline list; file-end block of the Herc head file; fresh (tiny) |
| 0x49c46c | 8 | Herc::vfunc61 | not_checked |  |  | include/herc_p.h | inline virtual in the header (returns 6); an inline is not emitted as a symbol by the object, so it is only checkable in the whole-file link |
| 0x49c474 | 8 | Herc::vfunc63 | not_checked |  |  | include/herc_p.h | inline virtual in the header (returns &unkD04); an inline is not emitted as a symbol by the object, so it is only checkable in the whole-file link |
| 0x49c47c | 20 | Herc::vfunc65 | not_checked |  |  | include/herc_p.h | inline virtual in the header (returns mode==0); an inline is not emitted as a symbol by the object, so it is only checkable in the whole-file link |
| 0x49c490 | 44 | Herc::vfunc68 | not_checked |  |  | include/herc_p.h | inline virtual in the header (empty); an inline is not emitted as a symbol by the object, so it is only checkable in the whole-file link |
| 0x4a1c24 | 3004 | Herc::initFromDefinition | unwritten |  |  |  | 3004 B, never written (we_herc, wf_herc: not reached); reads definition fields shared with Tank/Flyer (definition_reads_retail.csv); lead: Tank/Flyer twin by sources.py |
| 0x4a27e0 | 428 | Herc::setMode | draft_diff | 89.5 | 95.5 | program/code/herc_qd.cpp | Tank twin 0x432328 in tank_p2.cpp; strict 89.5, -S 95.5 |
| 0x4a298c | 508 | Herc::sub_4a298c (friction) | draft_diff | 98.9 | 98.9 | program/code/herc_p2.cpp | Tank twin 0x432790; 98.9 both strict and -S (not a register/slot difference); stop rule reached |
| 0x4a2d4c | 16 | hercDamageLists static ctor | unwritten |  |  |  | 16 B; static init of global Vector<int> 0x7208e0 (initial size 5) defined in herc_p2.cpp, no comparable symbol (wf_herc) |
| 0x4a2d5c | 16 | hercDamageLists static dtor | not_checked |  |  | program/code/herc_p2.cpp | global defined in herc_p2.cpp; static dtor not emitted as a separate symbol, not measured |
| 0x4a33c0 | 128 | Herc::initShapeNodes | draft_diff | 82.4 | 100.0 | program/code/herc_p2.cpp | REGISTERS-ONLY, strict 82.4 (records say 86%); file B literals end mid-dword; blockers.csv row herc_p2 |
| 0x4a3920 | 764 | Herc::packUpdate | draft_diff | 97.4 | 99.3 | program/code/herc_p2.cpp | strict 97.4, -S 99.3; Tank twin 0x435b7c; one wf_herc round |
| 0x4a3c1c | 2608 | Herc::unpackUpdate | unwritten |  |  |  | 2608 B, never written (not reached by we_herc, wf_herc, hercleft); Tank twin of unpackUpdate and the packUpdate draft are the lead |

## Byte split (unstarted bytes of the two windows, 24,232 B)
- Never written (ordinary class-run work): Herc 5,628 B (initFromDefinition 3,004, unpackUpdate 2,608, two 8/16 B bits); Turret 11,612 B (unwritten rows).
- Draft stuck at a DIFF: Herc about 4,420 B (inspectRead, onSimActionEvent, onSimRenderQueryImage, loadSoundAnimEvents, setMode, sub_4a298c, initShapeNodes, packUpdate); Turret 1,304 B (findDef, read, write, updateCooldownOk).
- Exact (SAME-SHAPE) but not in the relink: Herc initialize 392 (whole Herc head file only: literals); Turret fnResolve 200, onAdd 148, onRemove 204 (shared string pool mid-dword, merged part needs findDef and 0x4431b0), onEvent419 20 (owned global).
- Not code: 49c40c, 4472f8, 447380, 447444 (type descriptors), 436 B in window 2 plus 88 in window 1.

## Next units
1. Turret middle (0x443778-0x4461e0, 11 functions, 5,932 B): fresh_write; nothing written; several touch the string/table data of the pool, so write a merged part or whole file; Tribes turret.cpp is a different class (GameBase), only a structural hint.
2. Herc initFromDefinition 0x4a1c24 + unpackUpdate 0x4a3c1c (5,612 B): fresh_write; Tank/Flyer twins exist (definition_reads_retail.csv columns hercBase/TankBase/FlyerBase; Tank unpackUpdate beside the Tank packUpdate twin 0x435b7c).
3. Turret inspectRead/inspectWrite/packUpdate/unpackUpdate (2,936 B): fresh_write; models are the Herc/Tank pack drafts.
4. Herc spelling rounds (2,884 B: onSimActionEvent regs-only 98.1, sub_4a298c 98.9, packUpdate 97.4, setMode 89.5, loadSoundAnimEvents 96.5, initShapeNodes regs-only 82.4): spelling_round; most already at their stop rule, so pick the register-only ones first.
5. Turret merged part 0x442e20-0x4435dc (1,284 B incl. 0x4431b0 680 unwritten and findDef 52 at 61.9): fresh_write of 0x4431b0 plus a findDef spelling, then swap_ready for fnResolve/onAdd/onRemove (552 B already exact).
Not listed: Turret read/write/updateCooldownOk spelling (about 1,250 B), Herc head whole-file (initialize + loadSoundAnimEvents, 632 B, whole_only).

## Stale records
- herc_p1 head comment / blockers.csv: inspectRead "90%" and loadSoundAnimEvents "98.8%" are -S figures; strict is 55.9 and 96.5.
- blockers.csv herc_p2 row: initShapeNodes "86%": strict 82.4, REGISTERS-ONLY under -S.
- class_runs.csv row "Herc files between A and the tail" says untouched: still true for 0x49c4c4-0x4a1bfc (other surveyor); not in this item.
- class_runs we_herc row lists initFromDefinition and unpackUpdate as left: true, still unwritten.
- turret_x1.cpp head says 91.7% -S: strict is 56.7.
- turret_x3 findDef record 69.4% -S: current file measures 76.2 -S, 61.9 strict.
- Records say processArguments blocks the merged Turret part: 0x443054 is now swapped (turret_q4), only findDef and 0x4431b0 remain.

## Not covered
- Static ctor/dtor 0x49c3ec, 0x49c3fc, 0x4a2d5c and inline virtuals 0x49c46c-0x49c490 are not emitted as symbols by the objects: not_checked.
- The 0x4470e8-0x447260 vector helpers and 0x4474ac were not looked at individually.
