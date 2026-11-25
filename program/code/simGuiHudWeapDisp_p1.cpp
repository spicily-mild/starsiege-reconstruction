// Reconstruction (partial file of the HudMtrWeapDisplay file, retail 1.000 0x51fc10-0x51fd50: onAdd only). Cut from recon/program/code/simGuiHudWeapDisp.cpp (the work draft with the evidence); the constructor waits for the whole class (C30).
// Reconstruction (retail 1.000, Starsiege-only; the HudMtrWeapDisplay file, 0x51fab4-0x520e40; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHud.h. Class run `weapdisp` of 2026-11-25.
// Bounds (lead): starts with the constructor 0x51fab4 (vtable 0x6de6d0, RTTI 756 B), ends with the eight Responder thunks 0x520d04-0x520d3c and the
// 252 B block 0x520d44; HudMtrDamage (0x520e40) is the next file.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{
// 0x51fc10 (slot 13)
bool HudMtrWeapDisplay::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   disp[0].bmpA = SimResource::loadByTag(manager, 0x24a4a, true);
   disp[1].bmpA = SimResource::loadByTag(manager, 0x24a4b, true);
   disp[0].bmpB = SimResource::loadByTag(manager, 0x24a48, true);
   disp[1].bmpB = SimResource::loadByTag(manager, 0x24a49, true);
   int n = target->weapons->mountCount;
   bool found = false;
   for (int i = 0; i < n; i++)
   {
      HudMountSlot *m = target->getMount(i);
      if (0 == m->isUsed())
      {
         if (!found)
         {
            firstFree = i;
            found++;
         }
         freeCount++;
      }
      else if (found)
         break;
   }
   return true;
}


} // namespace SimGui
