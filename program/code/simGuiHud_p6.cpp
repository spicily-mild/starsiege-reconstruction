// Reconstruction (partial file p6 of the HUD meter file, WORK_PACKAGES F1/S1). Retail 1.000 0x523520-0x523758 (HudMtrTarget slots 76, 43, 82, 69-73). Contiguous exact functions cut from
// recon/program/code/simGuiHud.cpp (the whole-file work draft, which holds the evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x523520 (slot 76)
void HudMtrTarget::hudSlot76()
{
   dmgPending = true;
}

// 0x523528 (slot 43)
void HudMtrTarget::onPreRender()
{
   if (dmgPending)
   {
      if (target)
         renderShape(target->targetShape, false);
      dmgPending = false;
   }
}

// 0x523558 (slot 82)
void HudMtrTarget::hudSlot82()
{
   HudVehicle *t = target->targetShape;
   if (t == 0)
      dmgFlag2da = false;
   else
   {
      int id = 0x496;
      if (t->hasProperty(&id) || t != tgtObject)
         dmgDirty = true;
   }
   tgtObject = t;
   if (!(dmgName = target->targetInt))
      dmgName = tgtName30c;
}

// 0x5235c8 (slot 69)
void HudMtrTarget::hudSlot69()
{
   HudMtrDamage::hudSlot69();
   dmgFlag2d0 = (mtrState & 1) != 0;
   dmgAngle = mtrAngle230;
   dmgFlag2d8 = (mtrState & 2) != 0;
   tgtFlag310 = (mtrState & 4) != 0;
   if (tgtFlag310)
      dmgFlag2d0 = false;
}

// 0x523624 (slot 70)
void HudMtrTarget::hudSlot70()
{
   memset(&mtrState, 0, 0x14);
   if (dmgFlag2d0)
      mtrState |= 1;
   mtrAngle230 = dmgAngle;
   if (dmgFlag2d8)
      mtrState |= 2;
   if (tgtFlag310)
      mtrState |= 4;
   HudMtrCtrl::hudSlot70();
}

// 0x523684 (slot 71)
void HudMtrTarget::hudSlot71(int a)
{
   tgtFlag310 = false;
   switch (a)
   {
      case 5:
         tgtFlag310 = true;
         dmgFlag2d0 = false;
         dmgFlag2d8 = false;
         break;
      case 6:
         tgtFlag310 = true;
         dmgFlag2d0 = false;
         dmgFlag2d8 = true;
         break;
      default:
         HudMtrDamage::hudSlot71(a);
   }
   hudSlot70();
}

// 0x5236dc (slot 73)
int HudMtrTarget::hudSlot73()
{
   if (hudSlot68())
   {
      if (tgtFlag310 && dmgFlag2d8)
         return 6;
      if (tgtFlag310)
         return 5;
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

};
