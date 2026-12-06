# funcdiff / try_func repair, 2026-12-06 (builder: funcdiff)
Files: scripts/funcdiff_next.py, scripts/try_func_next.py (copies; originals untouched), gate scripts/probes/funcdiff_next_gate.py.
Gate command: `SS_WORK=work/t191/funcdiff .venv/bin/python -I scripts/probes/funcdiff_next_gate.py` (about 5 min; `--quick` = 300 EXACT rows, no draft sweep). Result: GATE PASSED. Two rounds used (round 2: `loop*` normalised, gate criterion for EXACT rows already not identical in the old tool).

## Gate figures (full run)
- (a) 2,000 EXACT rows: 1,998 identical; 2 not identical, both ALREADY not identical under the old tool (p_funcs GFXShadeHazeChanged 86.2/86.2; simExplosion onSimLightQuery 99.6 -> 99.1: data after the code decoded as code, the new `db 0x0` row shifts it by 0.5). 0 regressions. 327 DIFF rows: 312 same, 15 moved (10 ret N tail = defect 1, 5 padding row = defect 5), 0 other; some moved down (e.g. NullNet NULLTransport::send 88.9 -> 88.5, simStarField setVisibility 15.1 -> 14.8): the old numbers had one false row.
- (b) all pass (list in the gate output). (c) --json on 50 EXACT rows: 37 equal apart from added keys, 13 differ through the ret N tail or the padding row, 0 other. (d) time 200 calls alternating: old 15.5 s, new 15.8 s (+1.9%). (f) --batch: 40 rows equal to single calls, 1.0 s against 3.1 s (parallel, 4 at a time), bad line = error object.
- (e) tables/draft_classes.csv: 379 of 380 rows compared (1 without symbol), 106 change strict/-s/-S (list below; typical change 0.1-1.5 points, largest 0x49045c +1.4/+1.4/+1.6, 0x478eb0 +1.4, 0x4692b0 -1.8, 0x512348 -1.0 strict).

## Defects
1. `ret N`: cause funcdiff.py (padding strip: `while cb[n-1] in (0xCC,0x90,0x00)`) takes the 00 of c2 NN 00. Retail size 244 (calibrate.retail_sizes) = 241 real bytes + 3 nops; funcdiff showed 241 only because the retail 00 at index 240 was kept by the rule "00 under a compiled fixup byte" (the compiled side has a fixup at offset 240: luck). Fix: `_keep_ret` on both sides (c2 preceded by pop/leave, followed by 00; retail reads the byte after its end when the table size was cut). tbarCallback 98.4 -> 100.0 at -S (compiled 271 B against 241 B: that is defect 2, real: near jumps). Also changes MissionEditor onCommand (old 4615/1105 insns, new 4616/1104).
2. Size cases, traced: MissionEditor onCommand and SimPlanet load are BYTE-EQUAL in work/m4 (4,616 = 4,616 B; 1,298 = 1,298 B). The tu_report.csv sizes (4,585 / 1,060 compiled) belong to the work/cov/all objects (a different, DIFF source version, 43.6% / 23.4%); the gate's (99.6 -> 100.0) rows used the work/m4 objects. Nothing hidden. GuiPhoneList removeEntry 0x4e6cf4 (recon/program/code/simGuiPhoneList.cpp): same 76 instructions, 208 B against 200 B: 2 jumps near here, short in retail at +0x1e +0x2e. tbarCallback: 271 against 241 B the same kind. New: "identical after normalisation" only when bytes (fixups masked; branches by length and opcode) are equal; else `same instructions, bytes differ (NOT identical): compiled N B, retail M B (+d B): ...`; --json: aligned_identical, byte_diffs, size_delta, notes. try_func_next: word SAME-INSTRUCTIONS, exit 4. Readers to teach (not edited): scripts/twin_verify.py (`startswith('SAME-SHAPE')`; the new word counts as not confirmed, which is right), twin_jobs.py/small_jobs.py brief texts, the verdict column of recon/twins/results.csv (second_tier.py, make_brief.py, twin_runs.py, twin_classify.py, twin_leftovers.py read 'SAME-SHAPE'), swap_preflight(.py/_next) and cpp_permuter.py (parse 'identical after normalisation'/similarity: a byte-different row now shows as not identical), draft_classes.py (its `(bad) db 0xc2` workaround is dead code now, harmless), scripts reading try_func exit codes (0 same, 2 DIFF, 3 lenient, 4 new).
3. BrokenPipe: `signal(SIGPIPE, SIG_DFL)`; old shows the traceback, new none (gate b4; also try_func_next).
4. selfrel_pass: `selfrel pass: not run (OSError: ...)` / `(more than one _TEXT segment)`; the capstone disp/imm classification `except` is counted: `fixup kind: N fixup(s) not classified`. Both in --json "notes". Shown by the gate with a stubbed obj_externs.
5. polyBSPClip intersect: after `ret 4` come 8 zero bytes then a separate stub (`66 ba 05 00 e8 rel32 c3`, mov dx,5 / call Vector ctor / ret, no public symbol of its own so it is inside intersect's range). An odd zero left over was decoded as `00 66 ba` (add [esi-0x46], ah), eating the 66 prefix and the call opcode. Fix: after ret/jmp a zero run is padding; a zero followed by non-zero is a `db 0x0` row. It now decodes in step, `call` row; selfrel_pass not needed for it. Side effect: `loope`/`loop*` data decodes are normalised like jumps (ts_shapeInst AdvancePositionNoTransition would have read 99.1).
6. --batch FILE [-s|-S]: done; parallel processes (no start-up saving: draft_classes' 1 s per function is mostly the compile).

## Still left out
Branch targets and rel32 call values are not compared (normalised to L); no byte line at -s/-S; --json runs no selfrel_pass; code data after a function is decoded as code (p_funcs, simExplosion keep their pre-existing differences); the new byte check masks every fixup/reloc.

## Findings
- tables/tu_report.csv rows for MissionEditor onCommand and SimPlanet load describe the work/cov/all objects, not work/m4 (the swapped ones): the row says 4,585 B compiled, the swapped function is 4,616 B. Show: `funcdiff.py work/m4/MissionEditor.obj onCommand 0x69dbfc 4615`.
- tables/blockers.csv removeEntry 0x4e6cf4 "208 vs 200 B": cause is 2 near jumps (+0x1e, +0x2e), see above.
- tu_report EXACT rows p_funcs GFXShadeHazeChanged and simExplosion onSimLightQuery do not read identical in funcdiff (data decoded as code), already before.
## Friction
- funcdiff is one top-level script with sys.exit, so a batch cannot reuse a process. - A DIFF compare against a retail range that runs into the next function (simStarField setVisibility 17 vs 160 B) gives meaningless percentages in tu_report.

## draft_classes.csv rows that change (addr name strict/-s/-S old -> new)
0x4692b0 Vehicle::sub_4692b0 strict/-s/-S [81.8, 81.8, 100.0] -> [80.0, 80.0, 100.0]
0x5125d8 HudMapView::getHelpTag strict/-s/-S [94.9, 94.9, 100.0] -> [94.8, 94.8, 100.0]
0x5112b4 drawAllIcons (GUESS 0.2) strict/-s/-S [89.2, 89.2, 100.0] -> [89.0, 89.0, 100.0]
0x4ef76c vehicleLab_isLoaded strict/-s/-S [77.8, 77.8, 100.0] -> [77.5, 77.5, 100.0]
0x440234  strict/-s/-S [88.0, 88.0, 98.3] -> [88.1, 88.1, 98.3]
0x5173ec HudMtrRadar::drawBlips strict/-s/-S [76.3, 90.4, 97.6] -> [76.2, 90.3, 97.6]
0x50e0c8 HudMapView::maskAt strict/-s/-S [96.8, 96.8, 96.8] -> [96.7, 96.7, 96.7]
0x51a884 HudMtrShields::drawLabels strict/-s/-S [81.6, 83.8, 98.3] -> [81.4, 83.6, 98.3]
0x4bd2a4 sideClear strict/-s/-S [78.9, 80.2, 99.4] -> [78.9, 80.1, 99.4]
0x45aabc ActionCoordinator::getFade strict/-s/-S [96.7, 96.7, 96.7] -> [97.1, 97.1, 97.1]
0x512348 HudMapView::selectById strict/-s/-S [73.7, 73.7, 87.7] -> [72.7, 72.7, 87.3]
0x540634 SPMainDelegate::onDialogPush strict/-s/-S [64.7, 64.7, 94.5] -> [66.0, 66.0, 96.0]
0x48d238 FlyAngular::step strict/-s/-S [66.1, 98.5, 98.5] -> [66.2, 98.5, 98.5]
0x4d6980 GuiProfilePack::onRenderCell strict/-s/-S [82.2, 97.5, 98.3] -> [82.1, 97.5, 98.3]
0x477d44 Vehicle::initComponentState strict/-s/-S [95.4, 95.4, 97.7] -> [95.3, 95.3, 97.7]
0x40b8b0 SimCameraEasyEvent::unpack strict/-s/-S [92.9, 92.9, 95.5] -> [92.8, 92.8, 95.5]
0x43337c Tank::sub_43337c strict/-s/-S [79.1, 91.2, 97.9] -> [79.3, 91.3, 97.9]
0x42b700 Navigator::sub_42b700 strict/-s/-S [78.3, 97.3, 99.3] -> [78.5, 97.5, 99.5]
0x44b750 Projectile::probeSphere strict/-s/-S [93.6, 93.6, 96.4] -> [93.9, 93.9, 96.6]
0x524008 HudMtrIntDamage::onRender strict/-s/-S [88.0, 88.0, 96.0] -> [87.9, 87.9, 96.0]
0x49045c PosCode::sub_49045c strict/-s/-S [57.1, 57.1, 93.1] -> [58.5, 58.5, 94.7]
0x518650 drawTicks strict/-s/-S [57.0, 99.0, 99.0] -> [57.1, 99.1, 99.1]
0x48cbf8 SimCameraFly::onSimActionEvent strict/-s/-S [66.4, 67.3, 90.0] -> [66.7, 67.6, 90.1]
0x6298ac TextureCache::flushTexture strict/-s/-S [78.0, 81.5, 98.5] -> [77.9, 81.5, 98.5]
0x478eb0 Vehicle::placeAtNavigator strict/-s/-S [69.5, 82.3, 85.1] -> [70.9, 83.7, 86.5]
0x42dafc tankHullContact strict/-s/-S [66.1, 83.5, 97.0] -> [66.6, 83.9, 97.4]
0x50bb84 HudMeterCheckBox::onRender strict/-s/-S [92.5, 92.5, 95.1] -> [92.4, 92.4, 95.0]
0x43f4f4  strict/-s/-S [93.4, 93.4, 95.2] -> [93.6, 93.6, 95.4]
0x48868c ESNavMarker::onSimRenderQueryImage strict/-s/-S [69.3, 91.8, 96.5] -> [69.5, 92.0, 96.7]
0x4dfc38 GuiTitleWin::renderSmall strict/-s/-S [81.0, 80.2, 92.0] -> [80.9, 80.0, 91.9]
0x432328 Tank::setMode strict/-s/-S [81.8, 83.2, 93.7] -> [81.9, 83.3, 93.8]
0x4f8f0c GuiFancyList::findColumnHit strict/-s/-S [42.4, 42.4, 93.4] -> [42.0, 42.0, 93.3]
0x4738f4 Vehicle::sub_4738f4 strict/-s/-S [90.0, 90.0, 93.9] -> [89.9, 89.9, 93.9]
0x50fcdc labelPlace (GUESS 0.2) strict/-s/-S [13.7, 16.6, 93.1] -> [13.1, 16.0, 93.1]
0x4df568 GuiTickerControl::renderFrame strict/-s/-S [67.1, 91.3, 94.4] -> [67.0, 91.2, 94.4]
0x45bf88 DustManager::onSimRenderQueryImage strict/-s/-S [57.9, 73.9, 92.3] -> [58.6, 74.7, 93.1]
0x441d04 Flyer::readPacketControlled strict/-s/-S [75.3, 87.8, 96.2] -> [75.4, 87.9, 96.2]
0x4e83ac GuiCompList::buildComponentList strict/-s/-S [87.7, 87.7, 92.3] -> [87.6, 87.6, 92.2]
0x44b5b8 Projectile::onHit strict/-s/-S [72.7, 89.2, 89.9] -> [72.9, 89.3, 90.0]
0x4db52c GuiYNButton::renderYes strict/-s/-S [86.3, 93.8, 95.9] -> [86.2, 93.8, 95.9]
0x47d2c8 Vehicle::aiSetMountInputs strict/-s/-S [93.9, 94.3, 96.5] -> [94.1, 94.6, 96.7]
0x5171d0 HudMtrRadar::drawBlip strict/-s/-S [81.9, 87.7, 89.5] -> [81.8, 87.6, 89.4]
0x42ff44 Tank::processEvent case 0x40b strict/-s/-S [86.2, 87.0, 92.4] -> [87.1, 87.9, 93.2]
0x4095c8 SimCameraEasy::onSimCameraQuery strict/-s/-S [51.3, 70.5, 87.6] -> [51.5, 70.6, 87.6]
0x4c4b74 GuiIRCListBox::onRender strict/-s/-S [75.0, 88.0, 94.0] -> [74.9, 87.9, 94.0]
0x5169a8 HudMtrRadar::drawArc strict/-s/-S [62.2, 74.3, 87.2] -> [63.1, 75.2, 87.9]
0x4f91e0 GuiFancyList::onRender strict/-s/-S [67.5, 86.9, 93.7] -> [67.4, 86.8, 93.7]
0x4386e4 Flyer::onSimRenderQueryImage strict/-s/-S [81.7, 92.7, 95.4] -> [81.8, 92.7, 95.5]
0x66c950 CSDelegate::processLists strict/-s/-S [83.2, 88.6, 95.7] -> [83.4, 88.7, 95.8]
0x4f0184 calculateVehicleStats strict/-s/-S [86.6, 90.2, 96.0] -> [86.8, 90.4, 96.2]
0x427fb8 sub_427fb8 strict/-s/-S [45.1, 88.5, 93.4] -> [45.3, 88.6, 93.6]
0x470218 Vehicle::getMountPosition strict/-s/-S [47.7, 64.6, 88.7] -> [48.1, 64.9, 88.5]
0x5166b0 HudMtrRadar::drawRing strict/-s/-S [69.9, 84.5, 89.5] -> [70.2, 84.7, 89.7]
0x463b08 ESDamage::build strict/-s/-S [60.3, 67.2, 85.8] -> [60.1, 67.1, 85.7]
0x5063a4 findMatchingOption strict/-s/-S [43.6, 44.4, 77.4] -> [43.2, 44.0, 77.2]
0x50dce8 HudMapView::updateHover strict/-s/-S [75.5, 85.1, 91.7] -> [75.4, 85.1, 91.7]
0x496f88 WeaponArray::command strict/-s/-S [75.5, 75.5, 85.9] -> [76.2, 76.2, 86.5]
0x4647e4 ESDamage::computeStates strict/-s/-S [34.2, 41.0, 67.5] -> [34.9, 41.7, 67.2]
0x462b94 Damage::applyHit strict/-s/-S [42.4, 57.9, 83.1] -> [42.1, 57.6, 83.0]
0x44eee0 Projectile::scoreTarget strict/-s/-S [43.1, 78.7, 82.8] -> [43.0, 78.5, 82.0]
0x4d8410 GuiButton::renderPlain strict/-s/-S [63.3, 78.1, 89.6] -> [63.1, 78.1, 89.6]
0x508104 GuiEncyList::onRender strict/-s/-S [51.0, 72.0, 85.6] -> [50.8, 71.9, 85.6]
0x462954 Damage::repair strict/-s/-S [57.1, 56.6, 79.5] -> [56.9, 56.4, 79.4]
0x4098cc SimCameraEasy::tickMode0 strict/-s/-S [80.4, 86.6, 90.3] -> [80.5, 86.6, 90.3]
0x4e2800 GuiTextEdit::onRender strict/-s/-S [54.7, 68.3, 83.2] -> [54.5, 68.2, 83.2]
0x5162ac HudMtrRadar::drawSweep strict/-s/-S [79.3, 80.5, 86.6] -> [79.4, 80.7, 86.8]
0x486c18 Navigation::build strict/-s/-S [68.1, 86.0, 90.8] -> [68.2, 86.0, 90.8]
0x4f953c GuiFancyList::renderColumn strict/-s/-S [32.1, 61.1, 81.7] -> [31.8, 60.9, 81.6]
0x491d64 ESBeam::sub_491d64 strict/-s/-S [67.7, 87.0, 75.3] -> [67.9, 87.1, 75.4]
0x4fc83c GuiFireChainController::onRender strict/-s/-S [43.0, 63.1, 84.7] -> [42.8, 62.9, 84.7]
0x41ab38 DummyScopeObject::buildScopeAndCameraInf strict/-s/-S [40.2, 61.3, 83.1] -> [39.8, 60.9, 82.7]
0x4421d4 Flyer::setVehicleType strict/-s/-S [54.5, 69.2, 80.7] -> [54.8, 69.4, 80.6]
0x45ff3c ESCSDelegate::gotMasterServer strict/-s/-S [29.3, 30.4, 40.8] -> [29.5, 30.5, 41.1]
0x4e0824 GuiPreviewWin::onRender strict/-s/-S [60.9, 77.1, 89.0] -> [60.8, 77.1, 89.0]
0x451100 StaticShape::setupHulk strict/-s/-S [28.9, 30.7, 38.6] -> [28.1, 29.8, 37.7]
0x45d5c8 ESCSDelegate::onConnectionAccepted strict/-s/-S [59.4, 86.4, 91.0] -> [59.3, 86.4, 91.0]
0x481388 Vehicle::read strict/-s/-S [35.1, 52.6, 86.0] -> [35.0, 52.5, 85.9]
0x487df0 placeAtDropPoint strict/-s/-S [45.1, 65.7, 69.9] -> [45.8, 66.4, 70.0]
0x4e5dfc GuiServerList::onRenderCell strict/-s/-S [80.1, 83.2, 88.7] -> [80.3, 83.4, 88.9]
0x51c474 HudMtrAimReticle::drawMarkers strict/-s/-S [43.1, 69.1, 81.4] -> [43.7, 69.5, 81.8]
0x4dfd7c GuiTitleWin::renderLarge strict/-s/-S [40.2, 54.5, 80.3] -> [40.0, 54.4, 80.3]
0x51137c drawIcon (GUESS 0.2) strict/-s/-S [43.8, 49.4, 57.9] -> [43.5, 49.2, 57.6]
0x44c720 sub_44c720 strict/-s/-S [12.0, 13.1, 14.2] -> [11.9, 13.0, 14.1]
0x4d78d0 GuiButton::renderStyle7 strict/-s/-S [47.2, 62.5, 79.4] -> [47.1, 62.4, 79.4]
0x4dc488 GuiComboPopUp::onRender strict/-s/-S [51.0, 59.4, 69.7] -> [50.8, 59.3, 69.6]
0x460180 ESCSDelegate::banKick strict/-s/-S [38.2, 38.2, 51.8] -> [38.9, 38.9, 52.5]
0x48536c Navigation::expandCell strict/-s/-S [60.8, 73.4, 86.3] -> [60.9, 73.5, 86.4]
0x432790 Tank::sub_432790 strict/-s/-S [16.4, 22.9, 30.0] -> [16.4, 22.8, 29.9]
0x527250 HudMtrCommand::onRender strict/-s/-S [47.1, 58.7, 76.6] -> [47.0, 58.6, 76.5]
0x51e8b0 HudMtrAimReticle::targetBox strict/-s/-S [23.7, 70.6, 78.2] -> [23.9, 70.7, 78.4]
0x4ad2ec Vehicle::OrderRetreat::update strict/-s/-S [49.4, 53.7, 63.6] -> [49.2, 53.6, 63.4]
0x46eed0 Vehicle::getUpdatePriority strict/-s/-S [10.9, 10.9, 14.3] -> [10.8, 10.8, 14.2]
0x406504 sub_406504 (record camera state) strict/-s/-S [26.4, 37.5, 56.4] -> [26.4, 37.4, 56.3]
0x4d7e4c GuiButton::renderDefault strict/-s/-S [54.4, 66.7, 75.3] -> [54.3, 66.6, 75.3]
0x463d68 ESDamage::setHealthColor strict/-s/-S [36.6, 36.6, 43.5] -> [37.2, 37.2, 44.0]
0x51b85c HudMtrAimReticle::drawLead strict/-s/-S [53.5, 74.7, 82.8] -> [53.7, 74.9, 83.0]
0x515d70 HudMtrRadar::makeWedge strict/-s/-S [15.9, 21.7, 20.6] -> [15.4, 21.3, 20.2]
0x40565c SimCameraOrbit::update strict/-s/-S [45.1, 67.7, 74.3] -> [45.2, 67.8, 74.5]
0x431064 Tank::sub_431064 strict/-s/-S [9.7, 30.6, 31.1] -> [10.2, 31.0, 31.5]
0x51fea8 HudMtrWeapDisplay::onRender strict/-s/-S [48.0, 72.4, 83.8] -> [48.1, 72.5, 83.9]
0x487380 Navigation::makeNoise strict/-s/-S [19.0, 40.7, 57.7] -> [18.9, 40.5, 57.5]
0x51ca50 HudMtrAimReticle::drawContacts strict/-s/-S [33.1, 53.7, 63.5] -> [33.2, 53.8, 63.6]
0x4a9c2c HercPlugin::parseOrder strict/-s/-S [47.3, 74.0, 88.9] -> [47.2, 74.0, 88.9]
0x47fd5c Vehicle::unpackUpdate strict/-s/-S [30.6, 39.3, 48.4] -> [30.5, 39.2, 48.3]
0x4a5268 HercPlugin::consoleCallback strict/-s/-S [37.1, 67.2, 85.1] -> [37.2, 67.2, 85.2]
0x51d428 HudMtrAimReticle::drawNavPoint strict/-s/-S [21.6, 38.5, 41.0] -> [21.8, 38.6, 41.1]
