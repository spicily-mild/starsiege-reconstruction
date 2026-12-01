// Reconstruction (partial file p1 of the second half of the HUD meter file). Retail 1.000 0x52554c-0x525940 (HudMtrSelectPopUp setItems, slot 67, slot 62, onRender; slot 62 and onRender added 2026-11-26 by hudchat: match after the Point2I local lr / a.y spellings). Contiguous exact functions cut from
// recon/program/code/simGuiHud2.cpp (work draft with evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x52554c
void HudMtrSelectPopUp::setItems(Vector<Hud::MeterType> items)
{
   if (listCtrl == 0 || titleCtrl == 0)
      return;
   for (int i = 0; i < items.size(); i++)
   {
      HudMeterCheckBox *it = new HudMeterCheckBox;
      it->sets[0].size = dims[0];
      it->sets[1].size = dims[1];
      it->setMeterType(items[i]);
      manager->addObject(it);
      addObject(it);
   }
   resourceSets[0].size.y = (dims[0].y + padY[0]) * (items.size() + 2) + padY[0] * 2;
   resourceSets[1].size.y = (dims[1].y + padY[1]) * (items.size() + 2) + padY[1] * 2;
   mtrFlag1e8 = true;
   hudFlag1c8 = true;
   setVisible(true);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
}

// 0x525694 (slot 67)
void HudMtrSelectPopUp::hudSlot67()
{
   if (size() != 0)
   {
      for (iterator it = end() - 1; it >= begin(); it--)
      {
         SimObject *o = *it;
         if (o != titleCtrl && o != listCtrl)
         {
            removeObject(o);
            manager->deleteObject(*it);
         }
      }
   }
   mtrFlag1e8 = false;
   hudFlag1c8 = false;
   setVisible(false);
   if (root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

// 0x525718 (slot 62)
bool HudMtrSelectPopUp::hudSlot62(Point2I p)
{
   bool r;
   if (titleCtrl)
   {
      Point2I lr(extent.x - 1, titleCtrl->extent.y + padY[hudMode] * 2 - 1);
      if (p.x < 0 || p.y < 0 || p.x > lr.x || p.y > lr.y)
         r = false;
      else
         r = true;
   }
   else
      r = false;
   return r;
}

// 0x525780 (slot 30)
void HudMtrSelectPopUp::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (mtrFlag1e8 && size() != 0)
   {
      sfc->setHazeSource(GFX_HAZE_NONE);
      sfc->setShadeSource(GFX_SHADE_NONE);
      sfc->setFillMode(GFX_FILL_CONSTANT);
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
      RectI r(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
      sfc->drawRect2d_f(&r, 0xf7);
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      HudMtrCtrl::onRender(sfc, offset, updateRect);
      if (titleCtrl)
      {
         int y = titleCtrl->extent.y + padY[hudMode] * 2 - 1;
         Point2I a(0, y);
         Point2I b(extent.x - 1, a.y);
         a += offset;
         b += offset;
         sfc->drawLine2d(&a, &b, hudFlag1d0 ? 0xf0 : 0xf1);
      }
      int m = hudMode;
      Point2I at(padX[m], padY[m]);
      at += offset;
      sfc->drawText_p(resourceSets[m].res0, &at, SimTagDictionary::getString(manager, 0x1fc15));
      renderChildControls(sfc, offset, updateRect);
   }
}

};
