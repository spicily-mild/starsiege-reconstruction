// Reconstruction (retail 1.000, Starsiege-only; HudMtrWeapDisplay::onRender 0x51fea8, vtable slot 30, 3676 B). Names GUESSES (0.2-0.3).
// The HUD weapon list: for the selected HUD size mode it draws a 1-2-3 header, one row per weapon mount (number, weapon name, three
// group boxes, ammo count or charge bar, a frame around the current weapon), a cursor box, then one row per status part with a bar
// (capacitor/booster fraction) or text from the tag dictionary (retail strings 0x1fc10/0x1fc11/0x1fedc).
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <math.h>
#include "code/simGuiHudWd_vb.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"
#include "esDamage.h"
#include "guiEnterTextEdit_p.h"
#include "Weapon.h"
#include "code/hudmtr_vb.h"


namespace SimGui
{

void HudMtrWeapDisplay::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (hudSlot77())
   {
      if (mtrInt204 == 2)
         setVisible(false);
      mtrInt204 = 0;
      return;
   }
   WeaponArray *wa;
   if (!(mtrFlag1e8 && target && (wa = reinterpret_cast<WeaponArray *>(target->systems)) != 0))
      return;
   HudMtrCtrl::onRender(sfc, offset, updateRect);
   int c0 = disp[hudMode].v[0];
   int c1 = disp[hudMode].v[1];
   int c2 = disp[hudMode].v[2];
   int c3 = disp[hudMode].v[3];
   int c4 = disp[hudMode].v[4];
   int c5 = disp[hudMode].v[5];
   int c6 = disp[hudMode].v[6];
   int c7 = disp[hudMode].v[7];
   GFXFont *font = resourceSets[hudMode].res0;
   GFXFont *fontB = disp[hudMode].bmpA;   // 169th: cast dropped, bmpA is Resource<GFXFont> (pertag8_xt)
   GFXFont *bmpD = disp[hudMode].bmpB;     // unused by the code below (retail loads it)
   HudVehicleSys *veh = reinterpret_cast<HudVehicleSys *>(target);
   HudVehicle *tv = target;
   Weapon *current;
   if (tv->systems == 0)
      current = 0;
   else
      current = reinterpret_cast<WeaponArray *>(tv->systems)->getCurrentWeapon();
   bool mode1 = wa->getCurrentMode() == 1;
   sfc->setHazeSource(GFX_HAZE_NONE);
   sfc->setShadeSource(GFX_SHADE_NONE);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
   sfc->setConstantAlpha(0.7f);
   if (mtrState & 2)
   {
      int top = offset.y + c1 * 2 + c6;
      int t = top;
      if (hudMode == 1)
         t = top - 3;
      drawRoundRect_f(sfc, 0xf7, RectI(offset.x + 1, t, offset.x + extent.x - 2, offset.y + extent.y - 2));
      int l2 = ((c0 * 3 + offset.x + c4 + c3) - c7) - 1;
      drawRoundRect_f(sfc, 0xf7, RectI(l2, offset.y + 1, c3 * 3 + l2 - 1, t));
   }
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   char buf[100];
   Point2I at;
   int y = offset.y + c1 + c2;
   at.y = y;
   at.x = offset.x + c0 * 3 + c3 + c4;
   for (int i = 0; i < 3; i++)
   {
      buf[0] = (char)i + '1';
      buf[1] = 0;
      sfc->drawText_p(font, &at, buf);
      at.x += c3;
   }
   y += c6 + c1;
   for (int i = 0; i < wa->mounts.size(); i++)
   {
      Weapon *w = wa->getWeapon(i);
      at.y = y;
      at.x = offset.x + c0;
      buf[0] = (char)i + '1';
      buf[1] = 0;
      sfc->drawText_p(font, &at, buf);
      if (w)
      {
         at.x = at.x + c0 + c3;
         sfc->drawText_p(w->ready ? font : fontB, &at, w->tagString);
         at.x = at.x + c0 + c4;
         for (int j = 0; j < 3; j++)
         {
            Point2I pt(at.x - 1, (y + 1) - c2);
            Point2I sz(resourceSets[hudMode].res1->getWidth(), resourceSets[hudMode].res1->getHeight());
            if (wa->getGroup(j)->isMember(i))
               sfc->drawBitmap2d(resourceSets[hudMode].res1, &pt, &sz);
            else
               sfc->drawBitmap2d(resourceSets[hudMode].res2, &pt, &sz);
            at.x += c3;
         }
         if (w->data->useAmmo != 0)
         {
            at.x += c5;
            sprintf(buf, "%d", w->ammo);
            at.x -= font->getStrWidth(buf);
            sfc->drawText_p(font, &at, buf);
         }
         else
         {
            RectI r;
            r = RectI(at.x, (y + 1) - c2, at.x + c5, (y + c6 - 1) - c2);
            sfc->drawRect2d(&r, 0xf4);
            RectI in(r.upperL.x + 1, r.upperL.y + 1, (int)((c5 - 1) * w->getChargeFraction()) + r.upperL.x, r.lowerR.y - 1);
            sfc->drawRect2d_f(&in, 0xf6);
         }
         if (w == current || (mode1 && wa->getGroup(wa->curGroup)->isMember(i)))
         {
            RectI r;
            r = RectI(offset.x + 1, (y - 1) - c2, offset.x + extent.x - 2, (y + c6 + 1) - c2);
            sfc->drawRect2d(&r, 0xf6);
         }
      }
      y += c6 + c1;
   }
   int cur = wa->curGroup;
   if (cur < 3)
   {
      int l = ((c0 * 3 + c4 + c3) - c7) + cur * c3 - 1;
      RectI r;
      r = RectI(offset.x + l, offset.y + 1, offset.x + l + c3 - 1, offset.y + hudInt2f0 - 1);
      sfc->drawRect2d(&r, 0xf6);
   }
   y = offset.y + hudInt2f0 + c1 + c2;
   for (int k = 0; k < freeCount; k++)
   {
      HudMountSlot *m = target->getMount(k + firstFree);
      if (m->b != 0)
      {
         ComponentDefinition *def = findComponentDefinition(m->b);
         Damage::Component *part = reinterpret_cast<Damage *>(&target->statusList)->getPart(k + firstFree + 0x46);
         bool destroyed = part->destroyed;
         at.y = y;
         at.x = offset.x + c0 * 2 + c3;
         sfc->drawText_p(destroyed ? fontB : font, &at, (const char *)part->field8);
         at.x = at.x + c0 + c4 + c3 * 3;
         bool text = false;
         bool bar = false;
         float f = 0.0f;
         const char *str = 0;
         if (!destroyed)
         {
            int kind = def->w[1];
            if (kind <= 0x8000)
            {
               if (kind == 0x8000)
               {
                  bar = true;
                  f = veh->cap0ab0.sub_40e338();
               }
               else if (kind == 0x40)
               {
                  text = true;
                  str = SimTagDictionary::getString(manager, (veh->flags5d4 & 0x20) == 0 ? 0x1fc11 : 0x1fc10);
               }
               else if (kind == 0x80)
               {
                  text = true;
                  str = SimTagDictionary::getString(manager, !veh->toggle3e4 ? 0x1fc11 : 0x1fc10);
               }
               else if (kind == 0x100)
               {
                  text = true;
                  str = SimTagDictionary::getString(manager, !veh->toggle3fc ? 0x1fc11 : 0x1fc10);
               }
               else
               {
                  text = true;
                  str = SimTagDictionary::getString(manager, 0x1fc10);
               }
            }
            else if (kind == 0x10000 || kind == 0x40000)
            {
               bar = true;
               f = veh->booster0ad0.getFraction();
            }
            else if (kind == 0x100000)
            {
               bar = true;
               f = veh->cap0ac0.sub_40e338();
            }
            else
            {
               text = true;
               str = SimTagDictionary::getString(manager, 0x1fc10);
            }
         }
         else
         {
            text = true;
            str = SimTagDictionary::getString(manager, 0x1fedc);
         }
         if (f + 0.005f < 1.0f)
         {
            if (f - 0.005f <= 0.0f)
               f = 0.0f;
         }
         else
            f = 1.0f;
         if (text && str)
         {
            at.x += c5;
            at.x -= font->getStrWidth(str);
            sfc->drawText_p(font, &at, str);
         }
         if (bar)
         {
            RectI r;
            r = RectI(at.x, (y + 1) - c2, at.x + c5, (y + c6 - 1) - c2);
            sfc->drawRect2d(&r, 0xf4);
            RectI in(r.upperL.x + 1, r.upperL.y + 1, (int)((c5 - 1) * f) + r.upperL.x, r.lowerR.y - 1);
            sfc->drawRect2d_f(&in, 0xf6);
         }
      }
      y += c6 + c1;
   }
}

};
