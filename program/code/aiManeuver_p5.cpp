// Reconstruction (partial file p5 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x429478-0x4294e8: exact run of 0x429478, 0x4294b8.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x429478 (GUESS 0.2: when the last update is old enough, run the next step)
void Navigator::sub_429478()
{
   float now = self.vehicle->getManager()->getCurrentTime();
   float d = now - avoid.unkC4;
   if (d >= 3.0f)
      sub_427d30();
}

// 0x4294b8
void Navigator::sub_4294b8(int a, bool b)
{
   avoid.unkB4 = false;
   avoid.unkA8 = avoid.unkA4;
   avoid.unkA4 = a;
   if (b)
      sub_429e54(0, avoid.unkCc + 1);
}
