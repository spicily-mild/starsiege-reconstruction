// Reconstruction (partial file p9 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42d834-0x42d880: exact run of 0x42d834.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x42d834
void Navigator::sub_42d834(bool b)
{
   if ((vehicle == 0 || vehicle->orderFlags.test(0x200)) && b != unk197)
   {
      unk197 = b;
      f17c = 0;
      if (maneuver == 4 && b)
         unkFc = 1.0f;
   }
}
