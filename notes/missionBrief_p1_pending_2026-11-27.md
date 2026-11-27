# missionBrief_p1 (lead, during the 2026-11-27 swarm): pending wrap-up steps
State: recon/program/code/missionBrief_p1.cpp WHOLE by port_file (5/5 EXACT, _TEXT 5528b8, _DATA 6e8448, 1,728 B code + 0x200 data).
Swaps line: `recon/program/code/missionBrief_p1.cpp 5528b8 6e8448` (NOT yet in tools/swaps.txt).
To do after the swarm (recon/include was locked by the agents' checks):
1. move recon/program/code/missionBrief_p.h to recon/include/missionBrief_p.h; in missionBrief_p1.cpp change
   `#include "code/missionBrief_p.h"   // TEMP...` back to `#include "missionBrief_p.h"`.
2. name_conflicts: netStats_p3 calls 0x5528b8 as shutdownC(SimManager*) and 0x552b34 as shutdownB() (placeholders; declared in
   recon/include/netStats_p.h:156-157, recon/program/code/netStats.cpp:182-183, esMain.cpp:173-174). Rename to
   missionBriefSetVolumes / missionBriefFlush (was-comments + tables/placeholder_names.csv rows), recompile netStats_p3.
3. esCSDelegate.cpp:761 declares 0x552bc8 as sub_552bc8 (not swapped): rename to missionBriefReload.
4. Name notes: vehCustController_p.h:80 says MissionBriefInfo +0x10 = campaignName (GUESS 0.1); the echo and the registered fields
   say +0x10 = planet, +0x18 = campaign: check 0x4ef150's use. recruitDelegate_p.h:36 calls 0x6e8448 gMissionInfo_rd (TWO-NAMES risk).
5. Rest of the file (not written): 0x552f78-0x553650 (pair adds, Reporter::report 0x55302c, reset 0x5531f0, static ctor/dtor
   0x5531fc/0x553254, Vector instances, inline communals 0x55355c-0x553650); 0x553650 makeFileName = SaveGame file head.
6. class_runs.csv row (DatRegistry rest), PROGRESS_LOG, differences_1999 names rows (guesses 0.3).

## 2026-11-27, later (agent improve77): steps 4 and 6
- Step 4, checked (sources.py campaignName MissionBriefInfo; retail 0x4ef161-0x4ef16f): retail loads [0x6e8448], reads +0x10 and
  passes it to SaveGame::Campaign::getInventory. +0x10 is the registered field "planet" (registerData("planet", 0, 0x10, 1));
  "campaign" is +0x18. So vehCustController_p.h:80 (`campaignName`, GUESS 0.1) names the field wrongly, and it is a second
  definition of struct MissionBriefInfo beside missionBrief_p.h. HEADER CHANGE REQUEST (not done: recon/include is the headers
  owner's): (1) vehCustController_p.h:80-81: drop the stand-in struct and the extern, include missionBrief_p.h; rename the two uses
  (vehCustController.cpp:353, vehCustController_p4.cpp:10) `->campaignName` to `->planet`, with a was-comment and a
  tables/placeholder_names.csv row; vehCustController_p4 is swapped: full check after it. (2) recruitDelegate_p.h:35-36:
  `MissionInfo_rd` / `gMissionInfo_rd` (0x6e8448, +0x10 `inventoryName`, GUESS 0.2) is the same object and field: the same
  replacement in recruitDelegate.cpp:35.
- Step 6, done: tables/class_runs.csv row "Mission-brief file" (part 1), the DatRegistry row's remark corrected,
  tables/differences_1999.csv row (names: guesses 0.3), placeholder rows' commit column = recon e9ec2d7; the five names were in
  tables/function_names_recon.csv already (rows 0x5528b8..0x552c48). docs: SCRIPT_FACTS_FROM_RECON section 21, EXCHANGE_NOTES N-027,
  AFTER_RECONSTRUCTION (the CinematicSmk line). Step 5 (the rest of the file) is open.
