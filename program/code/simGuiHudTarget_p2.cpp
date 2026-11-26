// Reconstruction (partial file p2 of the HudMtrTarget file, retail 1.000 0x523758-0x5238f4: onRender and the heading helper). Cut from simGuiHudTarget.cpp (the whole-file draft with the evidence; its constructor waits for the vtable, see the tgt1 report).
// Names are GUESSES, see include/simGuiHud.h.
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
