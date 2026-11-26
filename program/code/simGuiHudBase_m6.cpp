// Reconstruction (partial file m6 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x512714-0x51279c: HudMapView::onRightMouseDown, onRightMouseUp). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x512714 (slot 52)
void HudMapView::onRightMouseDown(const Event &event)
{
   dragging = false;
   if (flag204 || !isBigger())
   {
      Responder::onRightMouseDown(event);
      return;
   }
   root->mouseLock(this);
   dragging = true;
   dragStart = event.ptMouse;
}

// 0x51276c (slot 53)
void HudMapView::onRightMouseUp(const Event &event)
{
   dragging = false;
   if (flag204)
   {
      Responder::onRightMouseUp(event);
      return;
   }
   if (this == root->getMouseLockedControl())
      root->mouseUnlock();
}

}
