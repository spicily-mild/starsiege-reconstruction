// Reconstruction (partial file p24 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): maneuverName 0x42d078 (retail 0x42d078-0x42d0e0).
// Read aiManeuver.cpp for the file bounds. Names are GUESSES (0.4). Evidence: the jump table 0x42d08a (ids 0..7) and the strings No Maneuver (0),
// StraightIn, Snipe, Ram, Strafe, Flank, Circle, Formation (7), "?" above 7.
#include "aiManeuver_p.h"

// 0x42d078
const char *Navigator::maneuverName()
{
   switch (man.maneuver)
   {
      case 1: return "StraightIn";
      case 2: return "Snipe";
      case 3: return "Ram";
      case 4: return "Strafe";
      case 5: return "Flank";
      case 6: return "Circle";
      case 7: return "Formation";
      case 0: return "No Maneuver";
      default: return "?";
   }
}
