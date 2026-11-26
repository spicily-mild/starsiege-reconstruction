// Reconstruction (partial file p3 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50c4e8-0x50c528: hudSlot64). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50c4e8 (slot 64)
void HudBaseCtrl::hudSlot64(bool b)
{
   hudFlag1d0 = false;
   hudFlag1c8 = b;
   if (!hudFlag1c8 && root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

}
