// Reconstruction (partial file p13 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): exact run of 0x426710, 0x4267e8 (retail 0x426710-0x42686c).
// Read aiManeuver.cpp for the file bounds and the evidence. All names are GUESSES 0.2.
#include "aiManeuver_p.h"

// 0x426710 (GUESS: *len = speed of the vehicle, *t = a distance-like value from it and the vehicle's component factors; 9999 when the divisor is 0)
void Navigator::sub_426710(float *len, float *t)
{
   *len = self.vehicle->getLinearVelocity().lenf();
   float d = self.vehicle->part374.calc(*len);
   if (d == 0.0f)
      *t = 9999.0f;
   else
      *t = -(*len * *len) / (2.0f * d);
}

// 0x4267e8 (GUESS: unk64 = planar distance from the vehicle to the current goal point)
void Navigator::sub_4267e8()
{
   Point3F *g = goal.unk50 ? &goal.pos58 : &goal.pos44;
   Point2F a(g->x, g->y);
   a -= *(Point2F *)&self.vehicle->getTransform().p;
   goal.unk64 = a.len();
}

