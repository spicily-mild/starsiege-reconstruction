// Reconstruction (partial file p3 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x4262a4-0x426310: exact run of 0x4262a4.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x4262a4 (as vehicleOrders.h: follow an object, formation maneuver 7)
void Navigator::followObject(SimObject *obj, void *zone, int idx)
{
   BitSet32 t = obj->getType();
   if (!(t & 0x200))
   {
      moveToObject(obj, &((ManeuverZone *)zone)->spot[idx], 0);
      setManeuver(7);
   }
   else
   {
      tgt.zone98 = (ManeuverZone *)zone;
      tgt.target7c = obj;
      tgt.unk94 = idx;
      sub_4261d0();
      setManeuver(7);
   }
}
