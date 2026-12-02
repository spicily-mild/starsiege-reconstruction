// Reconstruction (DRAFT partial file p17 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x426ca4. GUESS names 0.2.
// 0x426ca4 is 94.0% strict as this file stands (measured 2026-12-02, before and after the header took its ten structs; 98.9% was an earlier state) (retail loads Vehicle::def twice, eax for the maxForPosVel divide and ecx for maxRVDelta/maxRVSlow; every spelling tried gives one load or a spill).
#include "aiManeuver_p.h"
#include <math.h>

// 0x426ca4 (GUESS: turn toward the heading unk68: unk04 = steering -1..1 from the heading error and the vehicle's speed/limits;
// when already aligned (and b false) it stops (maneuver 3) or calls sub_4294b8(4, true). v is the stack parameter; no ecx parameter (retail's callers do not set it).)
void Navigator::sub_426ca4(bool b, float v)
{
   float hd = tmatHeading((TMat3F *)&self.vehicle->getTransform());
   float h = hd - goal.unk68;
   if (h < -M_PI)
      h = 6.2831855f + h;
   else if (h > M_PI)
      h -= 6.2831855f;
   if ((h > 0.0f ? h : -h) <= 0.017453292f && !b)
   {
      if (man.maneuver == 3)
         unk04 = 0.0f;
      else
         sub_4294b8(4, true);
   }
   else
   {
      float t = -(h / v);
      Vehicle *veh = self.vehicle;
      float r;                              // declared before f: retail's slots (r [ebp-0x14], f [ebp-0x18]) and no spill
      VehicleDefinition *d = veh->def;      // a pointer VARIABLE gives retail's second load of the definition (ecx); retail loads it AFTER the |speed| test (open)
      float f = ((veh->speed504 > 0.0f ? veh->speed504 : -veh->speed504) / veh->def->maxForPosVel * d->maxRVDelta + d->maxRVSlow) * veh->part374.f14;
      r = f < 1.7453293f ? f : 1.7453293f;
      if (r == 0.0f)
         unk04 = 0.0f;
      else
      {
         unk04 = t / r;
         float u = unk04;
         unk04 = u >= 1.0f ? 1.0f : (u <= -1.0f ? -1.0f : u);
      }
      if (man.maneuver != 3)
         unk00 = 0.0f;
   }
}
