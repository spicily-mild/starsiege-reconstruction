// Reconstruction (retail 1.000, Starsiege-only; the HudMtrDamage file, 0x520e40-0x523438; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHud.h and simGuiHudDamage.h. Class run `dmg1` of 2026-11-25 (run 1: small functions).
// Bounds (lead): starts with the constructor 0x520e40 (vtable 0x6de888, RTTI 780 B); ends with the static ctor/dtor of the global PointArray
// 0x72b408 (0x5232dc/0x5232e8), the empty HudDamageConsts element ctor 0x5232f8, nine Responder thunks 0x5232fc-0x523334 / 0x52333c and the
// inline-function block 0x523344-0x523438 (compiler output, comes with the constructor, C30). HudMtrTarget (0x523438) is the next file.
// Not in this draft (run 2): onAdd 0x520ffc (1660 B) and renderShape 0x521794 (5000 B). Already swapped elsewhere: simGuiHud_p3 (0x522b1c-0x522b68),
// simGuiHud_p4 (0x522eac-0x5232dc).
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <ts_camera.h>
#include <ts_light.h>
#include <gwDeviceManager.h>
#include "simGuiHud.h"
#include "simGuiHudDamage.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

TS::SceneLighting *hudLights = 0;   // 0x6de864
TS::Light *hudLight = 0;            // 0x6de868

namespace SimGui
{

// 0x520e40
HudMtrDamage::HudMtrDamage()
{
   damageSfc = 0;
   dmgFlag2da = false;
   damageSfcMem = 0;
   damageCam = 0;   // was damageInt2a0
   dmgFlag2d0 = true;
   dmgFlag2d8 = true;
   dmgDirty = true;
   dmgInt2d4 = 0;
   dmgTag = 0x1fc06;
   dmgName = 0;
   dmgPending = false;
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[0].tag1 = 0x27116;
   resourceSets[0].size.set(100, 100);
   dc[0].a.set(5, 0); dc[0].b.set(2, 0xf); dc[0].c = 6;
   resourceSets[1].tag0 = 0x24a47;
   resourceSets[1].tag1 = 0x27111;
   resourceSets[1].size.set(100, 100);
   dc[1].a.set(10, 1); dc[1].b.set(2, 0x1e); dc[1].c = 0x19;
   setIds.push_back(2);
   setIds.push_back(3);
   setIds.push_back(4);
}

// 0x521678 (slot 14)
void HudMtrDamage::onRemove()
{
   deviceManager.getGFXDeviceManager()->freeMemSurface(damageSfcMem);
   delete damageSfc;
   damageSfc = 0;
   delete damageCam;
   damageCam = 0;
   HudMtrCtrl::onRemove();
}

// 0x522b68 (slot 30)
void HudMtrDamage::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   Point2I p(dc[hudMode].b.x + offset.x, dc[hudMode].b.y + offset.y);
   if (hudSlot77())
   {
      if (mtrInt204 == 1)
         drawFlashIn(sfc, p);
      else
         drawFlashOut(sfc, p);
   }
   else
   {
      HudMtrCtrl::onRender(sfc, offset, updateRect);
      if (mtrFlag1e8 && target)
      {
         hudSlot82();
         if (hudSlot75() && (dmgFlag2d8 || dmgFlag2d0 || dmgDirty))
         {
            dmgPending = true;
            onPreRender();
            sfc->setTextureMap(damageSfc);
            sfc->flushTexture(damageSfc, true);
            sfc->setTextureMap(damageSfc);
         }
         sfc->setFillMode(GFX_FILL_CONSTANT);
         sfc->setHazeSource(GFX_HAZE_NONE);
         sfc->setShadeSource(GFX_SHADE_NONE);
         sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
         sfc->setConstantAlpha(0.7f);
         sfc->drawBitmap2d(resourceSets[hudMode].res1, &p);
         sfc->setAlphaSource(GFX_ALPHA_NONE);
         if (dmgName)
         {
            Control *content = root->getContentControl();
            Point2I ce = content->extent;
            RectI clip(0, 0, ce.x - 1, ce.y - 1);
            sfc->setClipRect(&clip);
            p.set((extent.x >> 1) + offset.x, (offset.y + extent.y - resourceSets[hudMode].res0->getHeight()) - 2);
            int tw = resourceSets[hudMode].res0->getStrWidth(dmgName);
            p.x = p.x - (tw >> 1);
            if (p.x < 0)
               p.x = 0;
            if (ce.x < p.x + tw)
               p.x = ce.x - tw;
            sfc->drawText_p(resourceSets[hudMode].res0, &p, dmgName);
         }
         if (dmgFlag2da)
         {
            p.set(dc[hudMode].a.x + offset.x, dc[hudMode].a.y + offset.y);
            if (hudMode == 1)
               sfc->drawBitmap2d(damageSfc, &p);
            else
            {
               Point2I stretch;
               sfc->drawBitmap2d(damageSfc, &p, &stretch.set(0x20, 0x20));
            }
         }
      }
   }
}

};

// 0x521764 (called by ESMain::onExit 0x401f1a; GUESS name shutdownE is the esMain.cpp one)
void shutdownE()
{
   if (hudLights)
   {
      delete hudLights;
      delete hudLight;
      hudLights = 0;
      hudLight = 0;
   }
}
