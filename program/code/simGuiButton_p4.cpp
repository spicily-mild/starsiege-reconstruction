// Reconstruction (retail 1.000), Starsiege-only: part p4 of simGuiButton.cpp, retail 0x4d75b0-0x4d78d0 (onMouseEnter .. renderStyle6, 7 functions; no data).
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d75b0 (Responder onMouseEnter): the click sound of an active button
void GuiButton::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}

// 0x4d75e8 (Responder onMouseLeave)
void GuiButton::onMouseLeave(const Event &event)
{
   Parent::onMouseLeave(event);
}

// 0x4d75f0 (slot 43)
void GuiButton::onPreRender()
{
   if (active != lastActive)
   {
      lastActive = active;
      setUpdate();
   }
}

// 0x4d760c (slot 30)
void GuiButton::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   switch (style)
   {
      case 0:
      case 1:
      case 2:
         renderPlain(sfc, offset);
         break;
      case 4:
      case 8:
         renderCheck(sfc, offset);
         break;
      case 5:
         renderStyle5(sfc, offset);
         break;
      case 6:
         renderStyle6(sfc, offset);
         break;
      case 7:
         renderStyle7(sfc, offset);
         break;
      default:
         renderDefault(sfc, offset);
         break;
   }
}

// 0x4d76d8 (GUESS 0.2): style 6, a bitmap-array button (4 states) with an optional back picture
void GuiButton::renderStyle6(GFXSurface *sfc, Point2I offset)
{
   if (bool(pba))
   {
      GFXBitmap *bm;
      if (active)
      {
         if (stateDepressed)
            bm = pba->getBitmap(1);
         else
            bm = pba->getBitmap(this == root->getFirstResponder() ? 2 : 0);
      }
      else
      {
         if (pba->getCount() == 4)
            bm = pba->getBitmap(3);
         else
            bm = pba->getBitmap(0);
      }
      sfc->drawBitmap2d(bm, &offset);
      if (bool(back))
      {
         Point2I stretch;
         stretch.set((extent.x - backLeft) - backRight, (extent.y - backTop) - backBottom);
         Point2I at;
         at.set(offset.x + backLeft, offset.y + backTop);
         sfc->drawBitmap2d(back, &at, &stretch);
      }
   }
}

};
