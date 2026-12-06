| survey | functions | bytes | unwritten | draft_diff | draft_same_shape | not_code | not_checked | draft_broken | functional |
|---|---|---|---|---|---|---|---|---|---|
| g10 | 17 | 18040 | 3996 B (2) | 11424 B (11) | 2212 B (3) | 408 B (1) |  |  |  |
| g04 | 14 | 17533 | 2020 B (2) | 14513 B (10) |  | 296 B (1) |  | 704 B (1) |  |
| g06 | 16 | 17324 | 4904 B (1) | 11104 B (12) | 1316 B (3) |  |  |  |  |
| g05 | 23 | 17040 | 2244 B (1) | 11248 B (15) | 3548 B (7) |  |  |  |  |
| g03 | 16 | 16772 | 7268 B (4) | 8548 B (10) | 956 B (2) |  |  |  |  |
| g09 | 21 | 16364 | 5904 B (7) | 8808 B (10) | 1652 B (4) |  |  |  |  |
| g01 | 26 | 15340 | 2532 B (4) | 4696 B (7) |  | 8112 B (15) |  |  |  |
| g08 | 24 | 15032 | 4012 B (4) | 7608 B (13) | 1940 B (5) |  |  | 740 B (1) | 732 B (1) |
| g02 | 23 | 14408 | 2968 B (7) | 3828 B (4) | 1644 B (4) | 5968 B (8) |  |  |  |
| g07 | 24 | 14348 |  | 12252 B (20) | 2096 B (4) |  |  |  |  |
| all | 204 | 162201 | 35848 B (32) | 94029 B (112) | 15364 B (32) | 14784 B (25) |  | 1444 B (2) | 732 B (1) |

| survey | kind | bytes | what | addresses | needs | why |
|---|---|---|---|---|---|---|
| g10 | backport | 3696 | TS material second render set (fnRenderFace routines, 0x60d364-0x60e1d4) | 0x60d364 |  | only first draft in the list; Tribes ts_matRender.cpp has merged matrender routines, retail has a second set after the first (already swapped) |
| g06 | fresh_write | 4904 | GuiShapeView::onRender (slot 30) | 0x4ebd6c |  | the only function of g06 with no body; unlocks the class ctor (exact, second tier) and the whole file |
| g03 | fresh_write | 3684 | Footprints::addQuad (guess), outline in esNavMarkerFp.cpp:207 | 0x489c84 |  | never written, Starsiege-only, no Tribes file |
| g03 | fresh_write | 3584 | VehicleRenderImage render plus two ground probes | 0x4820a8 0x482b68 0x482e10 |  | three never-written functions, one private header |
| g08 | fresh_write | 3300 | HudDlgPrefPopUp: onAdd 0x528acc (940 B) and slot 65 0x529014 (1400 B) were never written. The ctor, onKeyDown and onMessage are drafts in the same group. | 0x528acc 0x529014 |  | The two big bodies have no draft. The dlgchat report lists the stand-ins needed. Fresh: the class is not in Tribes, the forks or the June 1999 build. |
| g09 | fresh_write | 2888 | ChatPlugin::consoleCallback | 0x54e1d4 |  | never written, class stub only; no Tribes counterpart |
| g05 | fresh_write | 2244 | GuiPilotSummaryCtrl big function | 0x4d9cd0 |  | never written, no Tribes relative |
| g08 | fresh_write | 1280 | HudButton::onRender 0x50a5b4 (1280 B, surface vtable calls). | 0x50a5b4 |  | Never worked: the wa_hudbutton run ran out of time. The neighbouring parts are swapped and there is no HudButton header. |
| g08 | fresh_write | 840 | MainMenuDelegate: loadInputConfig 0x53afb4 (392 B) is unwritten, and preRender is stuck at 95.0%. | 0x53afb4 |  | loadInputConfig has no draft anywhere; only the declaration exists. The key-map code pattern is in optionsDelegate.cpp. |
| g02 | fresh_write | 696 | Turret::Turret constructor (both status-table parts) | 0x442ac4 0x442c10 |  | unwritten, layout already in turret_p.h; Tribes ctor is for a different Turret |
| g02 | header_first | 3232 | ActionCoordinator big handler and cameras plus 3 same-shape functions | 0x459be8 0x45a8e8 0x45aabc |  | PlayerManager.h needs VehicleCreateRequestEvent inline ctor; same-shape functions wait for whole file |
| g09 | header_first | 3016 | 0x54cbf0-0x54de90 sensor/timer helpers (6 functions) | 0x54cbf0 0x54d06c 0x54d448 0x54d6d0 0x54d938 0x54de90 |  | never written; label RecordingController is wrong (not_class_runs.csv: out-of-line inline/template code from Vehicle/Turret/HUD); needs Sensor members in sensor.h |
| g04 | header_first | 1776 | DropPod constructor (fresh) and getRenderImage (stop rule) | 0x4ad994 0x4ae2e8 |  | 0x4ad994 never written; needs a DropPod constructor declaration in the private header; getRenderImage is at 78.9 -S, two rounds done |
| g05 | header_first | 1636 | IRC list boxes: onRightMouseUp exact, onRender, GuiTextList dtor | 0x4c4b74 0x4c53c8 0x4c5768 |  | 0x4c53c8 same-shape; dtor needs virtual dtor declared in shared guiTextEdit_p.h |
| g07 | header_first | 952 | HudManager: setMode (99.4%) and show (95.7%, registers only) | 0x509690 0x5098ac | a bool parameter for hudSlot64 in simGuiHud.h and a check of the inline SimEvent constructor of simEv.h | the head comment says the headers decide: HudBaseCtrl::hudSlot64 takes a bool in retail and simGuiHud.h declares none; the inline SimEvent ctor expands differently |
| g08 | header_first | 740 | OptionsDelegate::loadVideoDevices: the draft does not compile because optionsDelegate.cpp line 738 uses clearServers, which GuiTextList lacks. | 0x5399a4 |  | One fix to the header or the call makes the file compile again. The function itself was 95.0% under -S (record). |
| g04 | model_first | 1252 | Herc float slot-1 handler 0x4a1624 | 0x4a1624 |  | never written; blocked by a turn-rate inline and by the blocked callee 0x49feb0 |
| g01 | model_first | 1176 | DummyScopeObject::buildScopeAndCameraInfo 0x41ab38 | 0x41ab38 |  | Strict 40.2, -S 83.1: retail keeps this and camInfo in stack slots, which needs a model of the source form. |
| g08 | park | 3684 | HudMtrTimer+HudMtrCommand: all six functions are written, and the ctor and hudSlot76 are SAME-SHAPE. onRender at 47.1% (stop rule) keeps the whole file out of the relink. | 0x526e00 0x526fc8 0x527250 0x527894 0x527b28 0x527c7c |  | At its stop rule, no new idea. The ctor emits the vtable and the hudSlot76 literals are mid-dword, so none can be swapped alone. |
| g03 | park | 1664 | ShieldState::hit and tick, REGISTERS-ONLY, need functional rows | 0x4658a4 0x465e34 |  | two rounds done, 97.1/97.5 strict, -S identical |
| g10 | park | 1476 | CSDelegate::processLists | 0x66c950 |  | stop rule, 2 rounds plus permuter |
| g07 | park | 1376 | GuiFireChainController: setVehicle 79.2/98.4, onRender 43.0/84.7 | 0x4fc5fc 0x4fc83c |  | class_runs records the stop rule (2 rounds) for both |
| g02 | park | 596 | DustManager::onSimRenderQueryImage | 0x45bf88 |  | at stop rule, strict 57.9, -S 92.3 |
| g05 | park | 520 | GuiCanvas drawFrame | 0x4bf000 |  | stop rule, 94.2 strict, 98.4 lenient, nothing waits on it |
| g01 | park | 420 | communal function 0x402fdc | 0x402fdc |  | Real code in the communal area with no source home; it can only be written with its owner TU. |
| g04 | park | 264 | WeaponArray::fireGroup | 0x49557c |  | at its stop rule (c137_fgrp, two rounds); registers open, 84.3 -S |
| g10 | spelling_round | 4632 | ChatScheduler/ChatDispatcher drafts | 0x558b9c 0x558f2c 0x55822c |  | playQueued, sub_558f2c, printChat have lenient 85-95%; rest at stop rule; no Tribes file |
| g09 | spelling_round | 4616 | InputConfigDelegate showPage, layoutOptionButtons, activatePage | 0x54899c 0x549628 0x549850 |  | three drafts at 77.3/64.5/73.4 strict, -S 96.9/89.8/85.1; showPage never worked |
| g05 | spelling_round | 4252 | GuiButton ctor + 3 render styles | 0x4d6fb8 0x4d78d0 0x4d7e4c 0x4d8410 |  | largest; 47-63% strict, 75-91% lenient; wa_guibutton did not work them |
| g06 | spelling_round | 3732 | GuiServerList onAdd + onRenderCell |  |  | drafts at 73.4 and 80.1 strict, already at a stop rule; low yield |
| g04 | spelling_round | 2752 | ESBeam three drafts (sub_491d64, hit explosion, unpackUpdate) | 0x491d64 0x492f58 0x493d28 |  | 0x492f58 is at 98.4, 0x491d64 at 75.3 -S, p9 only needs its BeamTarget/BeamVictim compile error fixed (it was 96.9 -S) |
| g06 | spelling_round | 2736 | GuiTickerControl/GuiTitleWin renderFrame, renderSmall, renderLarge, onWake |  |  | onWake 99.4; others 40-81 strict |
| g07 | spelling_round | 2424 | GuiMisBriefController: buildLists spelling round (68.1% strict, 90.3% -S); startBriefing is SAME-SHAPE and goes in with the whole file | 0x4fd294 0x4fda7c |  | drafts exist; buildLists has the largest single gap in the list, startBriefing needs placement of the whole file only |
| g04 | spelling_round | 2272 | ESShapeInstance four drafts (loadSkin, dumpNode+dumpShape, position helper, sideClear) | 0x4bc330 0x4bcbac 0x4bd0d0 0x4bd2a4 |  | dumpShape -S 100.0, sideClear -S 99.4, loadSkin -S 91.8, sub_4bd0d0 -S 93.8; dumpShape may qualify as functional |
| g09 | spelling_round | 2212 | SPMainDelegate tallyPilotVehicles, onNewContentControl, onDialogPush | 0x53feb4 0x5400a0 0x540634 |  | drafts 42.4/93.8/64.7 strict, -S 85.4/97.9/94.5 |
| g07 | spelling_round | 2200 | GuiEncyEntry and GuiScanxEntry drawFrame (89.7% strict each) plus GuiEncyList::onRender (51.0/85.6): one shared spelling round | 0x500bdc 0x501814 0x508104 |  | the two drawFrame bodies share one shape, so one finding can move both; the onRender of EncyList is the same family |
| g07 | spelling_round | 2064 | GuiActionList: deleteSelected 98.0, pairNodes 57.9/97.9, findBindings 90.5, findMatchingOption 43.6/77.4 | 0x505960 0x505d30 0x506094 0x5063a4 |  | four drafts in one class file with no spelling round yet; the neighbours guiActionList_p1..p4 are swapped |
| g05 | spelling_round | 1960 | GuiYNButton renderYes/renderNo | 0x4db52c 0x4db8ec |  | 86/79 strict, 95/94 lenient, blocker stack slot |
| g06 | spelling_round | 1848 | GuiPreviewWin::onRender |  |  | 60.9 strict, 89.0 lenient |
| g01 | spelling_round | 1456 | SimCameraOrbit constructor 0x40454c and onSimCameraOrbitEvent 0x4070d0 | 0x40454c 0x4070d0 |  | Both drafts exist (80.7 and 98.4 lenient); no first draft remains. |
| g10 | spelling_round | 1240 | TextureCache flushTexture | 0x6298ac |  | 78% strict, 98.5% lenient; other two at stop rule |
| g08 | spelling_round | 1168 | ProfileDelegate::onMessage: 87.8% strict, 98.0% under -S, compiled 1179 B against retail 1165 B. | 0x530598 |  | The draft is within reach of variants. Its ctor 0x5302d4 waits for it. |
| g08 | spelling_round | 1080 | HudBitmapCtrl loadBitmaps, HudMeterCheckBox onRender and HudPalModCtrl setPalMode: three register-only drafts. | 0x50b39c 0x50bb84 0x50be7c |  | Each has had several rounds. A swarm would gain little: the stop rule is near. |
| g03 | spelling_round | 1012 | ESNavMarker::onSimRenderQueryImage register allocation | 0x48868c |  | 69.3 strict, 96.5 -S |
| g07 | spelling_round | 960 | GuiActiveArray: onKeyDown 78.0/99.6, scrollTo 82.8/89.7 | 0x4f677c 0x4f6a20 |  | both functions have bodies in the whole draft and no round of spellings so far; neither is cut into a part |
| g03 | spelling_round | 880 | PosCode sub_49045c and sub_49061c | 0x49045c 0x49061c |  | 57.1 and 73.8 strict, -S 93.1 and 91.8 |
| g04 | spelling_round | 805 | Vehicle::OrderRetreat::update | 0x4ad2ec |  | 49.4 strict / 63.6 -S, 103 B too large; low value |
| g05 | spelling_round | 732 | GuiProfilePack::onRenderCell | 0x4d6980 |  | 98.3 lenient, extra frame slot |
| g01 | spelling_round | 708 | SimCameraEasy onEasyEvent 0x40b5d0 and SimCameraEasyEvent::unpack 0x40b8b0 | 0x40b5d0 0x40b8b0 |  | 99.2 and 95.5 lenient; drafts exist. |
| g07 | spelling_round | 688 | GuiTextWrap::onRender 688 B (81.0/97.8): register choice | 0x4ff944 |  | the one DIFF function of its file; the other parts of the file are exact |
| g01 | spelling_round | 636 | ArmorState::sub_40d570 | 0x40d570 |  | Strict 70.5, -S 92.1, register allocation. The blockers row is stale. |
| g09 | spelling_round | 288 | SmkCinDelegate onNewContentControl | 0x5470bc |  | 96.7 strict, -S 98.9; loop end load order |
| g05 | swap_ready | 3760 | Combo group: place p9 (same-shape), 0x4dc8fc, spelling round on 0x4dc488 | 0x4dc090 0x4dc488 0x4dc8fc 0x4dcb1c 0x4dd05c 0x4dd1d8 |  | 5 of 6 same-shape or near; p9 parked on a relink size trap |
| g08 | swap_ready | 2940 | JoinDelegate: preRender (x7) and onNewContentControl (ro2) are SAME-SHAPE, and pollMaster is REGISTERS-ONLY. The blocker is data placement (unaligned literals, x5 data overlap), not code. | 0x536758 0x536870 0x536ad0 0x537194 0x537324 |  | No fresh draft is needed. The exact parts need placement work through swap_preflight, and onMessage 96.1% and checkSelected 89.7% are leftovers. |
| g10 | swap_ready | 1608 | Glide Emit functions as functional rows | 0x627664 0x627b80 |  | REGISTERS-ONLY now, blockers row stale |
| g05 | swap_ready | 1416 | IRC server list and text edit: dtor, onAdd same-shape; addServer, onKeyDown near | 0x4c2e64 0x4c2fac 0x4c32a8 0x4c3b28 |  | two same-shape bodies unplaced |
| g04 | whole_only | 8116 | HercPlugin::parseOrder whole function | 0x4a9c2c |  | draft hercPlugin2.cpp is 47.3 strict / 88.9 -S and 100 B too large; counts only when the whole 8 KB function is exact |
| g03 | whole_only | 5948 | SimCameraFly: exact x1/x3 unswappable (data overlap), update/FlyAngular::step drafts | 0x48b694 0x48bea4 0x48c3bc 0x48ca0c 0x48cbf8 0x48cf60 0x48d238 |  | no never-written function; x1 and x3 exact but blocked by _DATA/vtable overlap with x2 |
| g10 | whole_only | 3072 | drawCube frame difference | 0x65e618 |  | same 695 insns, retail frame larger by 0x74; 16 flags and second oracle tried |
| g07 | whole_only | 2212 | GuiChatController and GuiChatRecieve: onWake and sendChat are SAME-SHAPE; addMessage is REGISTERS-ONLY; onClientAdded is 59.2/87.8 | 0x4f5584 0x4f59f0 0x4f5c28 0x4f5fec | a pin for the literals and the helper 0x4f58cc | swaps.txt says literals and the helper 0x4f58cc lie in the object; the placement trap has to be solved before the exact ones count |
| g01 | whole_only | 1680 | PlayerManager file tail: static initializer 0x422974 and terminator 0x422edc | 0x422974 0x422edc |  | Compiler-generated from the 20 TaggedClass statics; it counts only when the whole PlayerManager file is exact. |
| g09 | whole_only | 1204 | Snowfall processArguments + renderSnow | 0x54b7c8 0x54bf24 |  | 98.9 and 99.8; need the whole file (literal in p3 end data); renderSnow at stop rule |
| g09 | whole_only | 1164 | RecPlayerDelegate file (3 SAME-SHAPE functions) | 0x53ea88 0x53ec98 0x53edc4 |  | all exact but literals/statics mid-dword; counts only with the whole file 0x53ea50-0x53f1f8 (hole of 1,960 B, no swapped file) |
| g09 | whole_only | 976 | datRegistry_newObject plus readObjectData | 0x551b74 0x550f8c |  | newObject SAME-SHAPE in unswapped datRegistry.cpp; readObjectData at stop rule (register choice) |
| g02 | whole_only | 968 | StaticShape::StaticShape (emits vtable) | 0x44ff7c |  | vtable C30 means it counts only with the whole file |
| g06 | whole_only | 960 | GuiPhoneList onAdd and addEntry |  |  | exact but placed only via the whole class; removeEntry 0x4e6cf4 is the blocker |
| g01 | whole_only | 720 | ESMain setupServerManager 0x402004 | 0x402004 |  | -S 99.6 (register); in the whole-file blocker esMain.cpp with start 0x4019c4. |
| g02 | whole_only | 272 | closeNetVolume with csDelegate whole file | 0x460fa8 |  | exact but literals not contiguous; needs static ctor 0x4610b8 |
