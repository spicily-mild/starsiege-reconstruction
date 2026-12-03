// Reconstruction (private header of recon/program/code/esShapeInstance2*.cpp = the object-helper file that follows the ESShapeInstance file
// in retail 1.000, 0x4bcff4-0x4bd620; nothing else includes it). Not a 1999 header. Every name is a GUESS (0.2).
// Evidence (shapeinstanc run, 2026-12-01): 0x4bcff4..0x4bd5bc read flags at +0x48 (SimObject::type) of an object of the Vehicle/StaticShape
// family: bit 0x10000 (a "vehicle-like" object), 0x200 (Vehicle), 0x1000 (StaticShape-like, offsets of staticShape_p.h), 0x800000 (a
// third kind, the one with the team byte at +0x360; vehicle_p.h Obj604). The offsets below are the ones the seven functions read.
#ifndef _ESSHAPEINSTANCE_P_H_
#define _ESSHAPEINSTANCE_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simEv.h"
#include "tVector.h"
#include "simCollision.h"
#include "simContainer.h"
extern unsigned char hostileMask[];      // 0x71e074 (per team the hostile mask; named as vehicle_p.h does)
int sub_4194c4(char team);               // 0x4194c4 (1, 2, 4, 8 -> 0..3, else -1)
// the view of the embedded damage object at +0x234 that vehicle_p.h has (0xc0 B, one member used here; esDamage.h is the full class, not
// included: the same mangled name, and vehicle_p.h's declaration of sub_4bd0d0 differs in the (unmangled) return type)
struct Damage { char pad00[0xc0]; float getHealthFraction(int a); };

struct WeaponsRef { char pad[0x60]; int mounts; };   // object at +0x318 of a Vehicle (+0x60 read: GUESS 0.2)
struct DefRef { char pad[0xc]; char flag0c; char pad0d[0x48 - 0xd]; Point3F off48; };       // object at +0x204 (+0xc read: GUESS 0.2)
struct Pos70 { char pad[8]; Point3F v; };
struct Node5fc { char pad[0x70]; Pos70 *pos; };

// the object the helpers look at (a Vehicle, a StaticShape-like object or a type-0x800000 object; GUESS 0.2). Layout evidence: SimMovement is
// 0x1fc B (vehicleOrders.h); the members are the offsets read by 0x4bcff4-0x4bd5bc, the rest is padding.
struct TargetObj : public SimMovement
{
   char     flags1fc;                  // +0x1fc (bit 2 read for type 0x1000: GUESS 0.2)
   char     pad1fd[0x204 - 0x1fd];
   DefRef  *def204;                    // +0x204 (a Vehicle's definition record; byte +0xc read)
   char     pad208[0x20c - 0x208];
   float    f20c, f210;                // +0x20c, +0x210 (type 0x1000: the two values of the health ratio; vehicle_p.h flag20c is the byte at +0x20c of Obj604)
   char     pad214[0x234 - 0x214];
   Damage   obj234;                    // +0x234 (a Vehicle's Damage, vehicle_p.h)
   char     pad2[0x318 - 0x234 - sizeof(Damage)];
   WeaponsRef *weapons318;             // +0x318
   int      count31c;                  // +0x31c (the Vector<TargetEntry> list31c of vehicle_p.h: its count)
   char     pad320[0x360 - 0x320];
   unsigned char team360;              // +0x360 (type 0x800000)
   char     pad361[0x428 - 0x361];
   unsigned char team428;              // +0x428 (type 0x200)
   char     pad429[0x5fc - 0x429];
   Node5fc *node5fc;                   // +0x5fc
   char     pad600[0x758 - 0x600];
   int      int758;                    // +0x758 (type 0x1000)
   char     pad75c[0xfa0 - 0x75c];
   int      intfa0;                    // +0xfa0 (type 0x800000)
   bool     intact() { return !(flags1fc & 2); }   // inline in retail (GUESS name): sete/and/test
   BitSet32 getType() { return type; }   // inline in retail: the +0x48 word is copied to a stack temporary before every test
};

// the two classes whose members 0x4bd5bc calls and the Vehicle it is a member of: partial views for this file only (as vehicleOrders.h does,
// its own Vehicle; the mangled names are what matters). Offsets: Vehicle +0x604 the target object (vehicle_p.h unk604), +0x3c the id.
class StaticShape : public SimMovement { public: int findTarget(int id); };           // 0x454a54 (staticShape_p.h)
class Vehicle : public SimMovement
{
public:
   char       pad1fc[0x604 - sizeof(SimMovement)];
   TargetObj *attackTarget;            // +0x604
   int        sub_46fc80(int id);      // 0x46fc80 (vehicle_p.h: the index of an id in the vector at +0x31c, -1: none)
   int        getZoneClass();          // 0x4bd5bc (vehicleOrders.h)
};

// inline in retail (GUESS name, as vehicle_m3.h): the side bits `b` are hostile to the side `a` (neither may be 0)
inline bool isHostileTo(char a, char b)
{
   if (a == 0 || b == 0)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}
#endif
