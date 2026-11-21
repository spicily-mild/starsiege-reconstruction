// Reconstruction (private header of tank_p1*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared Tank is
// unknown. Every name is a GUESS (confidence 0.2-0.4 unless a string or a script names it). Layout evidence: retail RTTI Tank 3,312 B
// (0xcf0; type descriptor 0x430b4c, base Vehicle 2,864 B = 0xb30, vtable 0x6b911c, 77 slots) and the offsets the retail 1.000
// functions 0x42dafc-0x430918 use (decompilation data/ghidra_export_retail). Tank's own members start at 0xb30. The Vehicle members
// below are the ones these functions touch, taken over from herc_p.h (the Herc file is the twin: the same Vehicle base, the same
// stepGate/tick/onAdd shapes); the rest is padding at its real offsets. Vehicle virtuals from slot 55 are stubs named by slot number.
#ifndef _TANK_P_H_
#define _TANK_P_H_
#define _HERC_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simGame.h"
#include "tVector.h"
#include "inspect.h"
#include "simEv.h"
#include "simAction.h"
#include "simResource.h"
#include <resManager.h>
#include "simRenderGrp.h"
#include "simCollision.h"
#include <m_mat3.h>
#include <timer.h>

// A count and up to 12 weapon ids (13 bytes), as in Weapon.h
struct WeaponList
{
   unsigned char count;
   unsigned char ids[12];
};
class WeaponArray : public SimSet
{
public:
   char   pad60[0xe4 - 0x60];
   unsigned char firedMask;              // +0xe4
   char   pade5[0x10c - 0xe5];
   WeaponArray();                        // 0x496204
   void   setSelection(WeaponList *src); // 0x496284
   int    getCount();                    // 0x495b28 (Weapon.h)
   void   aimAll(float *angles, TMat3F *base, char force);   // 0x496128 (Weapon.h)
};
// The effect manager object (found in the sim manager by id 0x15); a stub, as in Weapon.h (names GUESSES 0.2)
class EffectManager : public SimObject
{
public:
   int   isPlaying(int handle);          // 0x5aedac
   void  stop();                         // 0x5af654
   void  release();                      // 0x5af6fc (GUESS 0.2)
   void  setTransform(TMat3F *tm, const Point3F &p);   // 0x5af72c
   int   create(int id, TMat3F *tm, const Point3F &p);   // 0x5aefe8
};    // 268 B in retail (Weapon.h); only passed around and sent queries/events here


// What Vehicle +0x594 points to (owned; deleted through its virtual destructor). A stub: the flag at +0x44 and one member (0x4bc124). GUESS (0.2).
class AimObj
{
public:
   virtual ~AimObj();
   char   pad04[0x44 - 4];
   char   flag44;                        // +0x44
   void   sub_4bc124();
};

// A control axis (the objects at Vehicle +0x5b0..+0x5bc); functions 0x483d68, 0x483fa4, 0x4843b0, 0x4843e0, 0x484428. GUESS (0.2).
struct Axis
{
   char   pad[0x44];
   float  value;                         // +0x44
};
struct IntRef
{
   int    *p;
   int    get() { return p ? *p : 0; }   // GUESS 0.3: retail reads it through an inline member (lea this, test, load)
};
struct Sub04 { char pad[0x20]; char f20; };   // what +0xb04 points to (GUESS 0.2: a flag byte at +0x20 blocks the controls)
struct Navigator
{
   char   pad[0x195];
   char   flag195;                       // +0x195 (set to the same value navInit was given)
};

// What +0x204 of a vehicle points to (the vehicle definition read from the datablock scripts, 1999 `hercData`). GUESS names.
class VehicleDef
{
public:
   int   id0;                            // +0x00
   int   id;                             // +0x04 (the lookup 0x49aacc compares it with the vehicle id)
   char  pad08[0x0c - 0x08];
   char  noSim;                          // +0x0c (GUESS 0.2: set -> the per-step client/ghost/aim work is skipped)
   char  pad0d[0x54 - 0x0d];
   float unk54;                          // +0x54 (passed to the navigator setup; a float: retail pushes it from memory)
   char  pad58[0x110 - 0x58];
   char  smooth;                         // +0x110 (GUESS 0.3: 0 = the aim angles jump to their targets, else they ease by aimRate)
   char  pad111[0x118 - 0x111];
   int   numSlots;                       // +0x118
   char  pad11c[0x128 - 0x11c];
   unsigned char numBytes;               // +0x128
   char  pad129[0x158 - 0x129];
   unsigned char bytes[0x164 - 0x158];   // +0x158 (copied into a local buffer for the weapon array)
   short slots[18];                      // +0x164 (numSlots shorts, copied to the vehicle at +0x728; the array runs on past +0x188)
   float aimRate;                        // +0x188 (GUESS 0.3: the largest change of an aim angle per second)
   short slotsTail[6];                   // +0x18c
   int   soundId;                        // +0x1a0 (GUESS 0.3: the id of the vehicle's looping sound; -1: none)
};

// Retail: a global Vector of the Tank definitions (0x71e484 count, 0x71e490 array; its static constructor
// and destructor are in the end block of the file). GUESS name.
extern Vector<VehicleDef *> tankDefs;

struct AimData
{
   Point3F a;                            // +0 (reset on the vehicle sets a.x only through v450; kept as one block)
   Point3F b;                            // +0xc (1.3066, 0, 0 after reset)
   int d6;
};

// The 0x2e4-byte record at Vehicle +0x598 (allocated by Tank::onAdd on clients, constructor 0x481f34); only what onAdd uses. GUESS (0.2).
struct HercImage
{
   HercImage();                          // 0x481f34
   char   pad00[0x58];
   TMat3F xform;                         // +0x58
   char   pad8c[0x234 - 0x8c];
   int    unk234;                        // +0x234
   char   pad238[0x2e4 - 0x238];
};

float tmatHeading(TMat3F *tm);            // 0x4793e0 (GUESS 0.2: the heading of a transform)

class Vehicle : public SimMovement
{
public:
   Vehicle();                            // 0x4670f8
   ~Vehicle();                           // virtual in retail (slot 7); the base destructor
   char   pad1fc[4];
   // ---- 0x200 .. 0xb30; names GUESSES (0.2), only what the Tank functions of this file use ----
   int    vehicleId;                     // +0x200
   VehicleDef *def;                      // +0x204
   char   pad208[0x209 - 0x208];
   bool   ready;                         // +0x209 (set at the end of the initialisation, vfunc 67)
   bool   flag20a;                       // +0x20a (set for the vehicle the local player drives?)
   char   pad20b[0x210 - 0x20b];
   int    mode;                          // +0x210 (0: normal, 1 and 2: other modes)
   char   pad214[0x220 - 0x214];
   char   zone220[0x14];                 // +0x220 (memset by reset)
   char   pad234[0x2f4 - 0x234];
   Navigator *nav;                // +0x2f4 (the Navigator object)
   char   pad2f8[0x2fd - 0x2f8];
   bool   flag2fd;                       // +0x2fd
   char   pad2fe[0x314 - 0x2fe];
   int    controlType;                   // +0x314 (0x800 = remote?)
   WeaponArray *weapons;                 // +0x318
   char   pad31c[0x32d - 0x31c];
   char   idString[0x33c - 0x32d];       // +0x32d (the id as text, passed to the scripts)
   char   scriptA[0x344 - 0x33c];        // +0x33c (script event names, GUESS)
   char   scriptB[0x350 - 0x344];        // +0x344
   char   pad350[0x42c - 0x350];
   int    unk42c;                        // +0x42c (-1: none)
   bool   disabled;                      // +0x430
   char   pad431[0x444 - 0x431];
   Point3F aimVec;                       // +0x444 (zeroed by the camera-mount event)
   Point3F v450;                         // +0x450 (reset: 1.3066 (0x3fa78d36), 0, 0)
   AimData aimBlock;                     // +0x45c (0x1c B; the aim vector, see updateAimVector)
   TMat3F xform;                         // +0x478 (its translation at +0x28 = +0x4a0)
   TMat3F xform2;                        // +0x4ac (copied into the camera query reply)
   char   pad4e0[0x4ec - 0x4e0];
   bool   controlled;                    // +0x4ec (a char: retail tests it with cmp byte ptr)
   char   pad4ed[0x4f0 - 0x4ed];
   float  unk4f0, unk4f4, unk4f8, unk4fc, unk500;   // +0x4f0..+0x500
   int    unk504;                        // +0x504
   char   pad508[0x594 - 0x508];
   AimObj *obj594;                       // +0x594 (owned, deleted by the destructor)
   HercImage *image;                     // +0x598
   char   pad59c[0x5b0 - 0x59c];
   Axis  *axisA;                         // +0x5b0 (control axis objects: 0x5b0, 0x5b4, 0x5b8, 0x5bc)
   Axis  *axisB;                         // +0x5b4
   Axis  *axisC;                         // +0x5b8
   Axis  *axisD;                         // +0x5bc
   char   pad5c0[0x5d0 - 0x5c0];
   BitSet32 flags5d0;                    // +0x5d0
   BitSet32 flags5d4;                    // +0x5d4 (bit 0x40: powered)
   BitSet32 flags5d8;                    // +0x5d8 (bit 1: remote/ghost-controlled?)
   char   pad5dc[0x604 - 0x5dc];
   int    unk604;                        // +0x604
   char   pad608[0x69c - 0x608];
   int    unk69c;                        // +0x69c
   char   pad6a0[0x728 - 0x6a0];
   short  slotCopy[1];                   // +0x728 (VehicleDef::slots are copied here)
   char   pad72a[0x9ac - 0x72a];
   float  unk9ac, unk9b0, unk9b4;        // +0x9ac..
   char   pad9b8[0x9c8 - 0x9b8];
   char   timer9c8[8];                   // +0x9c8 (an object with a member taking the step time, 0x54cbf0)
   bool   powered;                       // +0x9d0
   char   pad9d1[0xa04 - 0x9d1];
   IntRef refA04;                        // +0xa04 (an object with one pointer; get() reads through it)
   char   padA08[0xb04 - 0xa08];
   Sub04 *ptrB04;                        // +0xb04
   char   padB08[0xb30 - 0xb08];
   virtual bool processEvent(const SimEvent *);
   virtual bool processQuery(SimQuery *);
   virtual void inspectRead(Inspect *);
   virtual void inspectWrite(Inspect *);
   virtual bool onAdd();
   virtual void onRemove();
   virtual void onDeleteNotify(SimObject *);
   virtual void vfunc55();
   virtual void vfunc56();
   virtual void setPowered(bool on);       // slot 57 (retail name Vehicle::setPowered)
   virtual void vfunc58();
   virtual void vfunc59();
   virtual void initShapeNodes();        // slot 60 (retail name Vehicle::initShapeNodes)
   virtual int vfunc61();
   virtual void vfunc62();
   virtual void *vfunc63();
   virtual void setVehicleType(int id);  // slot 64 (retail name Vehicle::setVehicleType, scripting tables)
   virtual bool vfunc65();
   virtual void loadSoundAnimEvents();   // slot 66 (retail name Vehicle::loadSoundAnimEvents, scripting tables)
   virtual void initialize();            // slot 67 (retail name Vehicle::initialize, scripting tables)
   virtual void vfunc68();
   virtual void updateAimVector();       // slot 69 (retail name Vehicle::updateAimVector, scripting tables)
   virtual void vfunc70();
   virtual void vfunc71();
   virtual void vfunc72();
   virtual void vfunc73();
   virtual void vfunc74();
   virtual void vfunc75();
   virtual void vfunc76();
   void   recalcMass();                  // 0x467ef8 (retail name Vehicle::recalcMass)
   void   setTransformMat(TMat3F *tm);   // 0x586508 (GUESS 0.2: a SimMovement member)
   bool   baseMessageEvent(const SimMessageEvent *ev);   // 0x46ab2c (GUESS)
   bool   baseActionEvent(const SimActionEvent *ev);   // 0x46b6f8 (GUESS 0.2: the Vehicle handler of the other actions)
   bool   isFlagged() const { return flags5d8.test(1); }
   bool   isFlag10() const { return flags5d8.test(0x10); }
   bool   isMode0() { return mode == 0; }                  // inline in retail (GUESS names)
   bool   isPlayable() { return mode == 0 && !disabled; }   // inline in retail (the 0x49afbc test)
};


// Tank +0xbbc and +0xbd4 are Tribes Timer objects (0x18 B, #pragma option -a4: bool, int64, double, ulong): constructor 0x55dcb8 (timer.cpp
// Timer::Timer), reset 0x55dcf4, getElapsed 0x55dd14.

struct EmptyMember
{
   int    v;
   EmptyMember() {}
};

// Tank layout from retail: reset (0x42ea8c) zeroes 0xb34 (0x34 B), 0xb68 (0x54 B), 0xbec (0x40 B), 0xc2c (0x10 B), 0xc3c (0x18 B),
// 0xc54 (0x24 B), 0xcb8 (0x38 B) with memset calls; the members inside are named from the functions that use them (GUESSES 0.2-0.3).
namespace SimGui
{
// Retail RTTI: SimGui::HudManager 0x288 B (type descriptor 0x4309e0, in the Tank file), base SimObject. A stub: only the two members Tank calls.
class HudManager : public SimObject
{
public:
   char   pad4c[0x288 - 0x4c];
   void   setVehicle(Vehicle *v);        // 0x509640 (GUESS 0.2)
   void   show(int panel);               // 0x5098ac (GUESS 0.2: switches one HUD panel on)
};
}
// The event that puts a weapon on a mount (type 0x44a; retail RTTI: WeaponArrayMountEvent 40 B, base SimEvent; see Weapon.h). Its inline
// constructor (the three vtable stores and the SimEvent defaults) is expanded in Tank::processEvent in retail, so the class is declared here.
class WeaponArrayMountEvent : public SimEvent
{
public:
   int   mount;                          // +0x20
   int   weaponType;                     // +0x24
   WeaponArrayMountEvent() { type = 0x44a; flags.set(1); flags.set(8); }
};
struct TankEvent24 : public SimEvent
{
   int    a20;
   float  b24;
};

class Tank : public Vehicle
{
public:
   Resource<SimActionMap> sae;           // +0xb30 (the sound/animation events, "Herc.sae" as in Herc; unlocked by the destructor)
   char   zoneB34[0x34];                 // +0xb34
   EmptyMember emptyB68;                 // +0xb68 (a member with an empty inline constructor: retail only takes its address, as in Herc)
   char   zoneB6c[0x54 - 4];             // +0xb6c (reset memsets 0xb68, 0x54 B)
   Timer  watchA;                     // +0xbbc
   Timer  watchB;                     // +0xbd4
   char   zoneBec[1];                    // +0xbec (reset memsets 0x40 B from here)
   bool   flagBed;                       // +0xbed
   char   zoneBee[0x3e];
   float  stepDelta;                     // +0xc2c (time since the last step, set by stepGate)
   float  lastStep;                      // +0xc30
   float  prevStep;                      // +0xc34
   char   inStepC38;                     // +0xc38 (set around a stepIfDue in the render query)
   char   padc39[3];
   char   flagC3c;                       // +0xc3c (memset by reset: 0x18 B from here)
   char   padc3d[7];
   int    unkC44;                        // +0xc44
   char   flagC48;                       // +0xc48
   char   padc49[3];
   int    unkC4c;                        // +0xc4c
   float  unkC50;                        // +0xc50
   char   zoneC54[0x24];                 // +0xc54 .. 0xc78
   int    unkC78;                        // +0xc78
   bool   sndPlaying;                    // +0xc7c (GUESS 0.3: the looping sound is playing)
   bool   sndStopped;                    // +0xc7d
   int    sndHandle;                     // +0xc80
   RMat3F *turretMat;                    // +0xc84 (GUESS 0.3: the matrix the aim angle is written into; its setter is 0x64d678)
   float  unkC88;                        // +0xc88 (a turn angle, eased by aimStep towards unkCb4)
   float  unkC8c, unkC90, unkC94, unkC98, unkC9c, unkCa0, unkCa4;   // +0xc8c..
   char   padca8[4];
   char   flagCac;                       // +0xcac
   char   padcad[3];
   float  unkCb0, unkCb4;                // +0xcb0 and +0xcb4: the target angles (aimStep eases aimVec.x towards unkCb0 and unkC88 towards unkCb4)
   char   zoneCb8[0x38];                 // +0xcb8 .. 0xcf0
   Tank();                               // 0x42ed88
   Tank(int type, int control);          // 0x42edd4
   ~Tank();                              // 0x42ee70
   void   reset();                       // 0x42ea8c (GUESS 0.3: clears the state; called by both constructors)
   static VehicleDef *findDef(int id);   // 0x42ea54
   bool   stepGate(float interval);      // 0x42eed4
   void   onSimTimerEvent();             // 0x42ef30
   void   stepIfDue();                   // 0x42ef4c
   void   tick();                        // 0x42ef94
   void   sub_43579c();                  // GUESS names: sub_ADDR = a Tank function after this run (or not yet written), name unknown
   void   sub_434788();
   void   sub_434bf0();
   void   sub_432cd8();
   void   sub_430f70();
   void   sub_4336e8();
   bool   sub_434434(const SimEvent *ev);
   bool   sub_471854(const SimEvent *ev);   // a Vehicle member in retail
   bool   sub_475b18(const SimEvent *ev);   // a Vehicle member in retail
   void   sub_431064();
   bool   sub_432a80(SimQuery *q);
   float  sub_471734();   // a Vehicle member in retail
   void   sub_432790();
   void   sub_435478();
   void   aimStep();                     // 0x42f278 (GUESS 0.3: eases the turret/aim angles, ends with the virtual at slot 69)
   void   soundStart();                  // 0x42fa44 (GUESS 0.3: start the looping vehicle sound)
   void   soundStop();                   // 0x42fadc
   void   soundUpdate(TMat3F *tm, const Point3F &vel);   // 0x42fb3c
   // ---- virtuals this file defines (retail vtable 0x6b911c slot) ----
   virtual bool processEvent(const SimEvent *);          // slot 8, 0x42f510
   virtual bool processQuery(SimQuery *);                // slot 9, 0x430674
   virtual void inspectRead(Inspect *);                  // slot 11, 0x42fce8
   virtual void inspectWrite(Inspect *);                 // slot 12, 0x42fe64
   virtual bool onAdd();                                 // slot 13, 0x42fbfc
   virtual void onRemove();                              // slot 14, 0x42fcd4
   virtual void onDeleteNotify(SimObject *);             // slot 18, 0x42fccc
   virtual void setPowered(bool on);                     // slot 57, 0x42fbb4
   virtual void initialize();                            // slot 67, 0x42f884
   bool   onSimMessageEvent(const SimMessageEvent *ev);  // 0x430318 (processEvent case 0x401)
   bool   onSimActionEvent(const SimActionEvent *ev);    // 0x42ff44 (processEvent case 0x40b)
   bool   onSimRenderQueryImage(SimRenderQueryImage *q); // 0x430330 (processQuery case 0x402)
   bool   onSimCameraQuery(SimCameraQuery *q);           // 0x430730 (processQuery case 0x400)
   bool   onSimObjectTransformQuery(SimQuery *q);        // 0x4308fc (processQuery case 0x401)
   virtual void loadSoundAnimEvents();                   // slot 66, 0x43080c
};
#endif
