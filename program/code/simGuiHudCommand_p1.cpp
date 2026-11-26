// Reconstruction (partial file p1 of the HUD command menu, HudMtrCommand). Retail 1.000 0x527748-0x527794 (slots 71 and 73).
// The rest of the class (constructor 0x526e00, onRender 0x527250 1272 B, ...) is not written yet: it uses _DATA statics and strings of the shared zone.
// Names are GUESSES, see simGuiHudCommand.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHudCommand.h"   // was simGuiHud2.h (its two-virtual stub; W-039 resolved 2026-11-26)
#include "simTagDictionary.h"

namespace SimGui
{

// 0x527748 (slot 71)
void HudMtrCommand::hudSlot71(int a)
{
   switch (a)
   {
      case 8:
         mtrState = 1;
         hudSlot70();
         break;
      case 7:
         mtrState = 2;
         hudSlot70();
         break;
      default:
         HudMtrCtrl::hudSlot71(a);
   }
}

// 0x527780 (slot 73)
int HudMtrCommand::hudSlot73()
{
   int r = 7;
   if (mtrState != 2)
      r++;
   return r;
}

};
