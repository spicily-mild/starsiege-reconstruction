// Reconstruction (partial file p33 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x429e54, 0x1bc B). Names are GUESSES.
// The navigator's per-tick entry (name GUESS 0.2: setGoalAndStep): stores the two arguments, then, if at least 0.1 s passed since the last step
// (+0xa0), runs the timeout check (posts a LocalNavigationTimedOutEvent 0x467, built on the stack with its inline constructor and delivered by
// a virtual call to the vehicle, slot 8 = processEvent), the 0x4267e8 update, the maneuver switch 0x42a728(false) and the avoid-mode switch
// on +0xa4 (the jump table at 0x429f7a). Events: aiManeuverEv_p.h.
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"

void Navigator::sub_429e54(int a, int b)
{
   if (b == 0)
      avoid.unkB5 = false;
   avoid.unkCc = b;
   avoid.unkC0 = a;
   float now = self.vehicle->getManager()->getCurrentTime();
   float dt = now - avoid.unkA0;
   if (dt < 0.1f)
      return;
   if (avoid.unkAc == 2)
      sub_4294e8(dt);
   if (goal.unk70 != 0.0f && goal.unk70 < now && man.maneuver != 0)
   {
      LocalNavigationTimedOutEvent ev(st170.unk178);
      self.vehicle->processEvent(&ev);
      goal.unk70 = goal.unk6c + goal.unk70;
   }
   sub_4267e8();
   if (man.maneuver != 0)
      sub_42a728(false);
   if (avoid.unkA4 == 0)
   {
      avoid.unkA0 = now;
      return;
   }
   switch (avoid.unkA4)
   {
   case 1:
      if (avoid.unkAc == 4)
         sub_426ca4(false, dt);
      else
         sub_426e54(dt);
      break;
   case 2:
      sub_4270b8(dt);
      break;
   case 3:
      sub_42752c(dt);
      break;
   case 4:
      sub_42923c(dt);
      break;
   case 5:
      avoid.unkA4 = 0;
      break;
   case 6:
      sub_429478();
      break;
   case 7:
      sub_42a018();
      break;
   }
   avoid.unkA0 = now;
}
