// Reconstruction (partial file m4 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50fb7c-0x50fbbc: HudMapView::fits). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50fb7c (GUESS 0.2): does a rectangle at pos of this size lie inside the control?
bool HudMapView::fits(Point2I size, Point2I pos)
{
   if (size.x < 0 || size.y < 0)
      return false;
   if (size.x + pos.x > extent.x || size.y + pos.y > extent.y)
      return false;
   return true;
}

}
