// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x430918-0x4309c0: slots 69 and 70, updateAimVector and setAimFromVector). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x430918 (vtable slot 69)
void Tank::updateAimVector()
{
   aimBlock.a = aimVec;
}

// 0x430940 (vtable slot 70)
void Tank::setAimFromVector(const Point3F *v)
{
   unkCb0 = v->x;
   unkCb4 = unkC88 + v->z;
   while (unkCb4 > 3.14159265358979323846)
      unkCb4 -= 6.2831855f;
   while (unkCb4 < -3.14159265358979323846)
      unkCb4 = 6.2831855f + unkCb4;
   flagCac = 1;
}
