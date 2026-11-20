// Reconstruction (partial file p2 of the HUD timer label, HudMtrTimer). Retail 1.000 0x526428-0x526710 (onPreRender, onRender, addLine, lineAt, nextChild).
// Cut from recon/program/code/simGuiHudTimer.cpp (the work draft with the evidence and the unwritten functions). Names are GUESSES, see simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x526428 (slot 43)
void HudMtrTimer::onPreRender()
{
   if (timerState == 3)
   {
      if (hudFlag1c8)
         hudSlot66();
      else
         hudSlot67();
   }
   updateClock();
}

// 0x52645c (slot 30)
void HudMtrTimer::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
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
      p1 = r.upperL;
      Point2I p2(p1.x, r.lowerR.y);
      Point2I p3;
      p3 = r.lowerR;
      Point2I p4(r.lowerR.x, p1.y);
      sfc->drawLine2d(&p1, &p2, 0xf6);
      sfc->drawLine2d(&p2, &p3, 0xf6);
      sfc->drawLine2d(&p3, &p4, 0xf6);
      sfc->drawLine2d(&p4, &p1, 0xf6);
      Control *first = static_cast<Control *>(*listCtrl->begin());
      p1.y += first->extent.y + 3;
      p4.y += first->extent.y + 3;
      sfc->drawLine2d(&p1, &p4, 0xf6);
      renderChildControls(sfc, offset, updateRect);
   }
}

// 0x5265fc
int HudMtrTimer::addLine(int y)
{
   TextWrap *tw = new TextWrap;
   manager->addObject(tw);
   tw->setFont(tc[hudMode].fontTag);
   tw->setLineSpacing(0);
   tw->alignment = TextWrap::CenterJustify;
   tw->extent.y = tw->getMinYExtent();
   tw->position.set(0, y);
   listCtrl->addObject(tw);
   y += tw->extent.y;
   return y;
}

// 0x5266ec
TextWrap *HudMtrTimer::lineAt(int n)
{
   Control::iterator it = listCtrl->begin();
   while (n-- != 0)
      it++;
   return static_cast<TextWrap *>(*it);
}

// 0x526708
SimObject *HudMtrTimer::nextChild(Control::iterator *it)
{
   return *(*it)++;
}

};
