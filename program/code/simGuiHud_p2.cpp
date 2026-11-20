// Reconstruction (partial file p2 of the HUD meter file, WORK_PACKAGES F1/S1). Retail 1.000 0x51fd50-0x51fd94 (WeapDisplay slots 71 and 73). Contiguous exact functions cut from
// recon/program/code/simGuiHud.cpp (the whole-file work draft, which holds the evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x51fd50 (slot 71)
void HudMtrWeapDisplay::hudSlot71(int a)
{
   switch (a)
   {
      case 9:
         mtrState = 2;
         hudSlot70();
         return;
      default:
         mtrState = 0;
         HudMtrCtrl::hudSlot71(a);
   }
}

// 0x51fd78 (slot 73)
int HudMtrWeapDisplay::hudSlot73()
{
   return mtrState == 2 ? 9 : HudMtrCtrl::hudSlot73();
}

};
