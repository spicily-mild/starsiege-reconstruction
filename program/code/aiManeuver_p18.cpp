// Reconstruction (partial file p18 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a728. GUESS name 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence.
#include "aiManeuver_p.h"
#include <m_trig.h>

// 0x42a728 (GUESS: run the per-maneuver state machine of the current maneuver +0xe4; the maneuver names are the strings of 0x42d078)
void Navigator::sub_42a728()
{
   switch (maneuver)
   {
   case 1:
      sub_42af98();
      return;
   case 2:
      sub_42af78();
      return;
   case 3:
      sub_42b460();
      return;
   case 4:
      sub_42c480();
      return;
   case 5:
      sub_42b700();
      return;
   case 6:
      sub_42cb64();
   }
}

// 0x42a77c (GUESS: angle between the vehicle's forward direction and the direction to target7c... retail reads +0x78 `target`, planar (z cleared); 0 when on top of it)
float Navigator::sub_42a77c()
{
   const Point3F *p = &vehicle->getTransform().p;
   Point3F row;
   vehicle->getTransform().getRow(1, &row);
   row.z = 0.0f;
   const Point3F *tp = &((SimMovement *)target)->getTransform().p;
   Point3F d = *tp;
   d -= *p;
   d.z = 0.0f;
   if (d.x == 0.0f && d.y == 0.0f)
      return 0.0f;
   d.normalizef();
   float c0 = m_dot(d, row);
   float c = c0 >= 1.0f ? 1.0f : (c0 <= -1.0f ? -1.0f : c0);
   return m_acos(c);
}
