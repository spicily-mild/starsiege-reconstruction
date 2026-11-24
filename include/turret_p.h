// Reconstruction (private header of turret*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared Turret is
// unknown (the fork header (AlexHuck) Turret is the Tribes turret on Sensor: a different class). Every name is a GUESS (0.2-0.4).
// Layout evidence: retail RTTI Turret 4,160 B (0x1040), base StaticShape (0x768 B: its Vector<TargetEntry> at +0x758 ends there and
// the Turret constructor 0x442ac4 starts a 0x28-byte array at 0x768), vtable 0x6b9ad8 (67 slots); the offsets used by retail
// 0x442abc-0x4474e8 (data/ghidra_export_retail). Only the members the written functions touch are named; the rest is padding.
#ifndef _TURRET_P_H_
#define _TURRET_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simGame.h"
#include "simTSShape.h"
#include <bitset.h>
#include <timer.h>
#include "Weapon.h"

// the event of Turret::onIssueOrderEvent (0x446c90; processEvent case 0x464): order id at +0x24, two arguments (GUESS names 0.3)
// the timer event: the time at +0x24
struct TurretTimerEv { char pad[0x24]; float time; };

struct TurretOrderEv
{
   char pad[0x24];
   int  order;     // +0x24
   int  arg1;      // +0x28
   int  arg2;      // +0x2c
};

// the client-side object 0x15 (as in actionCoordinator.cpp / PlayerManager.cpp): its member at retail 0x5af408 takes an id/sound constant
struct ClientObject15 : public SimObject { void fn5af408(int arg); };   // 0x5af408

// stand-in for Part60 of vehicle_p.h (a sensor object; only the setter 0x54d5bc is used; vehicle_p.h could not be included next to Weapon.h before 2026-11-24)
struct Part60 { char pad[0x94]; void sub_54d5bc(int on); };

// stand-in for the real StaticShape (was: staticShape_p.h could not be included next to Weapon.h; it can since 2026-11-24, rebase pending): only gives the base-class calls their real mangled names
struct StaticShape
{
   bool processEvent(const SimEvent *);       // 0x4513ec
   void onDeleteNotify(SimObject *);          // 0x450408
   void setQueryId(char);                     // 0x4570f0
   void shapeFlagsChanged();                  // 0x450d9c (slot 56)
   bool sub_453db8(SimQuery *);               // 0x453db8 (GUESS name of the swapped StaticShape part)
};

// the position of a SimMovement-style object at +0xbc (Turret and its target share it; GUESS 0.3)
struct PosPeek : public SimObject { char padPos[0xbc - sizeof(SimObject)]; Point3F pos; };

// Weapon::manager is protected: this view reads the time since the cooldown stamp (what Weapon::cooldownReady computes inline)
struct WeaponPeek : public Weapon { float sinceCooldown() { return manager->getCurrentTime() - cooldownTime; } };

class BayesNetInstance { public: void evaluateNetwork(); };   // 0x6a22d4 (BayesNet.cpp; its header is not included here)

// the per-mount record of Turret at +0x768 (0x28 B each, one per mount; the constructor's loop 0x442c10 sets +0 to 0x4989d and +0x20 to 1.0;
// GUESS names 0.2)
struct TurretSlot
{
   int   id;          // +0x00
   Point3F aim;       // +0x04 (the aim point 0x499204 computes; 0x445960 averages them)
   float readiness;   // +0x10 (0x446524 stores min(1.0, projectile range ratio) here)
   float cooldownOk;  // +0x14 (0x4465e4: 1.0 when the weapon's cooldown is over)
   int   pad18;
   float fireProb;    // +0x1c (the output of the Bayes network; > 0.5 fires; GUESS name 0.3)
   float f20;         // +0x20 (1.0)
   BayesNetInstance *net;   // +0x24 (loadFireAI's network; 0x4461e0 creates it)
};

// what Turret +0x1038 points to (the turret's definition; only the mount count at +0x28 is read here; GUESS 0.2)
struct TurretDef
{
   int  id;           // +0x00 (the lookup key of 0x443020; GUESS)
   char pad[0x28 - 4];
   int  mountCount;
};

// NOTE: (2026-11-24, headers) ESShapeInstance has one definition now (esShapeInstance.h) and staticShape_p.h + Weapon.h compile in one TU;
// the rebase of Turret on the real StaticShape (and Part60 from vehicle_p.h) is still to be done and checked. Until then Turret derives from the base of
// StaticShape (SimTSShape, 0x334 B) and pads StaticShape's members (0x334-0x768, layout in staticShape_p.h) as bytes.
class Turret : public SimTSShape
{
public:
   char          padSS1[0x360 - sizeof(SimTSShape)];  // StaticShape's members
   char          queryId;                    // +0x360 (StaticShape::queryId)
   char          padSS2[0x768 - 0x361];
   TurretSlot    slots[12];                  // +0x768 (12 = the most mounts a WeaponList holds; the real count is unknown)
   char          padSlotsEnd[0xe6c - 0x768 - 12 * sizeof(TurretSlot)];
   bool          noticeShown;                // +0xe6c (set by 0x443b38; GUESS name 0.2)
   char          padE6D[0xea0 - 0xe6d];
   Part60        sensorEA0;                  // +0xea0 (GUESS 0.2: the Vehicle's Part60 sensor object, 0x94 B here; set by 0x54d5bc)
   char          padEA4[0xed4 - 0xea4 - (sizeof(Part60) - 4)];
   char          queryIdCopy;                // +0xed4 (copy of queryId made by slot 66; GUESS name 0.2)
   char          padED5[0xf34 - 0xed5];
   DeltaTimer    timers[5];                  // +0xf34 (five reaction timers, 16 B each; GUESS; timers[4] at +0xf74 is reset by 0x446690)
   char          padF84[0xf98 - 0xf84];
   SimObject    *target;                     // +0xf98 (GUESS name 0.3: cleared by onDeleteNotify through setTarget)
   char          padF9C[0xfa0 - 0xf9c];
   WeaponArray  *weapons;                    // +0xfa0
   char          padFA4[0xfac - 0xfa4];
   float         timeNow;                    // +0xfac (the time of the last timer event; GUESS name 0.3)
   char          padFB0[0xfe0 - 0xfb0];
   bool          flagFE0;                    // +0xfe0 (set by setTarget when a target is held; GUESS name 0.2)
   bool          flagFE1;                    // +0xfe1 (copied from def +0x2c by 0x442f84; GUESS name 0.2)
   unsigned char firedMask;                  // +0xfe2 (mounts fired since the last update; GUESS 0.3)
   char          padFE3[0x1038 - 0xfe3];
   TurretDef    *def;                        // +0x1038

   BitSet32      orderFlags;                     // +0x103c: 0x4 autoFire, 0x100 active, 0x400 flagA, 0x800 flagB (GUESS names 0.2)

   void  setTarget(int id);                // 0x445480 (GUESS name 0.4: stores the object with this id in target (+0xf98) and sets or clears flag bits; strings/callees: clearNotify, deleteNotify, setTarget, setMaskBits)
   void  shapeFlagsChanged();                   // 0x442ee8 (slot 56, retail name Turret::SimShape_vfunc_56)
   void  detachMount(int i, int arg);           // 0x445c9c (GUESS name; delinked)
   void  sendMount(int i, int id);              // 0x443bb4 (GUESS name; a WeaponArrayMountEvent send; delinked)
   void  aimWeapons();                          // 0x4455e0 (GUESS name)
   bool  reloadStep();                          // 0x446690 (GUESS name)
   int   pickTarget();                          // 0x444dd8 (GUESS name)
   void  retarget();                            // 0x444db8 (GUESS name)
   bool  targetVisible();                       // 0x446dcc (GUESS name)
   float distanceTo(SimObject *o);              // 0x445c2c (GUESS name)
   void  updateReadiness();                     // 0x446524 (GUESS name)
   void  updateCooldownOk();                    // 0x4465e4
   void  loadFireAI(Weapon *w, int i);          // 0x445fc8 (retail name Turret::loadFireAI)
   void  balanceShots(int i);                   // 0x446814 (GUESS name)
   void  fireStep();                            // 0x446414 (GUESS name)
   void  showNotice();                          // 0x443b38 (GUESS name)
   bool  allWeaponsIdle();                      // 0x446764 (GUESS name)
   void  fireMarked();                          // 0x4467c4 (GUESS name)
   int   nextSameWeapon(int from);              // 0x446974 (GUESS name)
   bool  onObjectTransformQuery(SimQuery *q);   // 0x443a2c (named onObjectTransformQuery_g by the twin Turret_443a4c.cpp: see the report)
   int   version();                             // 0x446edc (vtable slot 2)
   static TurretDef *findDef(int id);           // 0x443020 (GUESS name)
   bool  processEvent(const SimEvent *ev);     // 0x443614 (vtable slot 8)
   void  onDeleteNotify(SimObject *obj);        // 0x4435dc (slot 18)
   void  setQueryIdVirt(char id);               // 0x443458 (slot 66, retail name Turret::StaticShape_vfunc_66; the fork/Tribes name is unknown)
   bool  onSimTriggerEvent(const SimEvent *ev); // 0x443a24
   bool  onSimMessageEvent(const SimEvent *ev); // 0x443778
   bool  onSimTimerEvent(const SimEvent *ev);   // 0x4436b4
   void  tick();                                // 0x444c78 (GUESS name)
   void  clientTick();                          // 0x444da4 (GUESS name)
   bool  onSimDamageEvent(const SimEvent *ev);  // 0x443814
   bool  onEvent419(const SimEvent *ev);        // 0x443694 (GUESS)
   bool  onEvent44a(const SimEvent *ev);        // 0x4436a8 (GUESS; retail returns whatever the callee left in eax)
   bool  onIssueOrderEvent(TurretOrderEv *ev);   // 0x446c90
   bool  orderSetTarget(TurretOrderEv *ev);        // 0x446ce4 (GUESS)
   bool  orderAutoFire(TurretOrderEv *ev);              // 0x446cf0 (GUESS)
   bool  orderFlagA(TurretOrderEv *ev);                 // 0x446d1c (GUESS)
   bool  orderActive(TurretOrderEv *ev);                // 0x446d4c (GUESS)
   bool  orderFlagB(TurretOrderEv *ev);                 // 0x446d9c (GUESS)
};
#endif
