// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a298c-0x4a2b85 and the literal
// "Herc::friction" 0x6c7c17, since 2026-12-05, 185th). A contiguous run of the exact functions of herc_p2.cpp (read that file for the bounds and
// the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include "console.h"
#include "code/vehicleCollImg_q.h"   // VehicleCollisionImage::setup 0x46d460 (was Sub518::sub_46d460, stand-in, 2026-12-04)

// 0x4a298c (GUESS 0.3; Tank twin 0x432790; the string "Herc::friction" names it): set up the physics of the vehicle from its definition:
// bounding box from the shape's sphere, movement flags, the friction from the console variable "Herc::friction" (default 2.0), the mass,
// the collision mask (none on a ghost); the vehicle enters the container of the manager
extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (GUESS 0.2: a container of the manager, by id)
void Herc::sub_4a298c()
{
   // 185th: def read through the member each time (a local `VehicleDef *d = def;` gives lea for &d->pos48; retail has mov esi,edi / add esi,0x48)
   ((VehicleCollisionImage *)&sub518)->setup(obj594, SimGame::get()->getManager(SimGame::SERVER) == manager, def->pos48, def->unk54);
   float r = obj594->getShape().fRadius;
   Point3F c = obj594->getShape().fCenter;
   boundingBox.fMin.set(-r, -r, -r);
   boundingBox.fMin += c;
   boundingBox.fMax.set(r, r, r);
   boundingBox.fMax += c;
   flag300 = 0;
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
   coefficient.friction = Console->getFloatVariable("Herc::friction", 2.0f);
   coefficient.mass = def->unk58;
   SimContainer *z = 0;
   findObject(manager, 7, z)->addObject(this);
   unkCf4 = 0;
   vCf8.set();
   unkD04.set(0, 0, 1.0f);
}
