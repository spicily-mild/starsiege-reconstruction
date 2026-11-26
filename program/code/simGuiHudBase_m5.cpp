// Reconstruction (partial file m5 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x512190-0x5121bc: HudMapView::isBigger). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x512190 (GUESS 0.2)
bool HudMapView::isBigger()
{
   if (parent->extent.x < extent.x)
      return true;
   if (parent->extent.y < extent.y)
      return true;
   return false;
}

}
