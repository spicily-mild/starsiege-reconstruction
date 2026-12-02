// Reconstruction (partial file p18 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a728-0x42a890 (both functions SAME-SHAPE
// by strict try_func.py since 2026-12-02; before that register-only 88.2% and 63.3%). GUESS names 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence.
// What decided 0x42a728 (lead, 2026-12-02): its two callers load dl before the call (0x429256 `mov dl,1`, 0x429f43 `xor edx,edx`) and three of
// the steps store dl at entry (0x42a890, 0x42c480, 0x42b700): the switch hands a bool on to every step. With the argument live in edx the
// switch value goes to ecx, as in retail; the calls themselves need no instruction.
// What decided 0x42a77c: no named pointers at all (`Point3F d = target's p; d -= vehicle's p;` with both transforms spelled out: the vehicle
// load is shared with getRow's and its +0xbc is formed first, as in retail), and acos() called directly (m_acos's by-value float is one
// more stack slot).
#include "aiManeuver_p.h"
#include <m_trig.h>

// 0x42a728 (run the step of the current maneuver +0xe4: 1 StraightIn, 2 Snipe, 3 Ram, 4 Strafe, 5 Flank, 6 Circle (the strings of
// 0x42d078); 0 No Maneuver and 7 Formation have no step)
void Navigator::sub_42a728(bool first)
{
   switch (man.maneuver)
   {
   case 1:
      sub_42af98(first);
      return;
   case 2:
      sub_42af78(first);
      return;
   case 3:
      sub_42b460(first);
      return;
   case 4:
      sub_42c480(first);
      return;
   case 5:
      sub_42b700(first);
      return;
   case 6:
      sub_42cb64(first);
   }
}

// 0x42a77c (GUESS 0.3: the angle between the vehicle's forward direction and the direction to `target` (+0x78), both in the plane (z cleared);
// 0 when on top of it)
float Navigator::sub_42a77c()
{
   Point3F row;
   self.vehicle->getTransform().getRow(1, &row);
   row.z = 0.0f;
   Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
   d -= self.vehicle->getTransform().p;
   d.z = 0.0f;
   if (d.x == 0.0f && d.y == 0.0f)
      return 0.0f;
   d.normalizef();
   float c0 = m_dot(d, row);
   float c = c0 >= 1.0f ? 1.0f : (c0 <= -1.0f ? -1.0f : c0);
   return acos(c);
}
