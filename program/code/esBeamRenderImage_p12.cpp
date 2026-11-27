// Reconstruction (partial file p12 of esBeamRenderImage.cpp, retail 1.000 0x492cf8-0x492f50: ESBeam hit handler). Pass 3 (beam3, 2026-11-27e).
// File bounds: see esBeamRenderImage.cpp. Names are GUESSES (0.3). Called with a collision record (object at +4, hit block at +0x1c):
// picks the explosion id (data +0x44; +0x4c for an object of type bit 2; +0x48 for a shielded vehicle with a level above 0), on the server builds
// a SimDamageEvent (type 0x433, damage interpolated by the beam's age fraction, momentum = node velocity * (1 + data+0x68), origin = dataId
// and the target's id/team-like words) and delivers it to the object, then (client side) calls sub_492f58 0x492f58.
// The float literals 1.0f and 0.0f after the function (0x492f50/0x492f54) are the compiler's.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

void ESBeam::sub_492cf8(BeamCollision *ev)
{
   bool debris = false;
   int expId = data->expId44;
   BeamVictim *obj = ev->obj;
   BitSet32 t1 = obj->getType();
   if ((t1 & 2))
      expId = data->expId4c;
   else if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      float frac = fabs(data->f6c - ff0) * f50c / data->f6c;
      SimDamageEvent dev;
      dev.damageType = 0;
      dev.projectileId = dataId;
      dev.damageValue = frac * data->f94 + (1.0f - frac) * data->f98;
      dev.collisionInfo = (SimCollisionInfo *)ev;
      dev.origin = f9c;
      dev.mv = nodes[curNode].vel;
      float s = 1.0f + data->f68;
      dev.mv.x *= s;
      dev.mv.y *= s;
      dev.mv.z *= s;
      if (target)
      {
         if (target->getType() & 0x200)
            dev.team = target->i428;
         if (target->getType() & 0x800000)
            dev.team = target->b360;
      }
      obj->processEvent(&dev);
   }
   else
   {
      BitSet32 t2 = obj->getType();
      if ((t2 & 0x200))
      {
         if (obj->shield.getLevelFraction() > 0.0f)
            expId = data->expId48;
         else
            debris = true;
      }
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      sub_492f58(ev->hit, expId, obj ? obj->getId() : 0, debris);
}
