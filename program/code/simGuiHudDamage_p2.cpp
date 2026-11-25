// Reconstruction (partial file p2 of the HudMtrDamage file, retail 1.000 0x522b68-0x522eac: onRender). Cut from recon/program/code/simGuiHudDamage.cpp (the work draft with the evidence). Names are GUESSES, see simGuiHud.h.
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

namespace SimGui
{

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
