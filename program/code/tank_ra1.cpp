// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x430cc4-0x430df4: getEyePosition). A function of
// tank_p2.cpp (read that file for the bounds and evidence; all names are GUESSES, see tank_p.h). Exact with a named Point3F local for the
// return value (the retail frame keeps the temporary above the matrix).
#include "tank_p.h"
#include <m_mul.h>

// 0x430cc4 (vtable slot 72, scripting-table name getEyePosition): the second row of the vehicle transform turned by the turret angle
Point3F Tank::getEyePosition()
{
   TMat3F tm = xform;
   tm.preRotateZ(unkC88);
   Point3F r;
   r.x = tm.m[1][0]; r.y = tm.m[1][1]; r.z = tm.m[1][2];
   return r;
}
