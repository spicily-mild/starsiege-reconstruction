// Reconstruction (partial file p3 of the HUD chat window, HudMtrChatRecieve). Retail 1.000 0x524d04-0x524ef8 (onRender).
// Cut from recon/program/code/simGuiHudChat.cpp (the work draft with the evidence and the not-yet-exact functions).
// Names are GUESSES, see simGuiHud.h / simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>
#include <stdio.h>
#include "simEv.h"
#include "PlayerManager.h"
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

extern bool hudChatShowAlways;          // 0x6dc6f4 (GUESS 0.2)
extern bool hudChatShowOverride;        // 0x6dc6f5 (GUESS 0.2)

// 0x524d04 (slot 30)
void HudMtrChatRecieve::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (hudChatShowAlways)
   {
      SimObject *o = manager->findObject(0x28b);
      if ((o == 0 || *(int *) ((char *) o + 0x270) == 0) && !hudChatShowOverride)
         return;
   }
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
      Point2I a;
      a = r.upperL;
      Point2I b(a.x, r.lowerR.y);
      sfc->drawLine2d(&a, &b, 0xf6);
      Point2I c(a.x + 5, a.y);
      sfc->drawLine2d(&a, &c, 0xf6);
      c.y = b.y;
      sfc->drawLine2d(&b, &c, 0xf6);
      b = r.lowerR;
      a.set(b.x, r.upperL.y);
      sfc->drawLine2d(&a, &b, 0xf6);
      c.set(a.x - 5, a.y);
      sfc->drawLine2d(&c, &a, 0xf6);
      c.y = b.y;
      sfc->drawLine2d(&c, &b, 0xf6);
      renderChildControls(sfc, offset, updateRect);
   }
}

};
