// Reconstruction (partial file p14 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42d0e0-0x42d16c, 0x42d0e0. GUESS names 0.2.
#include "aiManeuver_p.h"
#include <m_random.h>

extern Random aiRandom;   // retail 0x71e078 (the file's generator, default seed 0x8377; its static initialiser is 0x42d8c0, GUESS name)

// 0x42d0e0 (GUESS: pick a random delay (up to 60, or 0.3 * unk64 when that is at most 200) into unk190; false when the range is 0)
bool Navigator::sub_42d0e0()
{
   int n = (int)(goal.unk64 > 200.0f ? 60.0f : (float)(int)(goal.unk64 * 0.3f));
   if (n == 0)
      return false;
   st17c.unk190 = aiRandom.getFloat((float)n);
   return true;
}
