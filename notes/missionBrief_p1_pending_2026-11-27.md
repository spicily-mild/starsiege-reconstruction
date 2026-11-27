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
