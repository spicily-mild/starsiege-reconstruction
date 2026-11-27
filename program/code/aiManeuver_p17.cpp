// Reconstruction (DRAFT partial file p17 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x426ca4. GUESS names 0.2.
// 0x426ca4 is 98.9% (retail loads Vehicle::def twice, eax for the f7c divide and ecx for f8c/f88; every spelling tried gives one load or a spill).
#include "aiManeuver_p.h"
#include <math.h>

// 0x426ca4 (GUESS: turn toward the heading unk68: unk04 = steering -1..1 from the heading error and the vehicle's speed/limits;
// when already aligned (and b false) it stops (maneuver 3) or calls sub_4294b8(4, true). ecx is unused in retail; v is the stack parameter.)
void Navigator::sub_426ca4(bool b, int unusedCx, float v)
{
   float hd = tmatHeading((TMat3F *)&vehicle->getTransform());
   float h = hd - unk68;
   if (h < -M_PI)
      h = 6.2831855f + h;
   else if (h > M_PI)
      h -= 6.2831855f;
   if ((h > 0.0f ? h : -h) <= 0.017453292f && !b)
   {
      if (maneuver == 3)
         unk04 = 0.0f;
      else
         sub_4294b8(4, true);
   }
   else
   {
      float t = -(h / v);
      Vehicle *veh = vehicle;
      float f = ((veh->speed504 > 0.0f ? veh->speed504 : -veh->speed504) / veh->def->f7c);
      f = (f * veh->def->f8c + veh->def->f88) * veh->part374.f14;
      float r = f < 1.7453293f ? f : 1.7453293f;
      if (r == 0.0f)
         unk04 = 0.0f;
      else
      {
         unk04 = t / r;
         float u = unk04;
         unk04 = u >= 1.0f ? 1.0f : (u <= -1.0f ? -1.0f : u);
      }
      if (maneuver != 3)
         unk00 = 0.0f;
   }
}
