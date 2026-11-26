// Reconstruction (retail 1.000, Starsiege-only; the HudMtrTarget file, 0x523438-0x523a30; class run tgt1, 2026-11-25). Names are GUESSES (0.2-0.3), see include/simGuiHud.h.
// Bounds (lead): starts with the constructor 0x523438 (vtable 0x6dea2c, RTTI 792 B, base HudMtrDamage); ends with the eight Responder thunks 0x5238f4-0x52392c and
// the 252 B block 0x523934 (compiler output with the constructor, C30). Function bodies 0x5234fc-0x5236dc come from the earlier draft in simGuiHud.cpp (0x523520-0x523758 swapped as simGuiHud_p6).
// onRender 0x523758 and the heading helper 0x523884 are new. Evidence for onRender: the 0x495 query is AimQuery495 (simGuiHudAimRet.h: the transform at +4, its translation at +0x2c);
// the helper reads the first matrix row (+4/+8/+0xc of the transform) and returns atan2(y, x), 0 for a zero (x,y); 0x6ad7cc is atan2 (cdecl, two doubles); 0x523880 = pi/2 (0x3fc90fdb).
#include <g_surfac.h>
#include <g_font.h>
#include <math.h>
#include <m_trig.h>   // m_atan(x, y) = atan2(y, x) (vehicle_p1e.cpp tmatHeading 0x4793e0 is the same helper)
#include "simGuiHud.h"
#include "simGuiHudAimRet.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x523438
HudMtrTarget::HudMtrTarget()
{
   dmgTag = 0x1fc07;
   tgtFlag310 = false;
   tgtObject = 0;
   resourceSets[0].tag1 = 0x27117;
   dc[0].b.set(-1, 0xf);
   resourceSets[1].tag1 = 0x27112;
   dc[1].b.set(-2, 0x1e);
   setIds.push_back(5);
   setIds.push_back(6);
}

// 0x5234fc (slot 13)
bool HudMtrTarget::onAdd()
{
   if (!HudMtrDamage::onAdd())
      return false;
   tgtName30c = dmgName;
   return true;
}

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

// 0x523758 (slot 30)
void HudMtrTarget::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (tgtFlag310)
   {
      HudVehicle *tgt = target->targetShape;
      float ang = 0.0f;
      AimQuery495 q;   // 0x5c B, as retail's frame shows
      target->hasProperty((int *)&q);
      Point3F pos = q.tmat.p;
      if (tgt && tgt->hasProperty((int *)&q))
      {
         ang = heading(q.tmat);
         pos -= q.tmat.p;
         if (pos.x != 0.0f || pos.y != 0.0f)
            ang = m_atan(pos.x, pos.y) + (1.5707964f - ang);
      }
      if (ang != dmgAngle)
      {
         dmgAngle = ang;
         dmgDirty = true;
      }
   }
   HudMtrDamage::onRender(sfc, offset, updateRect);
}

// 0x523884 (GUESS 0.2 name): heading of the first row of the transform
float HudMtrTarget::heading(const TMat3F &m)
{
   Point3F v;
   m.getRow(0, &v);
   if (v.x != 0.0f || v.y != 0.0f)
      return m_atan(v.x, v.y);
   return 0.0f;
}

};
