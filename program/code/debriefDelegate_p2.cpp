// Reconstruction (retail 1.000), Starsiege-only: SimGui::DebriefDelegate, part 2 of debriefDelegate.cpp: retail 0x542600-0x542738: onMessage (slot 32); no literals.
// Cut out of the whole-file draft debriefDelegate.cpp (bounds evidence, layout and names there and in debriefDelegate_p.h). The constructor 0x5424e4
// (it emits the vtable and the thunk 0x546e24, C30), onRemove 0x5425b8 (stop rule: register choice only), the other agent's 0x542738 / 0x543478 and the
// tail helper set 0x546e2c-0x546f20 stay out.
#include "debriefDelegate_p.h"

namespace SimGui
{

// 0x542600 (slot 32): the buttons of the screen (tags 0x233df, 0x233e1, 0x233e2)
DWORD DebriefDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x233df:
         missionBriefFlush();
         missionBriefSetVolumes(manager);
         gSaveGame.clear();
         gSaveGame2.clear();
         canvas->onMessage(this, 0x186ad);
         return 0;
      case 0x233e1:
      {
         gSaveGame.initialized = true;
         Campaign *c = gSaveGame.campaign;
         c->intfe74 = c->curDate;
         c->curDate = gMissionBriefInfo->dateOnMissionEnd;
         c->curMission = gMissionBriefInfo->nextMission;
         c->flag30 = gMissionBriefInfo->scrambleNextMission;
         c->cinematicRec = gMissionBriefInfo->endCinematicRec;
         c->cinematicSmk = gMissionBriefInfo->endCinematicSmk;
         missionBriefFlush();
         missionBriefSetVolumes(manager);
         gSaveGame2.clear();
         gSaveGame.exportVariables();
         gSaveGame.compactSlots();
         SimGui::playIntroCinematic(manager, canvas);
         return 0;
      }
      case 0x233e2:
         missionBriefFlush();
         missionBriefSetVolumes(manager);
         gSaveGame.clear();
         gSaveGame = gSaveGame2;
         gSaveGame.installCampaign();
         gSaveGame2.clear();
         SimGui::playIntroCinematic(manager, canvas);
         return 0;
   }
   return Responder::onMessage(sender, msg);
}


};
