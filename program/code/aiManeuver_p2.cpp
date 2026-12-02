// Reconstruction (partial file p2 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x4260cc-0x4260ec: exact run of 0x4260cc.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x4260cc (GUESS: clear the steering outputs)
void Navigator::sub_4260cc()
{
   unk04 = 0;
   unk00 = 0;
   goal.unk50 = false;
   avoid.unkBC = false;
   avoid.unkB0 = 0;
}
