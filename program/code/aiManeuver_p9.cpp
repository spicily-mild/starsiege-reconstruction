// Reconstruction (partial file p9 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42d834-0x42d880: exact run of 0x42d834.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x42d834
void Navigator::sub_42d834(bool b)
{
   if ((self.vehicle == 0 || self.vehicle->orderFlags.test(0x200)) && b != fl194.unk197)
   {
      fl194.unk197 = b;
      st17c.f17c = 0;
      if (man.maneuver == 4 && b)
         man.unkFc = 1.0f;
   }
}
