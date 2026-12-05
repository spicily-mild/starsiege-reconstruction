// w8 copy: private header of turret_w8*.cpp (turretw8, 2026-12-05); identical to turret_w7_p.h apart from this line.
// Reconstruction (private header of turret_w7*.cpp, run turretw7 2026-12-05): a copy of turret_wc.h (rules below as there); members added for the middle functions are marked w7.
// Reconstruction (private header, wb_turret 2026-12-03): a copy of recon/include/wa_turret_p.h plus the Turret::processArguments declaration (slot 10, 0x443054; GUESS). Request: merge into wa_turret_p.h.
// Reconstruction (private header of turret*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared Turret is
// unknown (the fork header (AlexHuck) Turret is the Tribes turret on Sensor: a different class). Every name is a GUESS (0.2-0.4).
// Layout evidence: retail RTTI Turret 4,160 B (0x1040), base StaticShape (0x768 B: its Vector<TargetEntry> at +0x758 ends there and
// the Turret constructor 0x442ac4 starts a 0x28-byte array at 0x768), vtable 0x6b9ad8 (67 slots); the offsets used by retail
// 0x442abc-0x4474e8 (data/ghidra_export_retail). Only the members the written functions touch are named; the rest is padding.
#ifndef _TURRET_W7_P_H_
#define _TURRET_W7_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simGame.h"
#include "simTSShape.h"
#include <bitset.h>
#include <timer.h>
#include "Weapon.h"
#include "staticShape_p.h"
#include "sensor.h"
#include "shieldState.h"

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
struct ClientObject15 : public SimObject { };   // was a member void fn5af408(int arg) (stand-in, 2026-12-04; real name Sfx::Manager::play(DWORD) 0x5af408)

// was: struct Part60 stand-in (0x94 B of padding, setter 0x54d5bc) = class Sensor of sensor.h (W-004, 2026-11-24)

// was: struct StaticShape stand-in (five base-class call declarations); Turret now derives from the real StaticShape of staticShape_p.h (W-004, 2026-11-24)

// the position of a SimMovement-style object at +0xbc (Turret and its target share it; GUESS 0.3)
struct PosPeek : public SimObject { char padPos[0xbc - sizeof(SimObject)]; Point3F pos; };

// Weapon::manager is protected: this view reads the time since the cooldown stamp (what Weapon::cooldownReady computes inline)
struct WeaponPeek : public Weapon { float sinceCooldown() { return manager->getCurrentTime() - cooldownTime; }  void stampCooldown() { cooldownTime = manager->getCurrentTime(); } };

class BayesNetInstance;   // (w7: the stand-in with evaluateNetwork is dropped; BayesNet.h is included by the file that needs it)

// the per-mount record of Turret at +0x768 (0x28 B each, one per mount; the constructor's loop 0x442c10 sets +0 to 0x4989d and +0x20 to 1.0;
// GUESS names 0.2)
// a Vector<int> seen from the outside (count first, array at +0xc)
struct TurretIntList { int count; int size; short blk; short fl; int *array; };
struct TurretSlot
{
   int   id;          // +0x00
   Point3F aim;       // +0x04 (the aim point 0x499204 computes; 0x445960 averages them)
   float readiness;   // +0x10 (0x446524 stores min(1.0, projectile range ratio) here)
   float cooldownOk;  // +0x14 (0x4465e4: 1.0 when the weapon's cooldown is over)
   float ready;       // +0x18 (w7: the "Weapon Ready" state of the fire net; loadFireAI 0x445fc8 stores it)
   float fireProb;    // +0x1c (the output of the Bayes network; > 0.5 fires; GUESS name 0.3)
   float f20;         // +0x20 (1.0)
   BayesNetInstance *net;   // +0x24 (loadFireAI's network; 0x4461e0 creates it)
};

// what Turret +0x1038 points to (the turret's definition; only the mount count at +0x28 is read here; GUESS 0.2)
struct TurretDef
{
   int  id;           // +0x00 (the lookup key of 0x443020; GUESS)
   int  key4;            // +4 (GUESS 0.2: the key Turret::read of version < 6 compares)
   const char *shapeName;   // +8 (GUESS 0.3, passed to setShapeName)
   const char *hulkName;    // +0xc (GUESS 0.3, passed to setHulkName)
   char pad10[0x24 - 0x10];
   const char *str24;       // +0x24 (copied by 0x442f84; GUESS 0.2)
   int  mountCount;         // +0x28
   bool flag2c;             // +0x2c (copied to flagFE1)
};

// Base (W-004, 2026-11-24): Turret derives from the real StaticShape (staticShape_p.h; was: SimTSShape with padSS1[0x360-sizeof(SimTSShape)], queryId, padSS2).
// Evidence: RTTI StaticShape 0x768 B, Turret 0x1040 B; the Turret constructor 0x442ac4 starts its 0x28-byte array at 0x768 = sizeof(StaticShape);
// the retail Turret vtable 0x6b9ad8 (67 slots) keeps StaticShape's (0x6ba520, 67 slots): 49 entries identical, 18 overridden (0, 1, 2, 5, 7-14, 18, 25, 26,
// 56, 65, 66; lead's slot-by-slot read of the retail exe, 2026-11-24). No recon file emits the Turret vtable yet, so vtable_check.py cannot test it.
struct Obj54cbf0 { char pad[8]; void sub_54cbf0(float dt); };   // 0x54cbf0 (GUESS 0.1; the Obj9c8 of vehicle_p.h is a larger relative)
class Turret : public StaticShape
{
public:
   TurretSlot    slots[12];                  // +0x768 (12 = the most mounts a WeaponList holds; the real count is unknown)
   char          padSlotsEnd[0xe04 - 0x768 - 12 * sizeof(TurretSlot)];
   ShieldState   shield;                     // +0xe04 (GUESS 0.3: ShieldState::tick 0x465e34 is called on it by 0x444c78)
   Obj54cbf0     objE64;                     // +0xe64 (8 B; GUESS 0.1: its member 0x54cbf0 is called by 0x444c78)
   bool          noticeShown;                // +0xe6c (set by 0x443b38; GUESS name 0.2)
   char          padE6D[0xea0 - 0xe6d];
   Sensor        sensor;                     // +0xea0 (the Vehicle's sensor, 0x44 B; ctor 0x54d550 in the Turret ctor 0x442b45; was sensorEA0)
   char          padEE4[0xf34 - 0xee4];      // (was queryIdCopy +0xed4 = sensor.queryCopy, Sensor +0x34)
   DeltaTimer    timers[5];                  // +0xf34 (five reaction timers, 16 B each; GUESS; timers[4] at +0xf74 is reset by 0x446690)
   float         fld_f84, fld_f88;           // +0xf84, +0xf88 (GUESS 0.1: persisted by read/write 0x443cc8/0x443ee0)
   float         shotWindow;                 // +0xf8c (GUESS 0.2: read by balanceShots 0x446814)
   int fld_f90; float fld_f94;           // +0xf90, +0xf94 (GUESS 0.1: persisted)
   SimObject    *target;                     // +0xf98 (GUESS name 0.3: cleared by onDeleteNotify through setTarget)
   char          padF9C[0xfa0 - 0xf9c];
   WeaponArray  *weapons;                    // +0xfa0
   char          padFA4[0xfa8 - 0xfa4];
   int           defId;                      // +0xfa8 (the id 0x442f84 looks the definition up by; GUESS 0.3)
   float         timeNow;                    // +0xfac (the time of the last timer event; GUESS name 0.3)
   Point3F       aimAvg;                     // +0xfb0 (the mean of the slots' aim points; GUESS name 0.3, written by 0x445960)
   char          padFBC[0xfcc - 0xfbc];
   float         angA;                       // +0xfcc (w7 GUESS 0.3: an angle packUpdate sends as 16 bits of a turn, mask 0x400000)
   char          padFD0[0xfd4 - 0xfd0];
   float         angB;                       // +0xfd4 (w7 GUESS 0.3: the second angle of the same record)
   char          padFD8[0xfe0 - 0xfd8];
   bool          flagFE0;                    // +0xfe0 (set by setTarget when a target is held; GUESS name 0.2)
   bool          flagFE1;                    // +0xfe1 (copied from def +0x2c by 0x442f84; GUESS name 0.2)
   unsigned char firedMask;                  // +0xfe2 (mounts fired since the last update; GUESS 0.3)
   char          padFE3[0xfe4 - 0xfe3];
   TurretIntList nodeIds;                   // +0xfe4 (a Vector<int> as the constructor/destructor use it, 16 B; GUESS name 0.2)
   char          padFF4[0xff8 - 0xff4];
   float         fld_ff8, fld_ffc, fld_1000;  // +0xff8, +0xffc, +0x1000 (GUESS 0.1: persisted)
   char          pad1004[0x1024 - 0x1004];
   float         fld_1024, fld_1028;         // +0x1024, +0x1028 (GUESS 0.1: persisted)
   float         turretLock;                 // +0x102c (w7 GUESS 0.3: the "Turret Lock" state bound by 0x4461e0)
   char         *defString;                  // +0x1030 (a heap copy of def +0x24; GUESS name 0.2)
   char          padF1034[0x1038 - 0x1034];
   TurretDef    *def;                        // +0x1038

   BitSet32      orderFlags;                     // +0x103c: 0x4 autoFire, 0x100 active, 0x400 flagA, 0x800 flagB (GUESS names 0.2)

   Persistent::Base::Error read(StreamIO &sio, int version, int user);   // 0x443cc8 (slot 0)
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // 0x443ee0 (slot 1)
   void  setTarget(int id);                // 0x445480 (GUESS name 0.4: stores the object with this id in target (+0xf98) and sets or clears flag bits; strings/callees: clearNotify, deleteNotify, setTarget, setMaskBits)
   // setTurretOwner (HercPlugin consoleCallback case 0x17): retail 0x446ee4 searches the owner-id Vector<int> at +0x1014 (data +0x1020) for
   // the id, appends it when absent, clears the vector for id 0; 0x446ff8 is the argc == 4 form. GUESS names 0.3 (sources.py: no 1999 name;
   // moved here 2026-11-30 from hercPlugin_p3.cpp's stub Turret, W-061).
   void  addOwnerId(int id);                    // 0x446ee4 (224 B)
   void  removeOwnerId(int id);                 // 0x446ff8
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
   bool  processArguments(int argc, const char **argv);  // 0x443054 (slot 10)
   void  onDeleteNotify(SimObject *obj);        // 0x4435dc (slot 18)
   void  setQueryIdVirt(int id);                // 0x443458 (slot 66, retail name Turret::StaticShape_vfunc_66; the fork/Tribes name is unknown)
   bool  onSimTriggerEvent(const SimEvent *ev); // 0x443a24
   bool  onSimMessageEvent(const SimEvent *ev); // 0x443778
   bool  onSimTimerEvent(const SimEvent *ev);   // 0x4436b4
   void  tick();                                // 0x444c78 (GUESS name)
   void  clientTick();                          // 0x444da4 (GUESS name)
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);    // 0x444538 (slot 25)
   void  unpackUpdate(Net::GhostManager *gm, BitStream *stream);              // 0x444824 (slot 26)
   void  inspectRead(Inspect *insp);            // 0x444100 (slot 11)
   void  inspectWrite(Inspect *insp);           // 0x444358 (slot 12)
   bool  onSimDamageEvent(const SimEvent *ev);  // 0x443814
   bool  onCollisionImageQuery(SimQuery *q);   // 0x443b78 (GUESS 0.3)
   void  averageAim();                          // 0x445960 (GUESS 0.3)
   void  sub_445a58(Point3F p);                 // 0x445a58 (GUESS 0.1, not written)
   void  setDef(int id);                        // 0x442f84 (GUESS 0.3)
   void  sub_4431b0();                          // 0x4431b0 (w7; called by inspectRead; resets orderFlags to 4; not written here)
   bool  sub_4461e0(char *name);               // 0x4461e0 (the name turret_q3.cpp calls it by; w7 GUESS 0.3 loadFireNet: loads the .ai net by name for every mount and binds its five state names)
   void  sub_443094();                          // 0x443094 (GUESS 0.1, not written)
   void  setNodeBytes(char b);                  // 0x443c38 (GUESS 0.2)
   bool  onEvent419(const SimEvent *ev);        // 0x443694 (GUESS)
   bool  onImageTransformQuery(SimQuery *q);
   bool  onRenderQueryImage(SimQuery *q);
   bool  onEvent44a(const SimEvent *ev);        // 0x4436a8 (GUESS; retail returns whatever the callee left in eax)
   bool  onIssueOrderEvent(TurretOrderEv *ev);   // 0x446c90
   bool  orderSetTarget(TurretOrderEv *ev);        // 0x446ce4 (GUESS)
   bool  orderAutoFire(TurretOrderEv *ev);              // 0x446cf0 (GUESS)
   bool  orderFlagA(TurretOrderEv *ev);                 // 0x446d1c (GUESS)
   bool  orderActive(TurretOrderEv *ev);                // 0x446d4c (GUESS)
   bool  orderFlagB(TurretOrderEv *ev);                 // 0x446d9c (GUESS)
};
#endif
