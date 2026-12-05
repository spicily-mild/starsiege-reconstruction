# Survey shape_cam, 2026-12-05 (174th session): StaticShape, SimCameraEasy, SimCameraOrbit, Damage

Windows: 0x45082c-0x4576e4, 0x4089ac-0x40b5d0, 0x404988-0x4070d0, 0x4625e8-0x464958. 60 functions.
Measured with try_func.py (strict, then -S) on the draft file named in the row; every figure below is that measurement
unless the note says FROM RECORD. Nothing was written or changed. The status table says `unstarted` for all 60.

## Summary
- Never written (no body in any file): 0x40a51c and 0x40a9c0 (Easy tick modes, 3,408 B, named in the header only) and the
  communal/data tail of StaticShape 0x457580-0x4576e4 (about 348 B of template instances, not code to write).
- Drafts stuck on register or ordering choices: most of the rest. The biggest single items: StaticShape::unpackUpdate 4,124 B
  at strict 99.0 (record said 80.5: stale), SimCameraOrbit::update 2,712 B at 45.1, spawnExplosion 2,044 B at 63.6.
- Exact (strict SAME-SHAPE) but outside the relink: Easy ctor/dtor/unloadSae/processEvent/tickMode5 (C30 vtable, mid-dword
  literal, type descriptor in the file end block), Orbit dtor/onAdd/onSimActionEvent/orbitMatrix (vtable, trap 18 communals,
  mid-dword literal), Damage ctor/addPart x2/dump (communals, stand-in rename), SSRenderImage ctor (second tier).
- Damage/ESDamage: the main draft is old; bf_damage/wg_damage text drafts under recon/program/tools_bf_damage hold better
  spellings that never reached esDamage_p2.cpp (not measured here).

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x45082c | 120 | StaticShape::initNode | draft_diff | 65.9 | 90.2 | staticShape_p1.cpp | at stop rule per class_runs (sshape1); next to swapped q1/q3 runs |
| 0x450d9c | 544 | StaticShape::shapeFlagsChanged | draft_diff | 96.0 | 99.7 | staticShape_p1.cpp | slot 56; stop rule (sshape1) |
| 0x451100 | 324 | StaticShape::setupHulk | draft_diff | 96.3 | 98.2 | staticShape_p1.cpp | owns literal hulk0 mid-dword (patched in place), so cannot be a part |
| 0x451244 | 224 | StaticShape::animationParamsChanged | draft_diff | 90.5 | 93.2 | staticShape_p1.cpp | slot 63; W-007 Thread stand-in (resolved) |
| 0x451324 | 132 | StaticShape::playingAnimationsChanged | draft_diff | 61.5 | 85.7 | staticShape_p1.cpp | slot 64 |
| 0x451448 | 228 | StaticShape::onTargeteurChangedEvent | draft_diff | 86.4 | 96.6 | staticShape_p1.cpp | class_runs says 97.7 permuter; strict now 86.4 |
| 0x451aa8 | 2044 | StaticShape::spawnExplosion | draft_diff | 63.6 | 92.0 | staticShape_sx1.cpp | best draft sx1 (sx_static report: 63.6/92.0, re-measured); the p1 spawnDebrisBurst body is 4.7 (older); owns literal debris0 |
| 0x454200 | 64 | SSRenderImage::SSRenderImage | draft_same_shape | 100 | - | staticShape_p2.cpp | second_tier row; exact but vtables emitted (C30), not a part |
| 0x4553b0 | 4124 | StaticShape::unpackUpdate | draft_diff | 99.0 | 99.7 | staticShape_p3.cpp | record (blockers 11, class_runs) says -S 80.5: stale, now 99.0 strict; largest swap left in the file; own the 4124 B |
| 0x4563cc | 1756 | StaticShape::read | draft_diff | 84.6 | 89.9 | staticShape_p3.cpp | persist read; also owns a literal (class_runs) |
| 0x457518 | 88 | StaticShape::t static init (+ssRandom) | draft_same_shape | 100 | - | staticShape_q2.cpp | FROM RECORD (we_static): exact, preflight FAIL 11 of 176 B of _DATA differ at 0x6ba204; compiler-emitted from q2, no strict figure here |
| 0x457570 | 16 | StaticShape::t destructor | draft_same_shape | 100 | - | staticShape_q2.cpp | FROM RECORD, same file and blocker as 0x457518 |
| 0x457580 | 16 | AnimSlot constructor (guess) | unwritten | - | - |  | communal template instance emitted by the file's own code; no source written (p3 head) (from record) |
| 0x457590 | 48 | Vector<TargetEntry> destructor | unwritten | - | - |  | communal, no source written (from record) |
| 0x4575c0 | 28 | Vector<TargetEntry> constructor | unwritten | - | - |  | communal, no source written (from record) |
| 0x4575dc | 152 | Vector<TargetEntry>::resize | unwritten | - | - |  | communal, no source written (from record) |
| 0x457674 | 112 | StaticShape type descriptors | not_code | - | - | staticShape_p3.cpp | 112 B of data in the code segment (p3 head, end block) (from record) |
| 0x4089ac | 1792 | SimCameraEasy::SimCameraEasy | draft_same_shape | 100 | - | simCameraEasy.cpp | C30: emits vtable 0x6b54c8; wd_cameasy: not swappable alone |
| 0x4090ac | 76 | SimCameraEasy::~SimCameraEasy | draft_same_shape | 100 | - | simCameraEasy.cpp | same C30 reason (wb_cameasy) |
| 0x4090f8 | 212 | SimCameraEasy::loadSae | draft_diff | 92.2 | - | simCameraEasy.cpp | -S printed ? (parse); strict 92.2; owns literal camera.sae ending off a dword |
| 0x4091cc | 84 | SimCameraEasy::unloadSae | draft_same_shape | 100 | - | simCameraEasy.cpp | camera.sae literal mid-dword: cannot be a part without processEvent |
| 0x409220 | 528 | SimCameraEasy::processEvent | draft_same_shape | 100 | - | simCameraEasy.cpp | dynamic_cast to TSControl whose type descriptor sits at 0x40ba50 in the file end block |
| 0x4095c8 | 664 | SimCameraEasy::onSimCameraQuery | draft_diff | 51.3 | 87.6 | simCameraEasy.cpp | one round (head comment) |
| 0x4098cc | 1248 | SimCameraEasy::tickMode0 | draft_diff | 80.4 | 90.3 | simCameraEasy_zt0.cpp | frame 0x100 vs 0xac (temporaries), 2 rounds |
| 0x409dac | 216 | sub_409dac (record camera state) | draft_diff | 97.9 | 97.9 | simCameraEasy.cpp | not in a part; orbit sibling 0x406504 |
| 0x40a1f8 | 796 | SimCameraEasy::tickMode4 | draft_diff | 27.8 | 83.3 | simCameraEasy.cpp | frame 0x94 vs 0x8c, q at esp+0x20 (wb_cameasy); record said 65, now 27.8 |
| 0x40a514 | 8 | SimCameraEasy::tickMode5 | draft_same_shape | 100 | - | simCameraEasy_p7.cpp | 6-byte tail to tickMode4 0x40a1f8; no recorded reason for no swap line: likely its target is unswapped (inference) |
| 0x40a51c | 1188 | SimCameraEasy::tickMode23 (header name) | unwritten | - | - |  | declared in simCameraEasy_p.h, no body; fresh (from record) |
| 0x40a9c0 | 2220 | SimCameraEasy::tickMode1 (header name) | unwritten | - | - |  | declared in simCameraEasy_p.h, no body; fresh; float heavy (Ghidra shows x87 locals) (from record) |
| 0x404988 | 88 | SimCameraOrbit::~SimCameraOrbit | draft_same_shape | 100 | - | simCameraOrbit_um1.cpp | parked: dtor emits the vtable, data +192 B at 0x6b5088 |
| 0x4049e0 | 736 | SimCameraOrbit::drawHud | draft_diff | 98.4 | - | tools_wf_orbit/drawHud_J.txt | FROM RECORD (wf_orbit): text draft, not a recon .cpp; no strict run made |
| 0x404dec | 484 | SimCameraOrbit::processEvent | draft_diff | 97.0 | 98.3 | simCameraOrbit.cpp | restoreTarget 0x404cc0 swapped waits on it (blockers) |
| 0x404fd0 | 192 | SimCameraOrbit::onAdd | draft_same_shape | 100 | - | simCameraOrbit_p9.cpp | parked p9: Vehicle cast lays out 456 B communals before 0x404dec (trap 18) |
| 0x405174 | 608 | SimCameraOrbit::onSimActionEvent | draft_same_shape | 100 | - | simCameraOrbit_p9.cpp | same p9 park; owns literals maxDist, %s |
| 0x40565c | 2712 | SimCameraOrbit::update | draft_diff | 45.1 | 74.3 | simCameraOrbit_vl2.cpp | 1996 B vs 2712; bool dt*dt<eps form, SimCollisionInfo layout (blockers 105) |
| 0x4060f4 | 972 | OrbitCam::orbitMatrix | draft_same_shape | 100 | - | simCameraOrbit_vl1.cpp | exact; literal lockOrbit 0x6b50a9 mid-dword, must join update |
| 0x406504 | 808 | sub_406504 (record camera state) | draft_diff | 26.4 | 56.4 | simCameraOrbit.cpp | record says 40.1 for a text variant; 1108 B vs 808 |
| 0x40682c | 516 | sub_40682c (read camera state) | draft_diff | 97.3 | 100 | simCameraOrbit_q3.cpp | REGISTERS-ONLY; classes says functional but NO row in tables/functional.csv |
| 0x406a6c | 392 | SimCameraOrbit::groundHeight | draft_diff | 92.0 | 96.9 | tools_wf_orbit/groundHeight_gh2.txt | FROM RECORD (wf_orbit): text draft, not a recon .cpp |
| 0x406bf4 | 204 | SimCameraOrbit::loadSae | draft_diff | 91.9 | 95.9 | simCameraOrbit.cpp | 4 spellings tried (wf_orbit) |
| 0x406cc0 | 628 | vehicleAttachCamera | draft_diff | 82.1 | 97.0 | simCameraOrbit.cpp | called by Tank/Herc/Flyer files by this name; loop test form (wf_orbit) |
| 0x406f38 | 408 | SimCameraOrbit::nextTarget | draft_diff | 90.8 | 90.8 | simCameraOrbit.cpp | wf_orbit text variant 99.3 (nextTarget_r6a.txt) is better than the file |
| 0x4625e8 | 876 | Damage::damage | draft_diff | 63.2 | 74.2 | esDamage_p2.cpp | bf_damage: improved spellings reach 99.7 (dead jmp) in recon/program/tools_bf_damage text, not in the file |
| 0x462954 | 504 | Damage::repair | draft_diff | 57.1 | 79.5 | esDamage_p2.cpp | bf_damage: 61.9 with spellings; stop rule |
| 0x462b94 | 496 | Damage::applyHit | draft_diff | 42.4 | 83.1 | esDamage_p2.cpp | retail spills 8 slots (bf_damage) |
| 0x462d84 | 192 | Damage::findPart | draft_diff | 59.2 | 84.2 | esDamage_p2.cpp | bf_damage 74.2 with spellings; stop rule |
| 0x462f60 | 112 | Damage::Damage | draft_same_shape | 100 | - | esDamage_rk2.cpp | parked: lays out 400 B of communals (find_pins esDamage_rk2) |
| 0x462fd0 | 216 | Damage::~Damage | draft_diff | 72.7 | 87.3 | esDamage_p2.cpp | inline Vector/Component deletion code larger in ours (head: 382 B vs 216) |
| 0x4630a8 | 188 | firstNodeMaterial | draft_diff | 73.2 | 84.5 | esDamage_p2.cpp | rk1 declares it; no exact version found |
| 0x463164 | 764 | Damage::removePart | draft_diff | 34.2 | 76.0 | esDamage_p2.cpp | not worked past first draft (bf_damage) |
| 0x463460 | 216 | Damage::addPart(Component*) | draft_same_shape | 100 | - | esDamage_rk1.cpp | parked: Weapon_p5 calls it as stand-in hudAdd; rename there first |
| 0x463538 | 272 | Damage::addPart(id,...) | draft_same_shape | 100 | - | esDamage_rk1.cpp | same rk1 part as 0x463460 |
| 0x463648 | 276 | Damage::dump | draft_same_shape | 100 | - | esDamage_rk1.cpp | same rk1 part; data 80 B at 0x6c5a60; data +36 B before 0 (swaps note) |
| 0x46375c | 424 | Damage::dumpContains | draft_diff | 86.2 | 87.4 | esDamage_p2.cpp | body exact to ret in own file (91.7); out-of-line inlines Link ctor 0x4638d4, DamageBytes 0x4638dc/0x463904 cannot be placed after it |
| 0x463904 | 28 | DamageBytes::DamageBytes(int) | draft_diff | 18.7 | 24.0 | esDamage_p2.cpp | out-of-line inline; emitted only after its first use |
| 0x463b08 | 500 | ESDamage::build | draft_diff | 60.3 | 85.8 | esDamage_p2.cpp | PartDef pointer stack local vs register; 3 spellings no change |
| 0x463d68 | 820 | ESDamage::setHealthColor | draft_diff | 36.6 | 43.5 | esDamage_p2.cpp | fld/fdiv order of primary-link float expression |
| 0x4642ac | 1060 | ESDamage::unpackUpdate | draft_diff | 49.4 | 61.3 | esDamage_p2.cpp | bf_damage: 73.3 with spellings, frame -0x28; 1/30 not 1/31 in file |
| 0x4647e4 | 328 | ESDamage::computeStates | draft_diff | 34.2 | 67.5 | esDamage_p2.cpp | retail shared result tail |
| 0x46492c | 44 | static constructor of Damage/ESDamage file | draft_diff | 12.5 | 12.5 | esDamage_p2.cpp | startup entry covering both classes (startup_anchors); needs the whole file |

## Next units (largest first)
1. StaticShape unpackUpdate 0x4553b0 + read 0x4563cc (5,880 B), spelling_round: unpackUpdate is strict 99.0 and read 84.6; no header or model needed, the 4,124 B function is the largest swap left in the file.
2. SimCameraOrbit update 0x40565c + orbitMatrix 0x4060f4 (3,684 B), whole_only: orbitMatrix is exact but its literal lockOrbit is mid-dword and must join update, which is at 45.1; needs update exact first (SimCollisionInfo layout, bool compare form).
3. SimCameraEasy tickMode1 0x40a9c0 + tickMode23 0x40a51c (3,408 B), fresh_write: names declared, no body, never worked; floating-point heavy, tickMode4/tickMode0 frame trouble (temporaries) is the known risk.
4. Easy exact group 0x4089ac, 0x4090ac, 0x4091cc, 0x409220, 0x40a514 (2,488 B), toolchain: exact; blocked by C30 (vtable emitted from ctor/dtor), the camera.sae literal ending off a dword, and the type descriptor 0x40ba50 in the file end block; needs the end block of the file (wf_tagged says SimCameraEasyEvent needs DECLARE_PERSISTENT) as one whole file.
5. StaticShape spawnExplosion 0x451aa8 (2,044 B), spelling_round: sx1 draft strict 63.6 / -S 92.0, size 2016 vs 2040 B; owns literal debris0.
Not in the five: Orbit exact parked group (884 B, trap 18 / vtable, toolchain), Damage exact parked (ctor 112 + rk1 764 B: rename hudAdd stand-in in Weapon_p5 first, communals), Damage DIFF set (about 6,000 B, take the tools_bf_damage spellings into the file first).

## Stale records
- blockers.csv row 11 and class_runs row 11 (sshape3): unpackUpdate -S 80.5%, read -S 88%; measured strict 99.0 / 84.6 (-S 99.7 / 89.9).
- class_runs rows 9, 10 (sshape1/2): "6 at the stop rule ... onTargeteurChangedEvent 97.7 permuter": strict now 86.4.
- esDamage_p2.cpp head STATUS (22-11-2026) figures (damage 71, repair 79.5, applyHit 80.8, findPart 84.2) are -S figures; strict now 63.2/57.1/42.4/59.2.
- we_orbit report lists nextTarget 99.3 and sub_406504 40.1: those are text variants outside the file; the .cpp measures 90.8 and 26.4.
- simCameraOrbit_q3 head and we_orbit call sub_40682c `functional`: tables/functional.csv has no row for 0x40682c.
- simCameraEasy.cpp head: "processEvent not swapped, draft"; it is strict SAME-SHAPE (blocked by the type descriptor, not by the body). wa_cameasy "draft 65%" for tickMode4: now 27.8.
- open_functions.py state column: it showed `blocker`/`second_tier` for 0x4553b0 etc.; they are drafts. Unswapped-looking addresses (0x4508a4 etc.) are in swapped partial files; only the 60 functions above are really unstarted.

## Not covered
- 0x457518/0x457570: not run (compiler-emitted static init in staticShape_q2; no symbol to compare), figures from we_static.
- 0x4049e0 drawHud and 0x406a6c groundHeight: only text drafts under recon/program/tools_wf_orbit, not compiled here.
- esDamage_p2.new.cpp and the tools_bf_damage text were not measured (p2.cpp only); the Damage DIFF rows may be better there.
- sx1/p3/q2 variants of other StaticShape functions were not compared; no twin search (Tank/Flyer/Herc) done for the unwritten Easy tick modes.
- 0x40a514 reason for no swap line is inferred, not recorded.
