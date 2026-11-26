// Reconstruction (partial file m2 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50e29c-0x50e2a4: HudMapView::parentResized). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50e29c (slot 34)
void HudMapView::parentResized(const Point2I &oldParentExtent, const Point2I &newParentExtent)
{
   dirty = true;
}

}
