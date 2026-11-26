// Reconstruction (partial file m1 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50dc80-0x50dce8: HudMapView::removeIcon). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50dc80 (GUESS 0.3): remove the icon with this id
void HudMapView::removeIcon(Int32 id)
{
   for (int i = 0; i < icons.size(); i++)
   {
      if (icons[i].id == id)
      {
         icons.erase(i);
         return;
      }
   }
}

}
