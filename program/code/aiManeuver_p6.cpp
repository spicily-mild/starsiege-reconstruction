// Reconstruction (partial file p6 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42a4b4-0x42a4f4: exact run of 0x42a4b4.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x42a4b4 (as vehicle_p.h: told that an object is gone)
void Navigator::sub_42a4b4(SimObject *obj)
{
   if (obj == tgt.target)
   {
      tgt.target = 0;
      unk00 = 0;
      unk04 = 0;
      sub_4294b8(5, false);
      man.maneuver = 0;
      avoid.unkAc = 0;
      avoid.unkA4 = 0;
   }
}
