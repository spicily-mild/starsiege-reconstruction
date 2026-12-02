// Reconstruction (partial file p25 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): speedModeName 0x42d698 and debugDump 0x42d6c8
// (retail 0x42d698-0x42d7ec; the 0x42d7ec-0x42d800 float literals are its constants). Read aiManeuver.cpp for the file bounds. Names are GUESSES.
// Evidence: strings Low/Medium/High/Custom/? at +0x54 (0x42d698 is a 5-way switch returning them), the format strings
// "Absolute, %s, throttle:%f, target Speed:%f, actual speed:%f" and "%s: %s, state=%c" (printf order read from the pushes: the
// maneuver name/speed name first, then the target's name string at +4, then the state letter 'A'+byte[+0xe8]); the selector is +0xac (1, 2).
#include "aiManeuver_p.h"
#include <console.h>

// 0x42d698
const char *Navigator::speedModeName()
{
   switch (goal.unk54)
   {
      case 0: return "Low";
      case 1: return "Medium";
      case 2: return "High";
      case 3: return "Custom";
      default: return "?";
   }
}

// 0x42d6c8
void Navigator::debugDump()
{
   switch (avoid.unkAc)
   {
      case 1:
      {
         Console->printf("Absolute, %s, throttle:%f, target Speed:%f, actual speed:%f", speedModeName(), (double)unk00,
                         (double)(targetSpeed() * unk00),
                         (double)self.vehicle->getLinearVelocity().len());
         break;
      }
      case 2:
         Console->printf("%s: %s, state=%c", maneuverName(), tgt.target->getName(), (char)man.unkE8 + 0x41);
         break;
   }
}
