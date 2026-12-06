// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x4324f0-0x43296c: slot 58; sub_432790 since 2026-12-05, 185th). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>
#include <m_mul.h>
#include "code/vehicleCollImg_q.h"   // VehicleCollisionImage::setup 0x46d460 (was Sub518::sub_46d460, stand-in, 2026-12-04)

// 0x4324f0 (vtable slot 58, GUESS 0.2): turn a world-space vector into the turret's frame: rotate it by the inverse vehicle rotation, then by
// the inverse of the turret turn, and keep the result at +0x648 (normalised); the net object is marked for an update
void Tank::vfunc58(const Point3F *v)
{
   Point3F out;
   float a = unkC88;
   EulerF e;
   e.x = 0;
   e.y = 0;
   e.z = a;
   RMat3F rm;
   e.makeMatrix(&rm);
   rm.inverse();
   m_mul(*v, RMat3F(getInvRotation()), &out);
   m_mul(out, rm, &v648);
   v648.normalizef();
   setMaskBits(0x20000);
}

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (GUESS 0.2: a container of the manager, by id)
// 0x432790 (GUESS 0.3): set up the physics of the vehicle from its definition: bounding box from the shape's sphere, movement flags, mass,
// the collision mask (none on a ghost); the vehicle enters the container of the manager
void Tank::sub_432790()
{
   // 185th: def read through the member each time (a local `VehicleDef *d = def;` gives lea for &d->pos48; retail has mov esi,edi / add esi,0x48)
   ((VehicleCollisionImage *)&sub518)->setup(obj594, SimGame::get()->getManager(SimGame::SERVER) == manager, def->pos48, def->unk54);
   float r = obj594->getShape().fRadius;
   Point3F c = obj594->getShape().fCenter;
   boundingBox.fMin.set(-r, -r, -r);
   boundingBox.fMin += c;
   boundingBox.fMax.set(r, r, r);
   boundingBox.fMax += c;
   flags.set(1);
   flags.clear(4);
   flags.set(2);
   flags.set(0x10);
   coefficient.drag = 1.0f;
   if (isGhost())
      collisionMask = 0;
   else
   {
      collisionMask = 0x3a16;
      forceMask |= 1;
   }
   setMass(def->unk58);
   SimContainer *z = 0;                  // 185th: a named null gives retail's xor eax,eax / mov ecx,eax (quirk C45; Herc twin)
   findObject(manager, 7, z)->addObject(this);
   vCbc.set();
   unkCe0 = -1000.0f;
   vCc8.set(0, 0, 1.0f);
}
