// Reconstruction (private header of aiManeuver*.cpp = the AI pilot maneuver file of retail 1.000, 0x425c98-0x42dafc; nothing else includes it).
// Not a 1999 header: where the 1999 source declared this class is unknown. Every name is a GUESS (0.2-0.4) unless said otherwise.
// What the class is: the object at Vehicle+0x2f4 (vehicleOrders.h and vehicle_p.h call it "Navigator", GUESS 0.3; the brief called the
// file "Redbook" by mistake). It holds an AI pilot's current goal (a point or an object to follow/attack, +0x54 mode, +0xe4 maneuver 0..7:
// 0 No Maneuver, 1 StraightIn, 2 Snipe, 3 Ram, 4 Strafe, 5 Flank, 6 Circle, 7 Formation: the strings of 0x42d078) and steers its vehicle.
// LAYOUT (lead, 2026-12-02, run 1b): TEN MEMBER STRUCTS (+0x0c 0x38 self, +0x44 0x34 goal, +0x78 0x28 tgt, +0xa0 0x44 avoid, +0xe4 0x1c man,
// +0x100 0x70 st100, +0x170 0xc st170, +0x17c 0x18 st17c, +0x194 4 fl194, +0x198 2 fl198). Evidence: the constructor 0x425c98 is EXACT
// (aiManeuver_p30.cpp, strict try_func.py, 281 of 281 B) with one `memset(&member, 0, sizeof(member))` each in the order 0c, 44, 78, a0,
// 100, e4, 170, 17c, 194, 198, then the scalar stores. The addresses retail loads early (+0x44, +0x78, +0xa0, +0x17c) are those of the
// structs that hold a class with an (empty) inline constructor (Point3F pos44/pos58, pos80, unkD8; Point2F p180/p188): the implicit member
// constructor computes the address and the memset reuses it. The struct at +0x100 starts with a BitSet32, whose constructor stores the 0
// retail writes first. `group.member` compiles to the same bytes as the flat member did: all 24 swapped parts passed swap_preflight.py
// unchanged after the respelling (work log of 2026-12-02; the gate is the relink). No RTTI of its own and no virtual function: no vtable.
// The class is 0x19c bytes. What did NOT give the constructor: flat members with ten memsets of member addresses (88%), and aiman5's ten
// nested members whose inline constructors memset(this, 0, N) in offset order (52.9%: retail clears +0x100 BEFORE +0xe4, an order no
// member declaration order gives, so the clears are the constructor's body).
// Vehicle is a reduced copy (as in vehicleOrders.h): only the members this file reads, at their retail offsets (base SimMovement 0x1fc B).
// The member names of Navigator's callers (vehicleOrders.h, vehicle_p.h) are kept where they exist (clear, attack, followObject, moveToObject,
// moveToPoint, goTo, aimAt, sub_42a4b4, sub_42d834, sub_429e54); parameter orders were read from retail (Borland fastcall pushes the stack
// parameters left to right: attack's last parameter, the range, is the one at [ebp+8]).
#ifndef _AIMANEUVER_P_H_
#define _AIMANEUVER_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simEv.h"
#include "tVector.h"
#include <bitset.h>
#include <m_point.h>
#include <m_mat3.h>
#include <string.h>

float tmatHeading(TMat3F *tm);   // 0x4793e0 (as tank_p.h: the heading of a transform; GUESS 0.2)
class Navigator;
// GUESS 0.2: the probe/ray record 0x427ca0 fills (+0xc: a Point3F), passed on to 0x428668
struct NavRay { Point3F start; Point3F p; };
// aiman8 GUESS 0.2: the hit record 0x428668 fills (32 B; obj at +0, a time at +0x10), copied whole by 0x427d30
struct NavHit { SimContainer *obj; Point3F normal; float t; Point3F pos; };   // aiman9: +4 the surface normal, +0x14 the world position of the hit (0x428668); were int pad04[3], pad14[3]
// aiman8 GUESS 0.2: one probe side of 0x427d30 (0x44 B: angle, ray, two flags, the time of the first type-2 hit, the nearest hit)
struct NavProbe { float angle; NavRay ray; bool hit; bool seen; float tSeen; NavHit nearest; };   // aiman7: the first 0xc bytes are a Point3F (0x427948 reads them as the ray's start: p minus start is the direction; was char pad00[0xc])
// GUESS 0.2: the command record sub_42a4f4 reads (kind +0x20: 1 point, 2 follow object, 3 attack, 4 aim)
struct NavCommand
{
   char    pad00[0x20];
   int     kind;                           // +0x20
   Point3F pos;                            // +0x24
   int     v30, v34, v38;                  // +0x30..0x38
   SimObject *obj;                         // +0x3c
   int     maneuver;                       // +0x40
};
// as vehicleOrders.h: the 0xc0-byte entries of the global zone Vector (name, ten spots, ten values)
struct ManeuverZone
{
   char    name[0x20];
   Point3F spot[10];                       // +0x20
   float   value[10];                      // +0x98
};
// (was VehicleDef; renamed so the dynamic_cast descriptor is the retail @$xt$17VehicleDefinition) object at Vehicle+0x204 (as vehicleOrders.h), now polymorphic as in retail (0x42a0f4 dynamic_casts it; RTTI VehicleDefinition 392 B = 0x188, HercDefinition 424 B,
// PlayerManager.cpp): the vtable pointer sits at +0, the swapped parts only use the members at their old offsets (aiman4: pad4 + virtual dtor added, offsets unchanged)
// +0x78..+0x8c are named after the 1999 data-script columns that fill them (tables/datcs_columns.csv: hercPos 2-4 = minPosVel, maxForPosVel,
// maxRevPosVel; hercRot 1-3 = minRotVel, maxRVSlow, maxRVFast; loader retail 0x4144a7-0x41454d; sources.py maxForPosVel). GUESS 0.6: the columns are
// the developers' names, the members' own names are not in the exe. +0x8c holds maxRVFast - maxRVSlow (0x414544 `fsub [+0x88]`), both in radians
// (x the constant 0x4188cc), so it is spelled maxRVDelta (GUESS 0.3). (was f78, f7c, f80, f84, f88, f8c; tables/placeholder_names.csv)
// aiman8: +0x54 read by 0x427fb8 (GUESS 0.2 name unk54, a radius-like float)
class VehicleDefinition { public: virtual ~VehicleDefinition(); char pad04[0x54 - 4]; float unk54; char pad58[0x78 - 0x58]; float minPosVel; float maxForPosVel; float maxRevPosVel, minRotVel; float maxRVSlow, maxRVDelta; char pad90[0x110 - 0x90]; bool unk110; char pad111[0x188 - 0x111]; };
class HercDefinition : public VehicleDefinition { public: int pad188; float f18c, f190; char pad194[0x1a8 - 0x194]; };   // retail RTTI 424 B; +0x18c/+0x190 read by 0x42a0f4 (GUESS names)

struct Obj80 { char pad00[0x80]; float f80; };   // aiman8 GUESS 0.2: the object at Vehicle+0x44 (0x427d30 reads a float at +0x80; maxRevPosVel-like; type unknown)
struct Obj44View { char pad[0x44]; Obj80 *p44; };
struct Obj3cView { char pad[0x3c]; unsigned char f3c; };   // aiman4 GUESS: the byte at +0x3c of a Vehicle (inherited from the SimMovement/SimContainer/SimNetObject chain; member unknown, bit 1 read by 0x42a018)
class Vehicle : public SimMovement
{
public:
   Point2F pos2() { return Point2F(getTransform().p.x, getTransform().p.y); }        // aiman8 GUESS: planar position/velocity, copied through a return temporary by 0x427fb8
   Point2F vel2() { return Point2F(getLinearVelocity().x, getLinearVelocity().y); }
   float getPrimaryRange();   // 0x479374 (vehicle_p.h; vehicle_p1e.cpp)
   int bit3c() { return ((Obj3cView *)this)->f3c & 1; }
   char pad1fc[0x204 - 0x1fc];
   VehicleDefinition *def;          // +0x204
   char pad208[0x20d - 0x208];
   bool flag20d;             // +0x20d
   char pad20e[0x374 - 0x20e];   // (0x374 part374 follows)
   // the embedded object at +0x374 (vehicle_p.h obj374; retail 0x426710 reads it through one pointer: GUESS names, 0.2)
   struct CompA { char pad[0xbc]; float f; };
   struct CompB { char pad[0x1c]; float f; };
   struct Part374
   {
      CompA *c;             // +0x374
      float  f4;            // (was int i4; retail 0x42d6c8 multiplies it as a float)
      float  f8;            // +0x37c
      int    ic;
      float  f10;           // +0x384
      float  f14;           // +0x388 (read by 0x426ca4)
      char   pad18[0x24 - 0x18];
      CompB *b;             // +0x398
      float  f28;           // +0x39c
      float calc(float speed)
      {
         if (c == 0)
            return 0.0f;
         float v = (speed > 0.0f ? speed : -speed) * f8;
         float w = (1.0f - v) + v * c->f;
         return (b->f * f28 + 1.0f) * w * 0.5f * f10;
      }
      // retail 0x42d6c8 inlines this twice (GUESS 0.2 name: the vehicle's top-speed-like value; reads +0x374, +0x398, +0x39c, +0x378)
      float accel()
      {
         if (c == 0)
            return 0.0f;
         return b == 0 ? 0.0 : (b->f * f28 + 1.0f) * f4 * 0.5f;
      }
   } part374;
   char pad3a0[0x504 - 0x3a0];
   float speed504;           // +0x504 (read by 0x426ca4; GUESS 0.2)
   // inline in retail 0x426e54 (GUESS name 0.2: the turn rate limit of the vehicle at its current speed; 0x426ca4 spells it out the same way)
   // = (maxRVSlow + |speed| / maxForPosVel * (maxRVFast - maxRVSlow)) * part374.f14, and EVERY retail site then clamps it to 1.7453293 (100 degrees)
   // through a stack temporary: one inline of the 1999 Vehicle header, 21 sites (AI 0x426d80 0x426f6c 0x4272d8; Tank 0x4337d2 0x433998 0x433a7b 0x433b8f
   // 0x433c37; Herc 0x49d2cc 0x49d412 0x49d4ba 0x49ff69 0x49ffd3 0x4a00de 0x4a0148 0x4a12fc 0x4a135f 0x4a1734 0x4a1797 0x4a18e4 0x4a194e). Open at all of
   // them: retail loads `def` twice back to back AFTER the |speed| test (eax for maxForPosVel, ecx for the other two); 66 spellings give one load, or
   // two with one before the test (tables/blockers.csv; recon/program/tools_aiman5/turnlimit/).
   float turnLimit() { return ((speed504 > 0.0f ? speed504 : -speed504) / def->maxForPosVel * def->maxRVDelta + def->maxRVSlow) * part374.f14; }
   char pad508[0x750 - 0x508];
   BitSet32 orderFlags;      // +0x750 (vehicleOrders.h: bit 0x200 = ZigZag order, tested by 0x42d834)
};

// aiman5 GUESS 0.2: the object moveToObject (0x426310) measures: Vehicle (type 0x200) holds a node at +0x594, a StaticShape-like object (0x801000) one at
// +0x5fc; both nodes read through +0x70 -> a record whose float at +4 is added to 25.0 (a radius; esShapeInstance_p.h's Node5fc/Pos70 read the same
// chain, there named pos: its pad[8] vs +4 here is a view difference only)
struct NavSize { char pad00[4]; float radius; };
struct NavNode { char pad00[0x70]; NavSize *size; };
struct NavShapeObj : public SimMovement
{
   char pad1fc[0x4f0 - sizeof(SimMovement)];
   float f4f0;                      // +0x4f0 (read by 0x42a30c as a float, squared: GUESS 0.2)
   float f4f4;                      // +0x4f4 (aiman10: read by 0x4294e8 as a float, squared: GUESS 0.2)
   char pad4f8[0x594 - 0x4f8];
   NavNode *node594;
   char pad598[0x5fc - 0x598];
   NavNode *node5fc;
   char pad600[0xc88 - 0x600];
   float angleC88;                  // +0xc88 (type 0x200000 objects: an angle added to the heading, read by 0x42a574: GUESS 0.2)
};

// aiman7 GUESS 0.2: the object State100::ptr104 points to (0x42752c: a divisor float at +0x10, a Point3F at +0x14)
struct Nav104 { SimContainer *obj; char pad04[0xc]; float f10; Point3F p14; };

class Navigator
{
public:
   float unk00;              // +0x00 (float: 0x426ca4 writes it)
   float unk04;              // +0x04 (turn rate -1..1, 0x426ca4)
   bool  unk08;              // +0x08 (written by the console command `localNavIgnoreEverything(%object, t/f); causes %object to ignore all obsticles`, HercPlugin retail 0x4a8d99 false / 0x4a8dab true; tested by 0x42a1e0; 1999 name candidate ignoreEverything, GUESS 0.5; lead 2026-12-02)
   char  pad09[0xc - 9];
   // TEN MEMBER STRUCTS (lead, 2026-12-02, run 1b): the constructor 0x425c98 clears each with one memset (sizes and offsets from retail);
   // struct and instance names are GUESSES 0.2 from what the members hold (sources.py localNav / obstacle / Navigator / LocalNavigation:
   // no source of ours names any of it); the member names are those of the flat layout before (was `x`, now `group.x`).
   // The structs at +0x44, +0x78, +0xa0, +0x100, +0x17c hold a class with an inline constructor (Point3F, BitSet32, Point2F): retail's
   // constructor computes their addresses first, and stores the BitSet32's 0 before the first memset.
   struct Self               // +0x0c, 0x38 B (GUESS: the pilot's own vehicle and its limits)
   {
      Vehicle *vehicle;         // +0x0c (the vehicle this navigator steers)
      union { int unk10; float unk10f; };   // +0x10 (set by 0x42a0f4 from an int parameter; 0x427d30 reads it as a float (fld dword), aiman8 GUESS 0.2)
      bool  unk14;              // +0x14 (tested by 0x426b60)
      char  pad15[0x18 - 0x15];
      float f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40;   // +0x18..+0x40 (0x42a0f4: six limits from the Herc definition or defaults, then a speed ratio; GUESS 0.2)
   } self;
   struct Goal               // +0x44, 0x34 B (GUESS: where to go)
   {
      Point3F pos44;            // +0x44 (the point goal)
      bool  unk50;              // +0x50
      char  pad51[0x54 - 0x51];
      int   unk54;              // +0x54 (mode 1 point, 2 follow a point of an object, 3 attack an object)
      Point3F pos58;            // +0x58
      float unk64;              // +0x64
      float unk68;              // +0x68
      float unk6c;              // +0x6c
      float unk70;              // +0x70
      float unk74;              // +0x74
   } goal;
   struct Target             // +0x78, 0x28 B (GUESS: the object followed or attacked, and the maneuver zone)
   {
      SimObject *target;        // +0x78
      SimObject *target7c;      // +0x7c
      Point3F pos80;            // +0x80
      float unk8c;              // +0x8c
      float unk90;              // +0x90
      int   unk94;              // +0x94
      ManeuverZone *zone98;     // +0x98
      bool  unk9c;              // +0x9c
      bool  unk9d;              // +0x9d (tested by 0x4270b8; was pad9d, aiman7)
      bool  unk9e;              // +0x9e
      bool  unk9f;              // +0x9f
   } tgt;
   struct Avoid              // +0xa0, 0x44 B (GUESS: obstacle avoidance; +0xac also picks the line debugDump prints)
   {
      float unkA0;              // +0xa0 (was int: 0x429e54 keeps the last step's time in it, a float; aiman6)
      int   unkA4;              // +0xa4
      int   unkA8;              // +0xa8
      int   unkAc;              // +0xac
      int   unkB0;              // +0xb0
      bool  unkB4;              // +0xb4
      bool  unkB5;              // +0xb5 (cleared by 0x429e54; aiman6)
      bool  unkB6;              // +0xb6
      char  padb7;
      int   unkB8;              // +0xb8
      bool  unkBC;              // +0xbc
      char  padbd[0xc0 - 0xbd];
   int   unkC0;              // +0xc0 (stored by 0x429e54: its first argument; aiman6)
      float unkC4;              // +0xc4
      float unkC8;              // +0xc8
      int   unkCc;              // +0xcc
      char  padd0[0xd4 - 0xd0];
      int   unkD4;              // +0xd4
      Point3F unkD8;            // +0xd8 (was the stand-in `struct Int3c { int x, y, z; clear(); set(const int *) }`: a Point3F in truth, 0x42a018 takes its dot product and 0x42a1e0 fills it with getRow(1); the two casts are gone)
   } avoid;
   struct Maneuver           // +0xe4, 0x1c B (GUESS: the running maneuver and its step state)
   {
      int   maneuver;           // +0xe4
      int   unkE8;              // +0xe8
      float unkEc;              // +0xec (a time: 0x42b460 stores now + 5.0, aiman6)
      int   unkF0;              // +0xf0 (0x42c480: 0 or 1, which side the strafe offset points to; GUESS 0.2)
      float unkF4;              // +0xf4 (0x42cb64: the circle radius = distance to the target at the start, GUESS 0.2)
      float unkF8;              // +0xf8 (0x42cb64: 50.0 / unkF4, the angular step; GUESS 0.2)
      float unkFc;              // +0xfc
   } man;
   struct State100           // +0x100, 0x70 B (purpose not read yet)
   {
      BitSet32 unk100;          // +0x100 (was int: retail tests and sets single bits, 0x427254 `test byte [ebx+0x100], 4`, `or dword [esi+0x100], 0x80`; the constructor stores its 0 first = BitSet32's inline constructor)
      Nav104 *ptr104;           // +0x104 (aiman7: an object with a float at +0x10 and a Point3F at +0x14, read by 0x42752c; GUESS 0.2)
      NavHit h108;              // +0x108 (aiman9: three 0x20-byte hit records filled by 0x428668 through 0x428d34; GUESS 0.2)
      int   pad128;             // +0x128 (h128's obj)
      float f12c[3];            // +0x12c (aiman7: three floats read as a Point3F by 0x42752c; not a Point3F member so the constructor 0x425c98 stays as it is)
      float t138;               // +0x138 (h128's t)
      char  pad13c[0x148 - 0x13c];
      NavHit h148;              // +0x148
      NavHit *hit128() { return (NavHit *)&pad128; }   // the record at +0x128 overlaps pad128 / f12c / t138 (f12c is read as a Point3F by 0x42752c, so no separate member)
      float unk168, unk16c;     // +0x168, +0x16c
   } st100;
   struct State170           // +0x170, 0xc B
   {
      float f170;               // +0x170 (was int; a float: 0x42923c divides by it, aiman6)
      float unk174;             // +0x174 (read by 0x42923c as a float, aiman6)
      int   unk178;             // +0x178
   } st170;
   struct State17c           // +0x17c, 0x18 B
   {
      int   f17c;               // +0x17c (a state: 0x42d16c stores 0 and 1)
      Point2F p180;             // +0x180 (retail 0x42d2df-0x42d352: a pair of floats stored together, and the x, y of goal.pos44 copied in; GUESS 0.3 type, not used by a written function yet)
      Point2F p188;             // +0x188 (0x42d2cc: stored as a pair)
      float unk190;             // +0x190 (set by 0x42d0e0)
   } st17c;
   struct Flags194 { bool unk194, unk195, unk196, unk197; } fl194;   // +0x194, 4 B (0x197: set by 0x42d834)
   struct Flags198 { bool unk198, unk199; } fl198;                   // +0x198, 2 B
   char  pad19a[2];
   Navigator();                       // 0x425c98
   void  sub_425db4();                // 0x425db4 (GUESS)
   void  clear();                     // 0x425e7c (as vehicleOrders.h)
   void  sub_42d834(bool b);          // 0x42d834 (as vehicle_p.h)
   void  sub_4294b8(int a, bool b);    // 0x4294b8
   void  sub_42923c(float dt);        // 0x42923c (the step of avoid mode 4, called by 0x429e54; GUESS 0.2)
   float ttg(const float &dist) { return self.vehicle->speed504 != 0.0f ? dist / self.vehicle->speed504 : 9999.0f; }   // aiman10 GUESS 0.2: time to go (0x4294e8 evaluates it three times)
   void  sub_4294e8(float dt);   // 0x4294e8 (called by 0x429e54 when +0xac is 2; edx is left over from that test, so one parameter; GUESS)
   void  sub_4270b8(float dt);        // 0x4270b8 (avoid mode 2 step; GUESS)
   void  sub_42752c(float dt);        // 0x42752c (avoid mode 3 step; GUESS)
   void  sub_429478();                // 0x429478
   void  sub_42a4b4(SimObject *obj);  // 0x42a4b4 (as vehicle_p.h)
   void  sub_42a4f4(NavCommand *c);   // 0x42a4f4
   void  sub_42a728(bool first);      // 0x42a728 (the maneuver switch; EXACT since 2026-12-02: it hands the bool of its callers (0x42923c `mov dl,1`, 0x429e54 `xor edx,edx`) on to each step, which keeps edx and puts the switch value in ecx as retail does; without the argument it was register-only, 88.2%. `first` GUESS 0.2)
   void  sub_42af78(bool first);      // 0x42af78 (the step of maneuver 2 Snipe: jump table of 0x42a728, id names from maneuverName; lead 2026-12-02)
   void  sub_42af98(bool first);      // 0x42af98 (the step of maneuver 1 StraightIn: jump table of 0x42a728, id names from maneuverName; lead 2026-12-02)
   void  sub_42b460(bool first);      // 0x42b460 (the step of maneuver 3 Ram: jump table of 0x42a728, id names from maneuverName; lead 2026-12-02)
   void  sub_42b700(bool first);      // 0x42b700 (the step of maneuver 5 Flank: jump table of 0x42a728, id names from maneuverName; lead 2026-12-02)
   void  sub_42c480(bool first);      // 0x42c480 (the step of maneuver 4 Strafe: jump table of 0x42a728, id names from maneuverName; lead 2026-12-02)
   void  sub_42cb64(bool first);      // 0x42cb64 (the step of maneuver 6 Circle: jump table of 0x42a728, id names from maneuverName; lead 2026-12-02)
   void  sub_42a890(bool first, float lo, float hi);   // 0x42a890 (lo, hi = the two stack floats: first parameter at [ebp+0xc] = 150, second at [ebp+8] = 350; aiman12) (the body of the Snipe step: 0x42af78 calls it with 150, 350; it stores dl at entry)
   void  sub_42b44c();                // 0x42b44c
   void  sub_429e54(int a, int b);    // 0x429e54 (as vehicle_p.h)
   void  sub_427d30();                // 0x427d30
   void  sub_427948(SimContainer *obj, NavRay *ray);   // 0x427948 (GUESS 0.2: aiman7; the caller 0x427d30 passes the NavRay records)
   bool  sub_428d34(float t);         // 0x428d34 (GUESS 0.2; aiman7: eax this, one float on the stack, bool in al; declared only)
   Point2F goalXY() { return Point2F(goal.pos44.x, goal.pos44.y); }   // aiman10 GUESS: planar part of the point goal, returned by value (0x42d16c)
   void  sub_42d16c();                // 0x42d16c (GUESS 0.2; aiman7: declared only)
   void  sub_4260cc();                // 0x4260cc
   void  sub_42a0f4(Vehicle *v, bool b, float x);   // 181st: was int x (strict SAME-SHAPE with float; callers push a float)
     // 0x42a0f4 (GUESS 0.2: attach to a vehicle, derive the limits from its definition)
   void  sub_42a018();                // 0x42a018 (GUESS 0.2)
   bool  sub_428668(NavRay *a, void *b, bool c, void *d);   // 0x428668 (aiman4 GUESS: collision/probe test, 1740 B; aiman9: b is a NavHit * (the record it fills), d an optional NavRay * (world ray out); kept as void * so the mangled name stays that of aiManeuver_p21.cpp's call)
   bool  sub_427ca0(NavRay *a, void *b, float v, void *d);   // 0x427ca0 (GUESS 0.2)
   bool  sub_4260ec(SimGroup *g, ManeuverZone *zone, int idx, int *pi, int *pa);   // 0x4260ec (stack params in retail order: idx [ebp+0x10], pi [ebp+0xc], pa [ebp+8]; aiman4 corrected the draft's order)
   void  sub_4261d0();                // 0x4261d0
   void  sub_426710(float *len, float *t);   // 0x426710 (GUESS 0.2)
   void  sub_4267e8();                // 0x4267e8 (GUESS 0.2)
   bool  sub_42d0e0();                // 0x42d0e0 (GUESS 0.2)
   void  sub_42a1e0(SimObject *obj);  // 0x42a1e0 (GUESS 0.2)
   float sub_42686c(Point2F *fwd, Point2F *toGoal);   // 0x42686c (GUESS 0.2)
   float sub_426a54(Point2F *a, Point2F *b);   // 0x426a54 (GUESS 0.2)
   bool  sub_426b60(float *t, float *turn, float v, float lim, float *angle);   // 0x426b60 (GUESS 0.2)
   float sub_42a77c();                // 0x42a77c (GUESS 0.2)
   bool  sub_42a30c();                // 0x42a30c (GUESS 0.2)
   bool  sub_42a574();                // 0x42a574 (GUESS 0.2)
   void  sub_426e54(float v);         // 0x426e54 (GUESS 0.2; sibling of sub_426ca4)
   void  sub_426ca4(bool b, float v);   // 0x426ca4 (GUESS 0.2; was (bool b, int unusedCx, float v): retail's callers do not set ecx and a float is a stack parameter anyway, aiman6 2026-12-02)
   float targetSpeed() { Vehicle *v = self.vehicle; return v->part374.accel() > v->def->maxForPosVel ? v->def->maxForPosVel : v->part374.accel(); }   // inlined twice-evaluated min of retail 0x42d6c8 (GUESS 0.2)
   const char *maneuverName();        // 0x42d078 (GUESS 0.4: the strings StraightIn/Snipe/Ram/Strafe/Flank/Circle/Formation; ids at +0xe4)
   const char *speedModeName();       // 0x42d698 (GUESS 0.3: +0x54 -> Low/Medium/High/Custom/?; the Absolute-line printf of 0x42d6c8 passes it first)
   void  debugDump();                 // 0x42d6c8 (GUESS 0.3: console dump by +0xac: 1 = throttle/target Speed/actual Speed line, 2 = maneuver/target-name/state line)
   void  sub_42d800(TMat3F *out, Point3F *res);   // 0x42d800 (GUESS 0.2)
   void  setManeuver(int m);          // 0x425f7c (as vehicleOrders.h)
   void  attack(SimObject *obj, int id, float unk, float range);   // 0x425eb0 (as vehicleOrders.h)
   void  followObject(SimObject *obj, void *zone, int idx);   // 0x4262a4 (vehicleOrders.h: void *spot; really a ManeuverZone *)
   void  moveToObject(SimObject *obj, Point3F *offset, int id);   // 0x426310 (as vehicleOrders.h)
   void  aimAt(SimObject *obj, int a, float v);   // 0x42659c (as vehicleOrders.h)
   void  sub_4265e4(int id, float v);   // 0x4265e4
   void  sub_426628(int id, Point3F *offset, int x);   // 0x426628
   void  moveToPoint(Point3F *p, int unk);   // 0x426658 (as vehicleOrders.h)
   void  goTo(void *spot, int speed, int when);   // 0x4266b4 (vehicleOrders.h: void *spot; really a Point3F *)
};
#endif
