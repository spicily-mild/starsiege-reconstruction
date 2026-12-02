// Reconstruction (partial file p29 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x426e54 (retail 0x426e54-0x427090; the
// constants 0x427090-0x4270b8: 1.7453293 (100 deg), pi, 0.0, 1 deg, 1.0, -1.0, 20 deg and one long double). GUESS name sub_426e54 0.2.
// Read aiManeuver.cpp for the file bounds. Sibling of sub_426ca4 (p17: the same steering/clamp spellings): the angle to the goal from
// sub_42686c, unkBC set when it is more than 100 degrees (and the navigator may reverse: unk14 or sub_42a30c), the turn rate unk04 = the angle
// over the stack parameter divided by the vehicle's turn limit (signed by sub_426a54), the throttle unk00 a quadratic ramp of the angle
// between 20 degrees and pi (the long double constant is 1 / (20 deg - pi)); stops (sub_4294b8(2, true)) when aligned within 1 degree.
#include "aiManeuver_p.h"

// 0x426e54
void Navigator::sub_426e54(float v)
{
   Point2F fwd, toGoal;
   float ang = sub_42686c(&fwd, &toGoal);
   if (ang > 1.7453293f && (self.unk14 || sub_42a30c()))
   {
      avoid.unkBC = true;
      ang -= 3.1415927f;
   }
   else
      avoid.unkBC = false;
   if (avoid.unkAc == 2 && !avoid.unkB6 && !goal.unk50)
   {
      sub_4294b8(2, true);
      return;
   }
   if (!((ang > 0.0f ? ang : -ang) > 0.017453292f) || !(fl194.unk194 || avoid.unkB6 || goal.unk50))
   {
      sub_4294b8(2, true);
      avoid.unkB4 = false;
      return;
   }
   float t = ang / v;
   float r, f;
   r = sub_426a54(&fwd, &toGoal) * ((f = self.vehicle->turnLimit()) < 1.7453293f ? f : 1.7453293f);
   if (r == 0.0f)
      unk04 = 0.0f;
   else
   {
      unk04 = t / r;
      float u = unk04;
      unk04 = u >= 1.0f ? 1.0f : (u <= -1.0f ? -1.0f : u);
   }
   if (!avoid.unkB4 && ang > 0.34906584f)
   {
      unk00 = (ang - 3.1415927f) * (1.0L / (0.34906584f - 3.1415927f));
      if (avoid.unkBC)
         unk00 = unk00 * unk00;
      else
         unk00 = -(unk00 * unk00);
      float u = unk00;
      unk00 = u >= 1.0f ? 1.0f : (u <= -1.0f ? -1.0f : u);
   }
   else
      unk00 = 0.0f;
}
