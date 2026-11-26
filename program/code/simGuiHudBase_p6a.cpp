// Reconstruction (partial file p6a of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50c9f8-0x50ca4c: HudSimpleText::hudSlot65). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50c9f8 (slot 65): the control takes the size of its set `m`
void HudSimpleText::hudSlot65(int m)
{
   HudBaseCtrl::hudSlot65(m);
   extent = sets[hudMode].size;
   hudSlot63(hudScale);
}

}
