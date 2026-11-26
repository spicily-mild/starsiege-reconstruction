// Reconstruction (partial file m3 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50e410-0x50e41c: HudMapView::clearSelection). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50e410 (GUESS 0.2)
void HudMapView::clearSelection()
{
   selIcon = 0;
}

}
