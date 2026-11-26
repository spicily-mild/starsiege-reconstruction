// Reconstruction (partial file p6b of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50ca4c-0x50ca78: HudSimpleText::onAdd). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50ca4c (slot 13)
bool HudSimpleText::onAdd()
{
   if (!HudBaseCtrl::onAdd())
      return false;
   loadSets();
   setTitle(titleTag);
   return true;
}

}
