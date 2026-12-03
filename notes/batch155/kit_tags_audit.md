# Evidence-tag audit, kit BORLAND_CODEGEN_QUIRKS.md vs docs/BORLAND_QUIRKS.md (2026-12-03)

| id | kit tag (before -> after) | source evidence | verdict |
|---|---|---|---|
| C1 | all files -> [many] (every swapped file) | every swapped file; `tu_report.py` places by contiguity | FIXED tag: "all files" -> [many] (source: every swapped file); dword padding stated in MATCHING_METHOD, kept |
| C2 | [1] | `ts_camera` getTOS (PROGRESS_LOG) | ok |
| C3 | several -> [1] | PROGRESS_LOG | FIXED tag: "several" -> [1] (source cites only PROGRESS_LOG; the log shows one function, ts_camera testVisibility) |
| C4 | all assert strings | trap 10; `calibrate.compile_at` | ok |
| C5 | 7 fn -> [7 fn] | trap 15; `ts_camera` (6 functions), `ts_CelAnimMesh::validateFace` | format only: bracketed [7 fn] (6 ts_camera + validateFace) |
| C6 | method | `ts_camera`, `itrinstance` (getTOW spelling) | ok |
| C7 | 2 fn -> [2 fn] | PROGRESS_LOG "1999 differences" | format only: [2 fn] (m_qsort, convertClassName) |
| C8 | 3 fn -> [3 fn] | simTreeView, simBase 0x580a85, simGuiEditCtrl 0x5bb200 (PROGRESS_LOG B2) | format only: [3 fn] (3 sites) |
| C9 | 5 files -> [5 files] | B2: ts_partInstance, SimPlaceContainer, simdebris, simGuiComboBox, tedwindow | format only: [5 files] |
| C10 | [settled 2026-11-22] probes, 2 compilers | toolPlugin (seventh session), `scripts/try_variants.py`, `scripts/probes/c10_context.py` | ok: settled 2026-11-22 as compiler state, probes + 5.3 compiles |
| C11 | [1] | (in text) | ok |
| C12 | [1] | E1 pilot, tenth session | ok |
| C13 | [1] | E1 pilot | ok |
| C14 | many -> [many] | E1 pilot, retail 0x4212c8 | format only: [many] |
| C15 | [1] | PlayerAddEvent::pack 0x421928 | ok |
| C16 | [1] | PlayerSelectVehicleEvent::post 0x421370 | ok |
| C17 | [1] | 0x41fbd8 `onPlayerReady` (`PlayerManager_wpmh.cpp`), 99.4% -> 100% | ok |
| C18 | [1] | 0x41d9c0 `startTimeLimit` (`PlayerManager_wpmc.cpp`) | ok |
| C19 | [2 fn] | 0x420a18, 0x41fbd8 | ok |
| C20 | [2 fn] | 0x41b9e8 `setMapViewOffset`, `HudMapViewOffsetEvent` | ok |
| C21 | [1] | 0x41ccc0 `chooseTeam` | ok |
| C22 | [1] | 0x41cac8 `missionStart` | ok |
| C23 | [1] | 0x41e00c `processEvent` | ok |
| C24 | [1] | merged `PlayerManager.cpp`, 0x6b7654 | ok |
| C25 | [probe] + [1] | 0x41e00c `processEvent` (squad loop vs PlayerAdd `ev`) | FIXED claim: "top few (at most four) get registers" was not in the source; reworded to the source (ranked, registers by rank, rest on stack even when a register is free) |
| C26 | [1] | 0x635a28 gsdevice | ok |
| C27 | [2 fn] | (in text) | ok |
| C28 | [file] | SaveGame.cpp | ok |
| C29 | [file] | Weapon_p*.cpp | ok |
| C30 | [file] | simGuiHud_p*.cpp | ok |
| C31 | [file] | simGuiHudChat*.cpp | ok |
| C32 | [file], 4+ fn | vehicleOrders*.cpp | ok |
| C33 | [probe] | simVolumetric 0x65e618 0x65fce0 0x6600a0 0x6609a8 0x660cd0 | ok |
| C34 | [1] | 0x495794 Weapon_p1.cpp | ok |
| C35 | [file] | herc_p1*.cpp 0x49aacc-0x49c4c4 | ok |
| C36 | [file] | tank_p1*.cpp 0x42dafc-0x430918 | ok |
| C37 | [file] | tank_p2*.cpp 0x430918-0x432b00 | ok |
| C38 | [file] | tank_p3*.cpp | ok |
| C39 | [file] | tank_p4*.cpp | ok |
| C40 | [file] | herc_p2*.cpp, herc_p1a.cpp | ok |
| C41 | [file] | staticShape_p1*.cpp | ok |
| C42 | [file] | staticShape_p2*.cpp | ok |
| C43 | [file] | staticShape_p3*.cpp | ok |
| C44 | [file] | vehicle_p3*.cpp | ok |
| C45 | [file] | vehicle_p2*.cpp | ok |
| C46 | [file] | vehicle_p2h*.cpp | ok |
| C47 | [file] | vehicle_p1*.cpp | ok |
| C48 | [file] | vehicle_p0*.cpp | ok |
| C49 | [file] | vehicle_m1*.cpp | ok |
| C50 | [file] | vehicle_m2*.cpp | ok |
| C51 | [file] | vehicle_m3*.cpp | ok |
| C52 | [file] | vehicle_m4*.cpp | ok |
| C53 | [file] | vehicle_m5*.cpp | ok |
| C54 | [2 fn] -> [3 fn] (1 exact, 1 to size) |  | FIXED tag: [2 fn] -> [3 fn] (buildSegments, distanceTo exact, nearestGroupMember to size) |
| C55 | [file] | b)` gives retail's hoisted `mov ecx,[eax]; test ecx,ecx` (predictAction, applyAction 0x466178..). | ok |
| C56 | [file] | (in text) | ok |
| C57 | [file] | (in text) | ok |
| C58 | [file] | (in text) | ok |
| C59 | [file] | (in text) | ok |
| C60 | [file] -> [1] | (in text) | FIXED: one function (pointDistance), kit said "functions"; tag [file] -> [1] |
| C61 | [file] | (in text) | ok |
| C62 | [file] -> [1] | (in text) | FIXED tag: [file] -> [1] (only AddPluginObject) |
| C63 | [file] | (in text) | ok |
| C64 | [file] -> [1] | (in text) | FIXED tag: [file] -> [1] (only onKeyDown) |
| C65 | [file] | (in text) | ok |
| C66 | [file] | (in text) | ok |
| C67 | [3 fn] | **GuiScanXList (matcher scanx, 2026-11-23; exact whole file, swapped).** An early-return `if (list.empty()) re | ok: source row is malformed (C67 merged with its "Further example" line); 3 fn = scanx + loadDefaults + checkConflict |
| C68 | [file] | (in text) | ok |
| C69 | [file] | (in text) | ok |
| C70 | [3 fn] | the three functions; `funcdiff -s` first hunk each | ok |
| C71 | [file] | `recon/notes/reports/actcoord_2026-11-23.md` | ok |
| C72 | [file] | recon/notes/reports/guitab_2026-11-23.md | ok |
| C73 | [file] | recon/notes/reports/esmain_2026-11-23.md | ok |
| C74 | [file] | projectile_p*.cpp, turret_p*.cpp | ok |
| C75 | [file] | simGuiHudMtr_p1..p6.cpp, recon/notes/reports/hudmtr_2026-11-25.md | ok |
| C76 | [file] | simGuiHudRadar_p1..p7.cpp, recon/notes/reports/radar_2026-11-25.md | ok |
| C77 | [file] | simGuiHudShields_p1..p5.cpp, recon/notes/reports/shields_2026-11-25.md | ok |
| C78 | [file] | simGuiHudAimRet_p1..p3.cpp, recon/notes/reports/aimret_2026-11-25.md | ok |
| C79 | [1] | simGuiHudAimRet_p5.cpp, recon/notes/reports/aimret_2026-11-25.md | ok |
| C80 | [2 fn] -> [2 files] | recon/program/code/weaponArray_p6.cpp recon/program/code/weaponArray_p9.cpp | FIXED tag: [2 fn] -> [2 files] (two part files, which claim from which not stated) |
| C81 | [1] | recon/include/hudBase_p.h | ok |
| C82 | [1] | recon/program/code/chatScheduler.cpp | ok |
| C83 | [1] | recon/program/code/simGuiChatRecieve_p2.cpp | ok |
| C84 | [many] -> [2 files] (one with 24 dtors) | `recon/program/code/fearGuiIRCActiveFormat.cpp` | FIXED tag: [many] -> [2 files] (fearGuiIRCActiveFormat; persistent.cpp with 24 dtors) |
| C85 | [2 fn] | recon/program/code/guiSlider.cpp recon/program/code/guiSlider_p1.cpp | ok |
| C86 | [1] | recon/include/ircTextEdit_p.h | ok |
| C87 | [2 fn] | recon/program/code/simGuiShapeView.cpp | ok |
| C88 | [file] | recon/program/code/simGuiButton.cpp | ok |
| C89 | [1] | recon/program/code/missionBrief_p2.cpp | ok |
| C90 | [1] | `recon/program/code/guiCanvas.cpp` | ok |
| C91 | [1] | recon/program/code/simGuiMisBriefController.cpp | ok |
| C92 | [1] | recon/program/code/esBeamRenderImage_p18.cpp | ok |
| C93 | [1] | recon/program/code/esBeamRenderImage_p19.cpp | ok |
| C94 | [1] | recon/program/code/ecm_p2.cpp | ok |
| C95 | [1] | recon/program/code/filec40eec8.cpp | ok |
| C96 | [1] | recon/program/code/teamHost_p1.cpp | ok |
| C97 | [1] | recon/program/code/playerPacketStream_p6.cpp | ok |
| C98 | [1] | recon/program/code/vehicle_m5e.cpp, vehicle_m5f.cpp | ok |
| C99 | [1] | recon/program/code/playerPacketStream_p3b.cpp | ok |
| C100 | [1] | recon/program/code/simGuiHudDlgObjectives.cpp | ok |
| C101 | [1] | dustManager_p1b.cpp | ok |
| C102 | [1] | recon/program/code/simGuiFireChainController.cpp | ok |
| C103 | [1] | recon/program/code/simGuiAddrList.cpp | ok |
| C104 | [1] | recon/program/code/simGuiPlayerList.cpp | ok |
| C105 | [open] 2 fn | recon/program/code/simGuiPhoneList.cpp | ok |
| C106 | [1] | recon/program/code/Weapon_p27.cpp | ok |
| C107 | [1] | recon/program/code/guiStatusDisp.cpp | ok |
| C108 | [3 fn] | recon/program/code/simCameraWaypoint_p4.cpp, _p5.cpp (lead, 2026-12-01) | ok |
| C109 | [1] | recon/simgui/code/simGuiHudTitleWin.cpp | ok |
| C110 | [3 fn] | recon/program/code/aiManeuver_p20.cpp, aiManeuver_p15.cpp | ok |
| C111 | [1] | recon/program/code/aiManeuver_p26.cpp, recon/include/aiManeuver_p.h | ok |
| C112 | [1] | recon/program/code/aiManeuver_p36.cpp | ok |
| C113 | [probe] 44 + 33 spellings -> [probe] 44 + 33 spellings; nested chain [2 fn]; one double load [open] | recon/program/tools_aiman5/turnlimit/gen.py, vehdef1/ | FIXED tag: added nested-chain [2 fn] (vehaip2j) and the open double load |
| C114 | [1] | recon/program/code/aiManeuver_p38.cpp | ok |
| C115 | [2 fn] -> [2 files] | recon/program/code/aiManeuver_p40.cpp, recon/program/code/aiManeuver_p41.cpp | FIXED tag: [2 fn] -> [2 files] |
| C116 | [1] | recon/program/code/aiManeuver_p43.cpp | ok |
| C117 | [open] 6 fn | recon/program/code/aiManeuver_p44.cpp, recon/program/code/aiManeuver_p45.cpp, recon/program/code/aiManeuver_p4 | ok: open, p32/p33/p34/p44/p45/p46 |
| C118 | [2 fn] -> [2 files] | recon/program/code/aiManeuver_p47.cpp, recon/program/code/aiManeuver_p48.cpp | FIXED tag: [2 fn] -> [2 files] |
| C119 | [1] | recon/program/code/aiManeuver_p49.cpp | ok |
| C120 | [2 fn]; [open] 2 fn | recon/notes/reports/vehord2_2026-12-03.md, recon/notes/reports/vehord1_2026-12-03.md | ok |
| C121 | [1] | recon/notes/reports/sshape2fix_2026-12-03.md | ok |
| C122 | [1] | recon/notes/reports/wg_47f4b0_2026-12-03.md | ok |
| C123 | [1] | recon/program/code/playDelegate.new.cpp, recon/notes/reports/wf_53b8fc_2026-12-03.md | ok |
| C124 | [2 fn] | recon/program/code/vehicleOrders_p16.cpp, recon/notes/reports/vehord3_2026-12-03.md | ok: source says re-checked only through the two exact functions (a third, applyOrderAttack, also named) |
| C125 | - | recon/program/code/staticShape_p2.new.cpp | not in kit: duplicate of C121 (same function); gap is fine |
| C126 | [1] | recon/program/tools_wf_volum/gen.py | ok |
| C127 | [1] | recon/notes/reports/we_escs_2026-12-03.md (Compiler notes); esCSDelegate_q1 in the relink | ok |
| C128 | [1] | recon/notes/reports/we_escs_2026-12-03.md; esCSDelegate_q5 in the relink | ok |
| C129 | [1] (not exact) | recon/notes/batch153/requests.txt (request text) | ok |
