// Reconstruction (partial file p6c of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50ca78-0x50cb48: HudSimpleText::loadSets). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50ca78 (GUESS 0.3): load the two fonts and the two bitmaps of the sets by tag
void HudSimpleText::loadSets()
{
   if (sets[0].fontTag)
      sets[0].font = SimResource::loadByTag(manager, sets[0].fontTag, true);
   if (sets[0].bitmapTag)
      sets[0].bitmap = SimResource::loadByTag(manager, sets[0].bitmapTag, true);
   if (sets[1].fontTag)
      sets[1].font = SimResource::loadByTag(manager, sets[1].fontTag, true);
   if (sets[1].bitmapTag)
      sets[1].bitmap = SimResource::loadByTag(manager, sets[1].bitmapTag, true);
}

}
