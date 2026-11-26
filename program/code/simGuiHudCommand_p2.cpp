// Reconstruction (partial file p2 of the HUD command menu, HudMtrCommand). Retail 1.000 0x527794-0x527894 (onPreRender).
// Cut from recon/program/code/simGuiHudCommand.cpp (the whole-file work draft with the evidence and the functions not yet exact). Names are GUESSES, see include/simGuiHudCommand.h.
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>
#include <stdio.h>
#include "console.h"
#include "vehicle_p.h"
#include "simGuiHudCommand.h"
#include "simTagDictionary.h"
#include "simResource.h"

namespace SimGui
{

extern int cmdPage;
extern bool cmdDirty;
extern bool cmdAll;
extern bool cmdOpen;
extern bool cmdSel[3];
extern int cmdSquadIdx[3];
extern int cmdKeys[11];
extern Vector<HudCmdEntry> cmdListAll;
extern Vector<HudCmdEntry> cmdListSel;

// the number of live squadmate slots (inline in retail: the same three tests in onPreRender twice and in hudSlot76)
static inline int liveSquads()
{
   int n = 0;
   if (gSquadSlots[1] && gSquadSlots[1]->active)
      n++;
   if (gSquadSlots[2] && gSquadSlots[2]->active)
      n++;
   if (gSquadSlots[3] && gSquadSlots[3]->active)
      n++;
   return n;
}

// 0x527794 (slot 43)
void HudMtrCommand::onPreRender()
{
   if (cmdDirty)
   {
      hudSlot65(hudMode);
      hudSlot63(hudScale);
      cmdDirty = false;
   }
   if (cmdOpen && !cmdAll)
   {
      int n = liveSquads();
      if (n != lastCount)
      {
         int page = cmdPage;
         hudSlot76();
         lastCount = liveSquads();
         cmdPage = page;
      }
   }
}

};
