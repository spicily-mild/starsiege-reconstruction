// Reconstruction (partial file p2 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50c484-0x50c4e8: onRemove, resize). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50c484 (slot 14)
void HudBaseCtrl::onRemove()
{
   Parent::onRemove();
   if (root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

// 0x50c4a8 (slot 32)
void HudBaseCtrl::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Parent::resize(newPosition, newExtent);
   hudSlot65(hudCanvasLarge(manager));
   hudSlot63(hudScale);
}

}
