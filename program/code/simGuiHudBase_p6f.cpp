// Reconstruction (partial file p6f of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50cbe4-0x50ccac: HudSimpleText::update). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50cbe4 (GUESS 0.3): measure the text in both sets
void HudSimpleText::update()
{
   if ((bool) sets[0].font)
   {
      if ((bool) sets[1].font)
      {
         sets[0].size.x = sets[0].font->getStrWidth(text);
         sets[0].size.y = sets[0].font->getHeight() + 2;
         sets[1].size.x = sets[1].font->getStrWidth(text);
         sets[1].size.y = sets[1].font->getHeight() + 2;
         hudSlot65(hudMode);
      }
   }
}

}
