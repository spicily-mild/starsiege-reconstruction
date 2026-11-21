// Reconstruction (part b of the head of the Vehicle file B, Starsiege-only; retail 1.000 0x47bd10-0x47c498: aiUpdateAim with its two float constants; all names are GUESSES,
// see vehicle_p.h and vehicle_p2h.cpp).
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_p.h"
#include "simVolume.h"
#include <m_mul.h>
#include <m_dot.h>
#include <string.h>
#include <stdlib.h>

// 0x47bd10 (GUESS name Vehicle::aiUpdateAim): every mount's weapon looks for an aim point on the target; the mean of the found points (or the target's position) is
// turned into the vehicle's local frame (relative to the aim node), normalised, and the resulting direction (as Euler angles) goes to the aim vector (slots 70 and 69)
void Vehicle::aiUpdateAim()
{
   aimCenter.set(0, 0, 0);
   int count = 0;
   for (int i = 0; i < weapons->mounts.size(); i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w)
      {
         MountAI *m = &mountAI[i];
         m->hasAim = w->sub_499204(this, unk604, &m->target, 0, targetPart);
         if (m->hasAim)
         {
            aimCenter += m->target;
            count++;
         }
         else if (def->smooth)
         {
            SimMessageEvent *ev = new SimMessageEvent;
            ev->message = 0x13;
            ev->address.set(this);
            manager->postCurrentEvent(ev);
         }
      }
   }
   if (count != 0)
      aimCenter /= (float)count;
   else
      aimCenter = unk604->getTransform().p;
   Point3F c2;
   Point3F rel;
   Point3F c1;
   if (getType() & 0x200000)
   {
      Point3F rel0;
      m_mul(aimCenter, getInvTransform(), &rel0);
      TMat3F node = obj594->xformAt(nodeIndex);
      node.inverse();
      m_mul(rel0, node, &rel);
   }
   else
   {
      m_mul(aimCenter, getInvTransform(), &rel);
      rel -= obj594->xformAt(nodeIndex).p;
   }
   rel.normalize();
   m_cross(Point3F(1, 0, 0), rel, &c1);
   c1.normalize();
   m_cross(rel, c1, &c2);
   RMat3F rm;
   rm.flags = -1;
   rm.setRow(0, c2);
   rm.setRow(1, rel);
   rm.setRow(2, c1);
   EulerF e;
   rm.angles(&e);
   setAimFromVector((Point3F *)&e);
   updateAimVector();
   setMaskBits(0x20);
}
