// Reconstruction (vehw9 part of the Vehicle file A, Starsiege-only; retail 1.000 0x470894-0x471364: vehicleAimStep alone). Names are GUESSES.
// Bounds: the range lies inside Vehicle file A (0x4679ec-0x47ae00, vehicle_m2.cpp head). Function 0x470894 ends at 0x47135e, its two float constants (0x471360, 0x471364: 1e-?, 1.0)
// follow it in _TEXT; it is called through the free name vehicleAimStep (herc_p1a.cpp, flyer_ub6.cpp). The literal at 0x6c6001 belongs to explode (0x4728fc), not here.
// 0x470894 (GUESS 0.2): per-step control update: aimed fire (current weapon's aim point, rotated into the shape node's frame, as angles scaled by the stick range,
// clamped) when the aim block's flag is set, else the two control axes scale the stick range.
#include "vehicle_w9_p.h"
#include <string.h>
#include <stdlib.h>
#include <m_base.h>
#include <m_trig.h>
#include <m_euler.h>
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>

// inline in retail (GUESS name): clamp to [-lim, lim]
static inline float clampTo(float v, float lim)
{
   if (v >= lim)
      return lim;
   if (v <= -lim)
      return -lim;
   return v;
}

void vehicleAimStep(Vehicle *v)
{
   if (v->flags5d8.test(0x10))
      return;
   if (v->aimBlock.d6a)
   {
      Weapon *w = v->weapons->getCurrentWeapon();
      if (!w)
         return;
      AimServer9 *srv = reinterpret_cast<AimServer9 *>(dynamic_cast<Net::PacketStream *>(v->getManager()->findObject(0x800)));
      AimPing9 *ping = srv->ping;
      float t = (float)((unsigned)(srv->base9bc + ping->val10) / 2000);
      Point3F aim;
      Point3F p1;
      Point3F c2;
      Point3F rel;
      Point3F c1;
      if (static_cast<AimWeapon9 *>(w)->aimPoint(v, v->unk604, &aim, t, 2))
      {
         TMat3F tm1 = v->xform;
         tm1.inverse();
         TMat3F tm2 = v->obj594->xformAt(v->nodeIndex);
         tm2.inverse();
         m_mul(aim, tm1, &p1);
         m_mul(p1, tm2, &rel);
         rel.normalize();
         m_cross(Point3F(1.0f, 0.0f, 0.0f), rel, &c1);
         c1.normalize();
         m_cross(rel, c1, &c2);
         RMat3F rm;
         rm.flags = 3;
         rm.setRow(0, c2);
         rm.setRow(1, rel);
         rm.setRow(2, c1);
         EulerF e;
         rm.angles(&e);
         v->aimVec.x = e.x * v->v450.x / v->aimBlock.b.x;
         v->aimVec.z = e.z * v->v450.z / v->aimBlock.b.z;
         v->aimVec.x = clampTo(v->aimVec.x, v->v450.x);
         v->aimVec.z = clampTo(v->aimVec.z, v->v450.z);
         return;
      }
   }
   Axis *ax = v->axisD;
   v->aimVec.x = ax->sub_466f3c() * ax->scale * v->v450.x;
   ax = v->axisC;
   v->aimVec.z = ax->sub_466f3c() * ax->scale * v->v450.z;
}
