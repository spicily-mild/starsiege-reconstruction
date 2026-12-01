// Reconstruction (retail 1.000, Starsiege-only; work draft for the second half of the HUD meter file, 0x5244d4-0x52962c). NOT swapped as a
// whole: exact contiguous runs are cut into simGuiHud2_pN.cpp. Names are GUESSES (0.2-0.3), see simGuiHud.h.
// Status: only HudMtrSelectPopUp (0x525354-0x525a70) is written. Exact: constructor, setItems 0x52554c, slot 67 0x525694, slots 64/66 (1 B each).
// Same size but register differences (stop rule): onRender 0x525780 (444 B). DIFF: onAdd 0x525444 (argument register order), slot 62
// 0x525718 (retail spills two limits), slot 65 0x525940 (retail loop/array form). Swapped: simGuiHud2_p1.cpp (setItems, slot 67);
// slots 64/66 (8 B of `ret`) cannot be placed (the bytes occur 75 times). Not started: HudMtrTimer (needs the file's BSS array of 0x10c-byte
// timer slots at 0x72b464), ChatRecieve, GuiTextFormat, HudMtrCommand, the dialogs, HudTimerEvent; IntDamage tail 0x5244cc-0x5246b8 is compiler output.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include "simTagDictionary.h"

namespace SimGui
{

// ---- SimGui::HudMtrSelectPopUp ----

// 0x525354
HudMtrSelectPopUp::HudMtrSelectPopUp()
{
   tag = 0x223ad;
   hudInt1e4 = 4;
   mtrFlag1ea = false;
   titleCtrl = 0;
   listCtrl = 0;
   padX[0] = 2;
   padY[0] = 1;
   padX[1] = 4;
   padY[1] = 2;
   dims[0].set(0x78, 0xb);
   dims[1].set(0xa5, 0xe);
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[1].tag0 = 0x24a47;
   resourceSets[0].size.x = padX[0] * 2 + dims[0].x;
   resourceSets[1].size.x = padX[1] * 2 + dims[1].x;
}

// 0x525444 (slot 13)
bool HudMtrSelectPopUp::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   titleCtrl = new HudPopTitle;
   int v = dims[0].y;
   titleCtrl->sizeA.set(v, v);
   int w = dims[1].y;
   titleCtrl->sizeB.set(w, w);
   titleCtrl->setTextTag(tag);
   manager->addObject(titleCtrl);
   addObject(titleCtrl);
   listCtrl = new HudPalModCtrl;
   listCtrl->sets[0].size = dims[0];
   listCtrl->sets[1].size = dims[1];
   manager->addObject(listCtrl);
   addObject(listCtrl);
   return true;
}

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
      int xm = extent.x - 1;
      int ym = titleCtrl->extent.y + padY[hudMode] * 2 - 1;
      if (p.x < 0 || p.y < 0 || p.x > xm || p.y > ym)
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
         Point2I b(extent.x - 1, y);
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

// 0x525940 (slot 65)
void HudMtrSelectPopUp::hudSlot65(int p)
{
   HudMtrCtrl::hudSlot65(p);
   if (size() != 0)
   {
      titleCtrl->position.set((extent.x - padY[hudMode]) - dims[hudMode].y, padY[hudMode]);
      int y = dims[hudMode].y + padY[hudMode] * 2 + padY[hudMode];
      listCtrl->position.set(padX[hudMode], y);
      y += dims[hudMode].y + padY[hudMode];
      for (int i = size() - 1; i >= 0; i--)
      {
         SimObject *o;
         iterator a = begin();
         if (a[i] != titleCtrl && a[i] != listCtrl && (o = a[i]) != 0)
         {
            static_cast<Control *>(o)->position.set(padX[hudMode], y);
            y += dims[hudMode].y + padY[hudMode];
         }
      }
   }
}

// 0x525a68 (slot 64)
void HudMtrSelectPopUp::hudSlot64(bool)
{
}

// 0x525a6c (slot 66)
void HudMtrSelectPopUp::hudSlot66()
{
}

};
