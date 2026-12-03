// Reconstruction (partial file x1 (run intdmg2 2026-12-03) of the HUD chat window, HudMtrChatRecieve). Retail 1.000 0x525230-0x525308 (processEvent).
// Cut from recon/program/code/simGuiHudChat.cpp (work draft). Names are GUESSES, see simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x525230 (slot 8)
bool HudMtrChatRecieve::processEvent(const SimEvent *ev)
{
   switch (ev->type)
   {
   case 0x401:
      if (static_cast<const SimMessageEvent *>(ev)->message == 0x7a174)
      {
         if (!mtrFlag1e8)
         {
            HudMtrChatRecieve *p = this;
            chatSize = 0;
            p->hudSlot71(0);
         }
         else
         {
            chatSize++;
            if (chatSize >= 3)
            {
               HudMtrChatRecieve *p = this;
               chatSize = 0;
               p->hudSlot71(1);
            }
         }
         hudSlot65(hudMode);
         hudSlot63(hudScale);
         hudSlot70();
      }
      break;
   }
   return HudMtrCtrl::processEvent(ev);
}

};
