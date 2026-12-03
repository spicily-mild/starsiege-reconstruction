// p17b: copy of vehicleOrders_p17.cpp with the real callee name (getSpeedFraction -> getPrimaryRange, via private header vehicleOrders_b.h).
// Reconstruction (partial file p17 of vehicleOrders.cpp, Starsiege-only; vehord3 2026-12-03). Retail 1.000: 0x4ace84
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the function here is an exact run.
// Navigator::attack is a __fastcall whose stack args are pushed left to right: retail passes (unk18, 120.0f), the third parameter is
// the angle (aiManeuver_p.h names it unk, vehicleOrders.h calls it range: a headers request). stricmp, not strcmp (retail calls 0x671af8).
// cx/cy copies of pt feed atan2.
#include "code/vehicleOrders_b.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ace84 (name GUESS 0.6, 2026-11-30: the 1999 method is "process": build 0249 prints "Attack::process %s:%i, form %i, slot %i, angle %f" in slot 1 of Vehicle::OrderAttack, 0x49af10; scripts/prerelease_names.py. Was update; the rename in vehicleOrders.h is a headers request)
void Vehicle::OrderAttack::update(int arg)
{
   SimObject *obj = vehicle->getManager()->findObject(target);
   if (target == 0 || (obj != 0 && !obj->getType().test(0x10000)))
      obj = 0;
   vehicle->setTarget(obj);
   if (target == 0 || obj == 0 || vehicle->getType().test(0x4000) ||
       (vehicle->def->unk110 && vehicle->getPrimaryRange() == 0.0f))
   {
      vehicle->popOrder();
      return;
   }
   char name[8];
   int idx = 0;
   int zoneSlot = vehicle->getZoneClass();
   sprintf(name, "Att%i", zoneClassOf(obj));
   for (int i = 0; i < zoneTable.size(); i++)
      if (stricmp(name, zoneTable[i].name) == 0)
         idx = i;
   if (idx == 0)
      zoneSlot = 0;
   Point3F pt = zoneTable[idx].spot[zoneSlot];
   float ang = 0;
   if (pt.x != 0 || pt.y != 0)
   {
      float cx = pt.x, cy = pt.y;
      ang = atan2(cy, cx);
   }
   if (vehicle->getId() != arg || ang != unk18)
   {
      unk18 = ang;
      vehicle->nav->attack(obj, vehicle->getId(), unk18, 120.0f);
   }
   vehicle->aiUpdateManeuver();
}
