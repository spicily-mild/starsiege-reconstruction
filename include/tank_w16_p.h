// Reconstruction (private header of tank_w16*.cpp, Tank 0x4316a4: the slot-46 collision body; nothing else includes it). Names GUESSES (0.2-0.3).
// Evidence (tankw16, 2026-12-05): sources.py Tank/Vehicle showed tank_p.h/tank_w7_p.h (W7Tank::sub_4316a4 is the declared name of this address; the swapped
// slot-46 thunk 0x42df24 calls it) and the Herc twin herc_w14_p1.cpp (Herc::processCollision 0x4a1c24, same shape). Members of tank_p.h that sit in
// its pad zones are read through view structs at the real offsets (REQUEST below); the Vehicle members 0x475dc0/0x475220/0x4757d4 and
// Navigator::sub_42a1e0 are free stand-ins here (this first), as vehicle_p.h/herc_w14_p.h declare them as members.
// REQUEST (tank_p.h): Vehicle: `char flag21c` at +0x21c (pad218), `char flag300` at +0x300 and `Point3F prevVel` at +0x304 (pad2fe..0x310);
//   members Vehicle::sub_475dc0(const Point3F*, int, float, float), Vehicle::sub_475220(SimObject*, const Point3F*) (vehicle_p.h has Vehicle* for the
//   first arg), Vehicle::sub_4757d4(Obj604*, const Point3F*, char); Navigator::sub_42a1e0(SimObject*) (aiManeuver_p.h).
#ifndef _TANK_W16_P_H_
#define _TANK_W16_P_H_
#include "tank_w7_p.h"
#include <m_mul.h>

struct W16Veh { char pad00[0x21c]; char flag21c; char pad21d[0x300 - 0x21d]; char flag300; char pad301[3]; Point3F prevVel; };   // Vehicle +0x21c, +0x300, +0x304
inline W16Veh *w16v(W7Tank *t) { return (W16Veh *)t; }
// the collision image of the movement info and of an entry (as herc_w14_p.h W14Image: +0x10 a TMat3F, +0x4c a shape block with the local centre at +0x44)
struct W16ImgShape { char pad[0x44]; Point3F center; };
struct W16Image { char pad0[0x10]; TMat3F xf; char pad1[0x4c - 0x10 - sizeof(TMat3F)]; W16ImgShape *shape; };
struct W16ShapeInner { float f0, f4; };
struct W16ShapeInst { char pad[0x70]; W16ShapeInner *inner; };   // ESShapeInstance (Vehicle +0x594): +0x70 -> block whose +4 is a radius-like float
void w16_sub_475dc0(W7Tank *t, const Point3F *p, int id, float radius, float dmg);   // 0x475dc0 (Vehicle member in retail)
void w16_sub_475220(W7Tank *t, SimObject *other, const Point3F *hit);                // 0x475220
void w16_sub_4757d4(W7Tank *t, SimObject *other, const Point3F *p, char applyDamage);// 0x4757d4
void w16_sub_42a1e0(Navigator *n, SimObject *obj);                                   // 0x42a1e0 (Navigator member in retail)
#endif
