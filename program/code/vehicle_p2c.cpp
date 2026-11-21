// Reconstruction (part c of the Vehicle file B, Starsiege-only; retail 1.000 0x47e534-0x47e648: an angle helper and the aim vector set-up; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include "simCollision.h"
#include "simContainer.h"

// 0x47e534 (GUESS name wrapAngle): brings an angle into -PI..PI
float wrapAngle(float a)
{
   if (a > 3.14159265358979323846)
      a -= 6.2831855f;
   else if (a < -3.14159265358979323846)
      a = 6.2831855f + a;
   return a;
}

// a clamp to -lim..lim (retail shows it inlined with by-value parameters, GUESS)
static inline float clampTo(float v, float lim)
{
   if (v >= lim)
      return lim;
   if (v <= -lim)
      return -lim;
   return v;
}

// 0x47e588 (vtable slot 70, scripting-table name Vehicle::setAimFromVector): the aim angles from a direction, scaled by the limits, clamped to them
void Vehicle::setAimFromVector(const Point3F *v)
{
   aimVec.x = (v->x * v450.x) / aimBlock.b.x;
   aimVec.z = (v->z * v450.z) / aimBlock.b.z;
   aimVec.x = clampTo(aimVec.x, v450.x);
   aimVec.z = clampTo(aimVec.z, v450.z);
}
