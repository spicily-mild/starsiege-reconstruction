// Reconstruction (private header of vehicle_m3*.cpp = the part of the Vehicle file A between 0x46d6c4 and 0x4701c4; nothing else includes it). Everything here is a GUESS
// (0.1-0.3) read off the retail 1.000 code at the offsets named (matcher veh8, 2026-11-21). Extends vehicle_m2.h without moving a member.
#ifndef _VEHICLE_M3_H_
#define _VEHICLE_M3_H_
#include "vehicle_m2.h"
// inline in retail (veh8 GUESS name; 0x46fd84 passes the two side bytes as arguments): the side bits `b` are not in the hostile set of the side `a` (neither may be 0)
inline bool isAllied(char a, char b)
{
   if (a == 0 || b == 0)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) == 0;
}
// inline in retail (GUESS name; as vehicle_m1.cpp): the side bits `b` are hostile to the side `a` (neither may be 0)
inline bool isHostile(char a, char b)
{
   if (a == 0 || b == 0)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}
// inline in retail (veh8 GUESS names; 0x46eed0 shows the two coordinates and the difference in stack temporaries, three times): the two floats are nearer than 1e-6
inline bool coordNear(float a, float b)
{
   float d = a - b;
   return d * d < 1e-12f;
}
inline int posNear(const Point3F &a, const Point3F &b)
{
   return coordNear(a.x, b.x) && coordNear(a.y, b.y) && coordNear(a.z, b.z);
}
#endif
