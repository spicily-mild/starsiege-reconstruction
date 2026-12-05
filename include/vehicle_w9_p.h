// Private header of the vehw9 class run (2026-12-05): extras for vehicleAimStep (0x470894) and Vehicle::explode (0x4728fc). Includes vehicle_m2.h unchanged. Names are GUESSES.
#ifndef VEHICLE_W9_P_H
#define VEHICLE_W9_P_H
#include "vehicle_m2.h"
// Weapon::sub_499204 as declared in Weapon.h has the argument list (v, target, out, int, int); the retail callers 0x470894 and 0x47bd10 push the point pointer FIRST, so
// the stack arguments are pushed left to right (out, time, part): Weapon.h's list with `int zero` as `float time` (0x47bd10 pushes a literal 0 there, 0x470894 the ping time in
// seconds as a float; GUESS 0.3). REQUEST: Weapon.h sub_499204 (and simGuiHudAimRet's aimPoint) to (Vehicle*, Obj604*, Point3F *out, float time, int part).
struct AimWeapon9 : public Weapon { bool aimPoint(Vehicle *v, Obj604 *t, Point3F *out, float time, int part); };   // 0x499204
// the object the dynamic_cast to NetStats (type descriptor 0x40246c) of id 0x800 yields: +0x6c a record with a time in ms at +0x10, +0x9bc a base time (as simGuiHudAimRet_w7.cpp)
struct AimPing9 { char pad0[0x10]; int val10; };
struct AimServer9 { char pad0[0x6c]; AimPing9 *ping; char pad70[0x9bc - 0x70]; int base9bc; };
// views of Vehicle members that vehicle_p.h keeps as padding (HEADER REQUEST: name them there; raw offsets are retail's, read off 0x4728fc):
inline TMat3F &xf6d4(Vehicle *v) { return *(TMat3F *)((char *)v + 0x6d4); }   // +0x6d4 (0x34 B transform; pad6d4 in vehicle_p.h: set from node transforms by explode, identity otherwise)
inline float *key510(Vehicle *v) { return (float *)((char *)v + 0x510); }     // +0x510 (the key the +0x9c8 registry's remove() gets; pad508 in vehicle_p.h)
inline int node5c8(Vehicle *v) { return *(int *)((char *)v + 0x5c8); }        // +0x5c8, +0x5cc (two node indices, -1: none; pad5c8 in vehicle_p.h)
inline int node5cc(Vehicle *v) { return *(int *)((char *)v + 0x5cc); }
// VehicleDef +0x111 (a byte) and +0x114 (a float) that vehicle_p.h keeps as pad111 (GUESS 0.2: the hit part flies off / an extra impulse scale for the other parts)
struct VehDefW9 { char pad0[0x111]; char flag111; char pad112[2]; float impulse114; };
extern SimDebrisPartInfo vehPartInfoB[];   // 0x6c5b80 (the second table of 0x18-byte SimDebrisPartInfo entries next to vehPartInfoA 0x6c5b20; GUESS 0.2; used when the hit part is the first one)
inline int debrisIdOf(SimDebris *d) { return *(int *)((char *)d + 0x1fc); }   // SimDebris::debrisID (private in simdebris.h; retail +0x1fc)
#endif
