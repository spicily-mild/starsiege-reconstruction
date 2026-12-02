// Reconstruction (partial file p7 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42af78-0x42af98: exact run of 0x42af78.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x42af78 (maneuver 2, Snipe: GUESS)
void Navigator::sub_42af78(bool first)
{
   fl194.unk195 = true;
   goal.unk74 = 5.0f;
   sub_42a890(first, 150.0f, 350.0f);   // the bool stays in edx (lead 2026-12-02: see sub_42a728)
}
