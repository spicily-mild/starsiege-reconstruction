// Reconstruction (partial file of the HUD meter file, retail 1.000 0x524008-0x5241a8: HudMtrIntDamage::onRender, slot 30, 416 B).
// Bounds: the file is the HUD meter file (simGuiHud.cpp draft); 0x524008 follows simGuiHud_p8 (ends 0x524008) and 0x5241a8 starts
// simGuiHud_p9 (nextLine). The function was the one open 416 B stretch between swapped parts; body taken from the whole-file draft
// simGuiHud.cpp (names are GUESSES, see simGuiHud.h). Retail evidence: calls HudMtrCtrl::onRender, then draws a frame with
// setHazeSource/ShadeSource/FillMode/AlphaSource (vtable +0x4c,+0x48,+0x7c,+0x50,+0x70), drawRect2d_f 0xf7 if state&2, 4 lines + divider 0xf6.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x524008 (slot 30)
void HudMtrIntDamage::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   HudMtrCtrl::onRender(sfc, offset, updateRect);
   if (mtrFlag1e8)
   {
      RectI r(offset.x + 1, offset.y + 1, offset.x + extent.x - 2, offset.y + extent.y - 2);
      sfc->setHazeSource(GFX_HAZE_NONE);
      sfc->setShadeSource(GFX_SHADE_NONE);
      sfc->setFillMode(GFX_FILL_CONSTANT);
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
      if (mtrState & 2)
         sfc->drawRect2d_f(&r, 0xf7);
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      Point2I p1;
      p1.x = r.upperL.x;
      p1.y = r.upperL.y;
      Point2I p2(p1.x, r.lowerR.y);
      Point2I p3;
      p3.x = r.lowerR.x;
      p3.y = r.lowerR.y;
      Point2I p4(r.lowerR.x, p1.y);
      sfc->drawLine2d(&p1, &p2, 0xf6);
      sfc->drawLine2d(&p2, &p3, 0xf6);
      sfc->drawLine2d(&p3, &p4, 0xf6);
      sfc->drawLine2d(&p4, &p1, 0xf6);
      int dy = static_cast<Control *>(*listCtrl->begin())->extent.y + 3;
      p1.y += dy;
      p4.y += dy;
      sfc->drawLine2d(&p1, &p4, 0xf6);
      renderChildControls(sfc, offset, updateRect);
   }
}

}
