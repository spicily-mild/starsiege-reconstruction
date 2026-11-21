// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x430cc4-0x430df4: slot 72, getEyePosition). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x430cc4 (vtable slot 72, scripting-table name getEyePosition): the second row of the vehicle transform turned by the turret angle
Point3F Tank::getEyePosition()
{
   TMat3F tm = xform;
   tm.preRotateZ(unkC88);
   return Point3F(tm.m[1][0], tm.m[1][1], tm.m[1][2]);
}
