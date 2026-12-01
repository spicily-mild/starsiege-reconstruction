// Reconstruction (retail 1.000), Starsiege-only: PART 1 of the object-helper file esShapeInstance2.cpp (bounds and evidence there), retail 0x4bcff4-0x4bd0d0 (zoneClassOf, targetWeapons). Names are GUESSES (0.2).
#include "esShapeInstance_p.h"
#include "simCollision.h"
#include "simContainer.h"

// 0x4bcff4 (as vehicleOrders.h zoneClassOf)
int zoneClassOf(SimObject *obj)
{
   TargetObj *o = (TargetObj *)obj;
   {
      if (!o->getType().test(0x10000))
         return -1;
   }
   {
      if (o->getType().test(0x200))
         return o->count31c;
   }
   if (o->getType().test(0x1000))
      return o->int758;
   return 0;
}

// 0x4bd058 (GUESS name targetWeapons 0.2)
int targetWeapons(SimObject *obj)
{
   TargetObj *o = (TargetObj *)obj;
   if (!o->getType().test(0x10000))
      return 0;
   if (o->getType().test(0x200))
   {
      WeaponsRef *w = o->weapons318;
      if (w && w->mounts)
         return (int)w;
      else
         return 0;
   }
   else if (o->getType().test(0x800000))
      return o->intfa0;
   else
      return 0;
}

