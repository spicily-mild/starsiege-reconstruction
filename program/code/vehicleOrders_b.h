// Reconstruction (private header of vehicleOrders*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared
// the Vehicle order code is unknown. Every name is a GUESS (confidence 0.3-0.6, from the retail function shapes and the order names
// the 1999 campaign scripts pass to order(): holdfire, makeLeader, MakeLeader, Formation, ...). Layout evidence: retail RTTI
// Vehicle 2,864 B (0x40764c, base SimMovement 0x1fc B as in the Tribes header), the offsets the order functions of retail 1.000
// (0x4abbe0-0x4ad8a8) use, the nested class sizes read from their `push N; call operator new` (Attack 0x1c, Guard 0x28,
// Formation 0x18, Retreat 0x28) and the vtables 0x6c6214 (Order), 0x6c6228, 0x6c93e4, 0x6c93f8, 0x6c66c8.
#ifndef _VEHICLEORDERS_B_H_
#define _VEHICLEORDERS_B_H_
#include "simBase.h"
#include "simMovement.h"
#include "simSetIterator.h"
#include "tVector.h"

// Order type masks (IssueOrderEvent::order; one bit each, the 1999 scripts say order(obj, <name>, value)). GUESS names.
enum VehicleOrderType
{
   ORD_Clear        = 0x1,
   ORD_Attack       = 0x2,
   ORD_Guard        = 0x4,
   ORD_Formation    = 0x8,
   ORD_Speed        = 0x10,
   ORD_Retreat      = 0x20,
   ORD_Rotation     = 0x40,
   ORD_ZigZag       = 0x200,
   ORD_Acknowledge  = 0x400,
   ORD_MakeLeader   = 0x4000000,
   ORD_HoldFire     = 0x8000000,
   ORD_HoldPosition = 0x10000000,
   ORD_Cloak        = 0x20000000,
   ORD_UseActiveRadar = 0x40000000,
   ORD_ShutDown     = 0x80000000
};

class Vehicle;
const char *__cdecl executeVehicleScript(Vehicle *v, int argc, char **name, ...);   // 0x47868c (retail name vehicleEvent__executeScript; cdecl, variadic: the one form of vehicle_p1d.cpp, so every caller has the same mangled name; 2026-11-21)

// retail RTTI IssueOrderEvent 52 B, base SimEvent; the type 0x464 is set by the constructor (0x4ad684 builds one on the stack).
class IssueOrderEvent : public SimEvent
{
public:
   bool  playSound;      // +0x20 (the apply functions play an acknowledgement when set)
   int   order;          // +0x24 order type mask
   int   targetId;       // +0x28 object id of the order's target
   void *param;          // +0x2c Point3F * (guard, retreat), 0/1 flag (hold fire, cloak ...)
   int   speed;          // +0x30 (applyOrderSpeed)
   int timeBits() const { return *(const int *) &time; }   // retail tests +0xc as an integer (GUESS: not a float)
   IssueOrderEvent() { type = 0x464; }
};

// event sent when a vehicle's local navigation finishes (onLocalNavigationArrived reads +0x20)
class VehicleNavEvent : public SimEvent
{
public:
   int waypoint;         // +0x20
};

// Retail: the object at Vehicle+0x2f4 (autopilot / navigator; GUESS 0.3). Only the members the order code uses.
struct NavCommand;                  // aiManeuver_p.h (kind +0x20)
class Navigator
{
public:
   char pad000[0x54];
   int  speed;           // +0x54
   char pad058[0x78 - 0x58];
   int  unk78;           // +0x78 (0: the vehicle takes the order speed)
   char pad07c[0xa4 - 0x7c];
   int  mode;            // +0xa4 (5: patrol, the guard order cycles through the group)
   char pad0a8[0xe4 - 0xa8];
   int  maneuver;        // +0xe4
   char pad0e8[0x194 - 0xe8];
   bool unk194;          // +0x194
   void clear();                                              // 0x425e7c
   void setSpeed(int s) { if (unk78 == 0) speed = s; }        // inline in retail (GUESS)
   void setManeuver(int m);                                   // 0x425f7c
   void attack(SimObject *obj, int id, float range, float unk);   // 0x425eb0 (GUESS)
   void followObject(SimObject *obj, void *spot, int id);     // 0x4262a4 (GUESS)
   void goTo(void *spot, int speed, int when);                // 0x4266b4 (GUESS)
   void moveToObject(SimObject *obj, Point3F *offset, int id);// 0x426310 (GUESS)
   void aimAt(SimObject *obj, int a, float v);                // 0x42659c (GUESS)
   void sub_42a4f4(NavCommand *c);   // 0x42a4f4: apply a navigation command (aiManeuver_p19; was cancelPath(), a GUESS with no argument:
                                     // retail 0x4abc20 passes the event of onNavigationStopped in edx, 2026-11-28)
   void moveToPoint(Point3F *p, int unk);                     // 0x426658 (GUESS)
};

// retail: the generator object at 0x71f464 (getInt = 0x645938). GUESS.
#include "randomGen_p.h"            // RandomGen (one declaration since 2026-11-28, W-042)
extern Random globalRandom;
// query the vehicle code sends with type 0x401 (vtable slot 9, processQuery); the answer's position is at +0x2c. GUESS layout.
struct PositionQuery : public SimQuery
{
   char    pad04[0x2c - 4];
   Point3F pos;                  // +0x2c
};
class ManeuverState { public: char pad[4]; };   // 0x55dda4 is DeltaTimer::reset (timer.cpp); was a member void update() (stand-in, 2026-12-04, unused here)
class VehicleDef { public: char pad[0x110]; bool unk110; };   // object at Vehicle+0x204 (GUESS)

// Retail: a global Vector of 0xc0-byte entries (0x7208f0 count, 0x7208fc array; 5-element blocks) defined in this file. The attack
// order builds "Att%i" and looks the entry up by name (strcmp on the first bytes, index kept as the zone), then reads the Point3F
// at +0x20 + 0xc * n; the unused order class reads the float at +0x98 + 4 * n. Name, meaning and member split GUESS (0.2).
struct ManeuverZone
{
   char    name[0x20];
   Point3F spot[10];                       // +0x20
   float   value[10];                      // +0x98
};
int zoneClassOf(SimObject *obj);                            // 0x4bcff4 (GUESS)
extern Vector<ManeuverZone> zoneTable;

class Vehicle : public SimMovement
{
public:
   // ---- nested order classes (GUESS: the RTTI names are Vehicle::OrderFormation, Vehicle::OrderGuard, ...) ----
   class Order
   {
   public:
      Vehicle *vehicle;     // +4
      int      type;        // +8   VehicleOrderType
      int      target;      // +0xc object id (0: none)
      Order() {}
      virtual bool accept();            // slot 0: put the order on the stack
      virtual void update(int arg) = 0; // slot 1
   };
   class OrderAttack : public Order          // 0x1c B
   {
   public:
      int   unk10;
      float unk14;
      float unk18;                           // +0x18
      OrderAttack() {}
      virtual bool accept();
      virtual void update(int arg);
   };
   class OrderFormation : public Order       // 0x18 B
   {
   public:
      int a;                                 // +0x10
      int b;                                 // +0x14
      OrderFormation() {}
      virtual bool accept();
      virtual void update(int arg);
   };
   class OrderGuard : public Order           // 0x28 B
   {
   public:
      Point3F pos;                           // +0x10
      BitSet16 flags;                        // +0x1c
      int     groupId;                       // +0x20
      int     index;                         // +0x24
      OrderGuard() : flags(0) {}
      virtual bool accept();
      virtual void update(int arg);
   };
   class OrderSwing : public Order           // GUESS (0.1): accept/update at 0x4ac984/0x4ac9b4, no vtable in retail (never constructed)
   {
   public:
      float zone;                            // +0x10 (index into the zone table, converted with ftol)
      int   slot;                            // +0x14
      virtual bool accept();
      virtual void update(int arg);
   };
   class OrderRetreat : public Order         // 0x28 B
   {
   public:
      int     unk10;
      Point3F pos;                           // +0x14
      int     groupId;                       // +0x20
      int     index;                         // +0x24
      OrderRetreat() {}
      virtual bool accept();
      virtual void update(int arg);
   };

   char pad1fc[0x204 - 0x1fc];
   VehicleDef *def;          // +0x204
   char pad208[0x2f4 - 0x208];
   Navigator *nav;           // +0x2f4
   char pad2f8[0x32d - 0x2f8];
   char idString[0x350 - 0x32d];   // +0x32d (the id as text, arrives as script argument)
   char scriptName[0x431 - 0x350]; // +0x350
   bool orderLock;           // +0x431
   char pad432[0x5d4 - 0x432];
   BitSet32 flags5d4;        // +0x5d4 (bit 0x800: active radar)
   BitSet32 flags5d8;        // +0x5d8
   char pad5dc[0x604 - 0x5dc];
   SimObject *attackTarget;  // +0x604
   char pad608[0x740 - 0x608];
   int  orderSpeed;          // +0x740
   int  formationA;          // +0x744
   int  formationB;          // +0x748
   int  formationLeader;     // +0x74c
   BitSet32 orderFlags;      // +0x750 (bit 0x4000000: leader, 0x8000000 hold fire, ...)
   Vector<Order *> orders;   // +0x754 (count, max, block, array +0x760)
   char pad764[0x7f0 - 0x764];
   float unk7f0;             // +0x7f0
   char pad7f4[0x8d8 - 0x7f4];
   ManeuverState sub8d8;     // +0x8d8 (object passed to 0x55dda4)

   bool isFlagged() const { return flags5d8.test(1); }
   // virtual stubs so that setPowered lands in slot 57 (retail vtable 0x6c62ec)
   virtual void vfunc55();
   virtual int vfunc56();
   virtual void setPowered(bool on);                       // slot 57, 0x46881c

   // retail functions outside this file, called by the order code (names GUESSES)
   void orderChanged();                                    // 0x469530 (48 B)
   void setTarget(SimObject *obj);                         // 0x46f30c
   void playOrderSound(int sound, int prio, float a, float b, int unk);   // 0x4799f8
   void setCloaked(bool on);                               // 0x468690
   void updateTopOrder(int unused);
   void sub_4693b8(bool announce, bool exact, Point2F where);   // 0x4693b8 (real name as vehicle_p.h / vehicle_m5f.cpp; was setWaypoint(int,int,Point2F), GUESS in vehicleOrders.h)
   int  aiChooseManeuver();   // was chooseManeuver (stand-in name, 2026-12-04; the real name as vehicle_p.h)                               // 0x47e7a8 (GUESS; retail passes nothing but eax: edx/ecx hold nav and nav->unk78 from the caller's test, the callee may read them)
   float getPrimaryRange();                                // 0x479374 (real name as vehicle_p.h / vehicle_p1e.cpp; was getSpeedFraction, GUESS in vehicleOrders.h)
   int  getZoneClass();                                    // 0x4bd5bc (GUESS)                        // 0x4ad648 (this file)

   // small helpers that the retail apply functions show inlined (their `this` is copied lazily, and the arguments are evaluated before operator new)
   void pushAttack(int tgt)
   {
      OrderAttack *o = new OrderAttack;
      o->type = ORD_Attack;
      o->target = tgt;
      o->unk18 = 0;
      pushOrder(o);
   }
   void pushGuard(int tgt, const Point3F &p)
   {
      OrderGuard *o = new OrderGuard;
      o->type = ORD_Guard;
      o->target = tgt;
      o->pos = p;
      o->groupId = 0;
      o->index = 0;
      o->flags.clear();
      o->flags.set(0);
      pushOrder(o);
   }
   void pushFormation(int tgt, int a, int b)
   {
      OrderFormation *o = new OrderFormation;
      o->type = ORD_Formation;
      o->target = tgt;
      o->a = a;
      o->b = b;
      pushOrder(o);
   }
   void pushRetreat(int tgt, const Point3F *p)
   {
      OrderRetreat *o = new OrderRetreat;
      o->type = ORD_Retreat;
      o->target = tgt;
      o->unk10 = 0;
      if (p)
         o->pos = *p;
      else
         o->pos.set(0, 0, 0);
      pushOrder(o);
   }

   // this file
   void onHostArrived();                                   // 0x4abbe0 (GUESS)
   bool onNavigationStopped(const SimEvent *ev);           // 0x4abc20 (GUESS; ev from processEvent 0x46a9b3, in edx)
   bool onLocalNavigationArrived(const VehicleNavEvent *ev);   // 0x4abc30
   bool onLocalNavigationTimedOut(const VehicleNavEvent *ev);  // 0x4abc90
   bool onIssueOrderEvent(const IssueOrderEvent *ev);      // 0x4abca8
   bool applyOrderClear(const IssueOrderEvent *ev);        // 0x4abe70
   bool applyOrderAttack(const IssueOrderEvent *ev);       // 0x4abe9c
   bool applyOrderGuard(const IssueOrderEvent *ev);        // 0x4abf08
   bool applyOrderFormation(const IssueOrderEvent *ev);    // 0x4ac010
   bool applyOrderSpeed(const IssueOrderEvent *ev);        // 0x4ac1d4
   bool applyOrderRetreat(const IssueOrderEvent *ev);      // 0x4ac1f4
   bool applyOrderRotation(const IssueOrderEvent *ev);     // 0x4ac290
   bool applyOrderMakeLeader(const IssueOrderEvent *ev);   // 0x4ac3bc
   bool applyOrderHoldFire(const IssueOrderEvent *ev);     // 0x4ac4f4
   bool applyOrderHoldPosition(const IssueOrderEvent *ev); // 0x4ac578
   bool applyOrderCloak(const IssueOrderEvent *ev);        // 0x4ac5a8
   bool applyOrderUseActiveRadar(const IssueOrderEvent *ev); // 0x4ac5f0
   bool applyOrderShutDown(const IssueOrderEvent *ev);     // 0x4ac650
   bool applyOrderZigZag(const IssueOrderEvent *ev);       // 0x4ac710
   bool applyOrderAcknowledge(const IssueOrderEvent *ev);  // 0x4ac740
   void pushOrder(Order *o);                               // 0x4ac760
   void popOrder();                                        // 0x4ac798
   void removeOrder(Order *o);                             // 0x4ac80c (GUESS)
   void aiUpdateManeuver();                                // 0x4ad060
   int  nearestGroupMember(SimSet *g);                   // 0x4ad0c8 (GUESS)
   int  nextLiveMember(SimSet *g, int start);            // 0x4ad1e0 (GUESS)
   bool isFleeing();                                       // 0x4ad7a0 (GUESS)
   void promoteLeader();                                   // 0x4ad684 (GUESS)
};
#endif
