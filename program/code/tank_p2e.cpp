// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x4324f0-0x432790: slot 58). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>
#include <m_mul.h>

// 0x4324f0 (vtable slot 58, GUESS 0.2): turn a world-space vector into the turret's frame: rotate it by the inverse vehicle rotation, then by
// the inverse of the turret turn, and keep the result at +0x648 (normalised); the net object is marked for an update
void Tank::vfunc58(const Point3F *v)
{
   Point3F out;
   float a = unkC88;
   EulerF e;
   e.x = 0;
   e.y = 0;
   e.z = a;
   RMat3F rm;
   e.makeMatrix(&rm);
   rm.inverse();
   m_mul(*v, RMat3F(getInvRotation()), &out);
   m_mul(out, rm, &v648);
   v648.normalizef();
   setMaskBits(0x20000);
}
