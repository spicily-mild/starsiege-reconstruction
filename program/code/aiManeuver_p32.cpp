// Reconstruction (partial file p32 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x42923c, 0x230 B, ret 4: one stack float that
// the body never reads). Names are GUESSES. The step of avoid mode 4 (case 4 of the switch in 0x429e54; name GUESS 0.2 `arriveStep`): maneuvers
// other than 0 and 7 are handed to 0x42a728(true); mode 2 turns toward the target's heading (+ the zone value for Formation) and goes to mode 4;
// otherwise it measures how far the goal still lies along the vehicle's velocity and either keeps going (unk00 = clamped goal/ratio speed) or,
// when done, stops, switches mode (0x4294b8(5, false)) and posts one LocalNavigationArrivedEvent 0x455 (same stack-built form as in 0x429e54).
#include "aiManeuver_p.h"
#include "aiManeuverEv_p.h"
#include <m_dist.h>

void Navigator::sub_42923c(float dt)
{
   if (man.maneuver != 0 && man.maneuver != 7)
   {
      sub_42a728(true);
      return;
   }
   if (avoid.unkAc == 2)
   {
      goal.unk68 = tmatHeading((TMat3F *)&((SimMovement *)tgt.target)->getTransform());
      if (man.maneuver == 7)
         goal.unk68 = tgt.zone98->value[tgt.unk94] + goal.unk68;
      avoid.unkB0 = 2;
      avoid.unkAc = 4;
      sub_4294b8(1, true);
      return;
   }
   bool done = false;
   if (fl194.unk194)
   {
      Point3F d = goal.unk50 ? goal.pos58 : goal.pos44;
      d -= self.vehicle->getTransform().p;
      if (m_dot(d, self.vehicle->getLinearVelocity()) <= 0.0f)
         done = true;
      else
      {
         if (goal.unk64 > 0.0f && st170.f170 > 0.0f)
         {
            unk00 = goal.unk64 / st170.f170 * st170.unk174;
            float v = unk00;
            unk00 = v >= 1.0f ? 1.0f : (v <= -1.0f ? -1.0f : v);
         }
         else
            unk00 = 0;
         if (unk00 < self.f40)
            done = true;
      }
   }
   else
      done = true;
   if (avoid.unkB0 != 0)
      avoid.unkAc = avoid.unkB0;
   if (done)
   {
      if (fl194.unk194)
         unk00 = 0;
      unk04 = 0;
      sub_4294b8(5, false);
      if (man.maneuver != 7 && (avoid.unkAc != 2 || !tgt.unk9c))
      {
         LocalNavigationArrivedEvent ev(st170.unk178);
         self.vehicle->processEvent(&ev);
         tgt.unk9c = true;
      }
   }
}
