// Reconstruction (partial file p4 of the HUD meter file, WORK_PACKAGES F1/S1). Retail 1.000 0x522eac-0x5232dc (HudMtrDamage flash drawing, slots 69-73, inspectRead/Write). Contiguous exact functions cut from
// recon/program/code/simGuiHud.cpp (the whole-file work draft, which holds the evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x522eac
void HudMtrDamage::drawFlashIn(GFXSurface *sfc, Point2I p)
{
   switch (mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I q((resourceSets[hudMode].res1->width >> 1) + p.x, (resourceSets[hudMode].res1->height >> 1) + p.y);
         sfc->drawPoint2d(&q, 0xf5);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(p.x + 0x14, (resourceSets[hudMode].res1->height >> 1) + p.y);
         Point2I b(resourceSets[hudMode].res1->width + p.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I at(p.x + 10, p.y + 0x14);
         Point2I size(resourceSets[hudMode].res1->width - 0x14, resourceSets[hudMode].res1->height - 0x28);
         sfc->drawBitmap2d(resourceSets[hudMode].res1, &at, &size);
      }
      case 6:
         if (mtrInt208 == 5)
            mtrInt204 = 0;
         break;
   }
}

// 0x523010
void HudMtrDamage::drawFlashOut(GFXSurface *sfc, Point2I p)
{
   switch (mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I at(p.x + 10, p.y + 0x14);
         Point2I size(resourceSets[hudMode].res1->width - 0x14, resourceSets[hudMode].res1->height - 0x28);
         sfc->drawBitmap2d(resourceSets[hudMode].res1, &at, &size);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(p.x + 0x14, (resourceSets[hudMode].res1->height >> 1) + p.y);
         Point2I b(resourceSets[hudMode].res1->width + p.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I q((resourceSets[hudMode].res1->width >> 1) + p.x, (resourceSets[hudMode].res1->height >> 1) + p.y);
         sfc->drawPoint2d(&q, 0xf5);
         break;
      }
      case 6:
         mtrInt204 = 0;
         setVisible(false);
         break;
   }
}

// 0x523178 (slot 69)
void HudMtrDamage::hudSlot69()
{
   HudMtrCtrl::hudSlot69();
   if (mtrState & 1)
      dmgFlag2d0 = true;
   else
      dmgFlag2d0 = false;
   dmgAngle = mtrAngle230;
   if (mtrState & 2)
      dmgFlag2d8 = true;
   else
      dmgFlag2d8 = false;
}

// 0x5231c4 (slot 70)
void HudMtrDamage::hudSlot70()
{
   memset(&mtrState, 0, 0x14);
   if (dmgFlag2d0)
      mtrState |= 1;
   mtrAngle230 = dmgAngle;
   if (dmgFlag2d8)
      mtrState |= 2;
   HudMtrCtrl::hudSlot70();
}

// 0x523214 (slot 71)
void HudMtrDamage::hudSlot71(int a)
{
   switch (a)
   {
      case 2:
         dmgFlag2d0 = true;
         dmgFlag2d8 = false;
         break;
      case 3:
         dmgFlag2d0 = false;
         dmgFlag2d8 = true;
         break;
      case 4:
         dmgFlag2d0 = true;
         dmgFlag2d8 = true;
         break;
      default:
         dmgFlag2d0 = false;
         dmgFlag2d8 = false;
         HudMtrCtrl::hudSlot71(a);
   }
   hudSlot70();
}

// 0x523278 (slot 73)
int HudMtrDamage::hudSlot73()
{
   if (hudSlot68())
   {
      if (dmgFlag2d0 && dmgFlag2d8)
         return 4;
      if (dmgFlag2d0)
         return 2;
      if (dmgFlag2d8)
         return 3;
      return 0;
   }
   return 1;
}

// 0x5232cc (slot 11)
void HudMtrDamage::inspectRead(Inspect *insp)
{
   HudMtrCtrl::inspectRead(insp);
}

// 0x5232d4 (slot 12)
void HudMtrDamage::inspectWrite(Inspect *insp)
{
   HudMtrCtrl::inspectWrite(insp);
}

};
