// Reconstruction (partial file p34 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42b460, 0x298 B). Names are GUESSES.
// The step of maneuver 3 (Ram; jump table of 0x42a728), a small state machine on man.unkE8: 0 sets the avoid mode (+0xa4 = 1, +0xac = 2), the
// goal mode 3 and clears fl194.unk194; 1 waits for `first` then restarts state 0; 2 stores a deadline (now + 5.0 s at +0xec), turns toward the
// target (unk68 = -atan2 of the planar offset, 0 when it is under 1e-6) and goes to state 3 with +0xac = 4; 3 either keeps turning toward the target
// until the deadline, or posts one LocalNavigationArrivedEvent (0x455, as in 0x42923c) and returns to state 0.
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"
#include <m_trig.h>

// GUESS 0.2: an inline helper with a by-value float (retail copies d.x and d.y to the frame and compares their squares with 1e-12)
static inline bool nearZero(float v) { return v * v < 1e-12f; }

void Navigator::sub_42b460(bool first)
{
   switch (man.unkE8)
   {
   case 0:
      tgt.pos80.set(0.0f, 0.0f, 0.0f);
      avoid.unkA4 = 1;
      avoid.unkAc = 2;
      goal.unk54 = 3;
      man.unkE8 = 1;
      fl194.unk194 = false;
      break;
   case 1:
      if (first)
      {
         man.unkE8 = 0;
         sub_42b460(false);
      }
      break;
   case 2:
      {
      float now = self.vehicle->getManager()->getCurrentTime();
      man.unkEc = now + 5.0f;
      man.unkE8 = 3;
      Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
      d -= self.vehicle->getTransform().p;
      if (nearZero(d.x) && nearZero(d.y))
         goal.unk68 = 0;
      else
         goal.unk68 = -m_atan(d.y, d.x);
      avoid.unkA4 = 1;
      avoid.unkAc = 4;
      man.unkE8 = 3;
      unk00 = -1.0f;
      }
      break;
   case 3:
      if (self.vehicle->getManager()->getCurrentTime() > man.unkEc)
      {
         LocalNavigationArrivedEvent ev(st170.unk178);
         self.vehicle->processEvent(&ev);
         man.unkE8 = 0;
      }
      else
      {
         Point3F d = ((SimMovement *)tgt.target)->getTransform().p;
         d -= self.vehicle->getTransform().p;
         goal.unk68 = -m_atan(d.y, d.x);
         avoid.unkA4 = 1;
         avoid.unkAc = 4;
      }
      break;
   }
}
