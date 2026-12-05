// Reconstruction (private header of tank_w7*.cpp, the Tank hull-collision chain of retail 1.000, 0x42dafc-0x42e960; nothing else includes it).
// A Tank member cannot be added (tank_p.h is shared and not edited in this run: REQUEST below), so the functions of this chain that are not
// declared in tank_p.h are members of W7Tank, a class derived from Tank without data members or virtuals (same layout; the object is a Tank, the
// functions are reached by a down-cast of `this`). Derived, so that the protected SimMovement members (flags, coefficient, lVelocity,
// aVelocity, transform) are reachable as in retail. All names are GUESSES (0.2-0.3).
// REQUEST (tank_p.h): `bool hullContact(CollisionBox...)` ... the members below of W7Tank, as Tank members: hullContact 0x42dafc,
// processCollision-like slot 46 body 0x42df2c, halfExtent 0x42e070, setupFriction 0x42e15c; and the virtual at slot 46 (0x42df24 = a 5-byte thunk to 0x4316a4).
#ifndef _TANK_W7_P_H_
#define _TANK_W7_P_H_
#include "tank_p.h"
#include <m_dot.h>
#include <m_collision.h>

// What Vehicle +0x564 (inside Sub518's unnamed tail: sub518 +0x4c) points to, from 0x42dafc: a Point3F at +0x44 and a float limit at +0x50.
struct HullRec { char pad00[0x44]; Point3F v44; float limit50; };
struct Sub518Tail { char pad00[0x4c]; HullRec *rec; };      // Sub518 (+0x518) viewed at +0x4c = Vehicle +0x564

class SimDamageEvent;   // simEv.h / esDamage.h (the damage event 0x4740c8 applies)
class W7Tank : public Tank
{
public:
   Point3F *halfExtent(Point3F *out);                                  // 0x42e070
   bool     hullContact(TMat3F *c, const Point3F *n, float d);   // 0x42dafc (c: the starting transform of the step; n, d: a plane in world space)
   bool     alwaysTrue();                                              // 0x42df1c (GUESS 0.1: no caller found; mov al,1; ret)
   void     emptyHook();                                               // 0x42df20 (GUESS 0.2: empty; 0x42e37c calls it right after copying xform)
   bool     slot46(SimMovement::MovementInfo *info);                   // 0x42df24 (vtable slot 46 body: forwards to 0x4316a4)
   bool     sub_4316a4(SimMovement::MovementInfo *info);               // 0x4316a4 (not written here: Tank processCollision body, GUESS 0.3)
   // Stand-ins for members tank_p.h's Vehicle/Damage lack (REQUEST: add them there, then tank_w7_p4.cpp calls them as members and these go):
   // Damage::adjustAll(bool, float) 0x462e44 on obj234 (esDamage.h), Vehicle::sub_4740c8(SimDamageEvent *) 0x4740c8 (vehicle_p.h),
   // Vehicle::placeAtDropPointCaller() 0x46cdc0 (vehicle_vm_p.h).
   bool     adjustAllW7(bool flag, float amount);
   char     sub_4740c8(SimDamageEvent *ev);
   void     placeAtDropPointCaller();
   bool     surfaceLoop(SimMovement::MovementInfo *info);             // 0x42df2c
   float    setupFriction();                                           // 0x42e15c
   bool     ghostFlag() { return flags5d8.test(1); }   // +0x5d8 bit 0 (GUESS: Vehicle flags5d8)
   HullRec *hullRec() { return ((Sub518Tail *)&sub518)->rec; }
};
#endif
