// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x43aba8-0x43ae28: sub_43aba8, the physics setup, 640 B).
// Twin of Tank::sub_432790 / Herc::sub_4a298c (tank_p2.cpp, herc_p2.cpp) but the collision box comes from the first object of the root node
// (ObjectInstance::getBox, as vehicle_m2c.cpp), is centred on z and stored back into the shape's bounds; the half extents go to +0xd50.
// Names GUESSES (0.2-0.3).
#include "code/flyer_vg.h"
#include "simGame.h"
#include "code/vehicleCollImg_q.h"

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (a container of the manager by id)

void Flyer::sub_43aba8()
{
   Box3F box;
   obj594->getNode(0)->fObjectList[0]->getBox(obj594, box);
   float mid = (box.fMin.z + box.fMax.z) * 0.5f;
   box.fMin.z -= mid;
   box.fMax.z -= mid;
   Box3F &sb = (Box3F &)obj594->getShape().fBounds;
   sb = box;
   obj594->fRootDeltaTransform.identity();
   halfExtent.x = (box.fMax.x - box.fMin.x) * 0.5f;
   halfExtent.y = (box.fMax.y - box.fMin.y) * 0.5f;
   halfExtent.z = (box.fMax.z - box.fMin.z) * 0.5f;
   ESShapeInstance *si = obj594;
   float rad = si->getShape().fRadius;
   ((VehicleCollisionImage *) &sub518)->setup(si, SimGame::get()->getManager(SimGame::SERVER) == manager, Point3F(0, 0, 0), rad);   // 0x46d460 VehicleCollisionImage::setup (swapped vehicle_qa.cpp; lead 161st)
   boundingBox.fMin = -halfExtent;
   boundingBox.fMax = halfExtent;
   flags.set(0x40);
   flags.set(1);
   flags.set(4);
   flags.set(2);
   flags.set(0x10);
   flagD5c = 0;
   coefficient.drag = 1.0f;
   coefficient.elasticity = 0.35f;
   coefficient.friction = 0.65f;
   if (isGhost())
      collisionMask = 0;
   else
   {
      collisionMask = 0x3a16;
      forceMask |= 1;
   }
   setMass(def->unk58);
   SimContainer *z = 0;
   findObject(manager, 7, z)->addObject(this);
}
