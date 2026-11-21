// Reconstruction (private header of herc_p1.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared Herc
// is unknown. Every name is a GUESS (confidence 0.2-0.4 unless a string or a script names it). Layout evidence: retail RTTI Herc 3,360 B
// (0x49c40c, base Vehicle 2,864 B = 0xb30, vtable 0x6c7ad4, 77 slots) and the offsets the retail 1.000 functions 0x49aacc-0x49c4c4 use
// (decompilation data/ghidra_export_retail). Herc's own members start at 0xb30; the Vehicle members below are only the ones these
// functions touch (the rest is padding at its real offsets). SimMovement is the Tribes class (508 B in retail, as in
// vehicleOrders.h). Vehicle virtuals from slot 55 are stubs named by slot number (retail names from the scripting project's tables
// are in the comments).
#ifndef _HERC_P_H_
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

class WeaponArray : public SimSet
{
public:
   char   pad60[0xe4 - 0x60];
   unsigned char firedMask;              // +0xe4
};    // 268 B in retail (Weapon.h); only passed around and sent queries/events here
class Herc;

// What +0x204 of a vehicle points to (the vehicle definition read from the datablock scripts, 1999 `hercData`). GUESS names.
class VehicleDef
{
public:
   int   id0;                            // +0x00
   int   id;                             // +0x04 (the lookup 0x49aacc compares it with the vehicle id)
   char  pad08[0x54 - 0x08];
   float unk54;                          // +0x54 (passed to the navigator setup; a float: retail pushes it from memory)
   char  pad58[0x118 - 0x58];
   int   numSlots;                       // +0x118
   char  pad11c[0x128 - 0x11c];
   unsigned char numBytes;               // +0x128
   char  pad129[0x158 - 0x129];
   unsigned char bytes[0x164 - 0x158];   // +0x158 (copied into a local buffer for the weapon array)
   short slots[1];                       // +0x164 (numSlots shorts, copied to the vehicle at +0x728)
};

// Retail: a global Vector of the Herc definitions (0x7208d0 count, 0x7208dc array; initial size 5, static constructor 0x49c3ec,
// destructor 0x49c3fc). GUESS name.
extern Vector<VehicleDef *> hercDefs;

struct AimData
{
   int d[7];
};

// The 0x2e4-byte record at Vehicle +0x598 (allocated by Herc::onAdd on clients, constructor 0x481f34); only what onAdd uses. GUESS (0.2).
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
   // ---- 0x200 .. 0xb30; names GUESSES (0.2), only what the Herc functions of this file use ----
   int    vehicleId;                     // +0x200
   VehicleDef *def;                      // +0x204
   char   pad208[0x209 - 0x208];
   bool   ready;                         // +0x209 (set at the end of the initialisation, vfunc 67)
   bool   flag20a;                       // +0x20a (set for the vehicle the local player drives?)
   char   pad20b[0x210 - 0x20b];
   int    mode;                          // +0x210 (0: normal, 1 and 2: other modes)
   char   pad214[0x2f4 - 0x214];
   void  *nav;                           // +0x2f4 (the Navigator object)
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
   float  aimA;                          // +0x444
   float  aimB;                          // +0x448
   float  aimC;                          // +0x44c
   char   pad450[0x45c - 0x450];
   AimData aimBlock;                     // +0x45c (0x1c B; the aim vector, see updateAimVector)
   TMat3F xform;                         // +0x478 (its translation at +0x28 = +0x4a0)
   TMat3F xform2;                        // +0x4ac (copied into the camera query reply)
   char   pad4e0[0x4ec - 0x4e0];
   char   controlled;                    // +0x4ec (a char: retail tests it with cmp byte ptr)
   char   pad4ed[0x4f0 - 0x4ed];
   float  unk4f0, unk4f4, unk4f8, unk4fc, unk500;   // +0x4f0..+0x500
   int    unk504;                        // +0x504
   char   pad508[0x594 - 0x508];
   SimObject *obj594;                    // +0x594 (owned, deleted by the destructor)
   HercImage *image;                     // +0x598
   char   pad59c[0x5b0 - 0x59c];
   void  *axisA;                         // +0x5b0 (control axis objects: 0x5b0, 0x5b4, 0x5b8, 0x5bc)
   void  *axisB;                         // +0x5b4
   void  *axisC;                         // +0x5b8
   void  *axisD;                         // +0x5bc
   char   pad5c0[0x5d0 - 0x5c0];
   BitSet32 flags5d0;                    // +0x5d0
   BitSet32 flags5d4;                    // +0x5d4 (bit 0x40: powered)
   BitSet32 flags5d8;                    // +0x5d8 (bit 1: remote/ghost-controlled?)
   char   pad5dc[0x69c - 0x5dc];
   int    unk69c;                        // +0x69c
   char   pad6a0[0x728 - 0x6a0];
   short  slotCopy[1];                   // +0x728 (VehicleDef::slots are copied here)
   char   pad72a[0x9ac - 0x72a];
   float  unk9ac, unk9b0, unk9b4;        // +0x9ac..
   char   pad9b8[0x9c8 - 0x9b8];
   char   timer9c8[8];                   // +0x9c8 (an object with a member taking the step time, 0x54cbf0)
   bool   powered;                       // +0x9d0
   char   pad9d1[0xa04 - 0x9d1];
   int  **ptrA04;                        // +0xa04
   char   padA08[0xb04 - 0xa08];
   char  *ptrB04;                        // +0xb04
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
   virtual void vfunc57();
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
   bool   baseMessageEvent(const SimMessageEvent *ev);   // 0x46ab2c (GUESS)
   bool   isFlagged() const { return flags5d8.test(1); }
   bool   isFlag10() const { return flags5d8.test(0x10); }   // inline in retail (GUESS)
   bool   isMode0() { return mode == 0; }                  // inline in retail (GUESS names)
   bool   isPlayable() { return mode == 0 && !disabled; }   // inline in retail (the 0x49afbc test)
};

// The 0x18-byte timer object at Herc +0xbc0 and +0xbd8 (constructor 0x55dcb8, restart 0x55dcf4, elapsed 0x55dd14). GUESS (0.2).
class StopWatch
{
public:
   char   pad[0x18];
   StopWatch();                          // 0x55dcb8
   void   restart();                     // 0x55dcf4
   float  elapsed();                     // 0x55dd14
};

struct EmptyMember
{
   int    v;
   EmptyMember() {}
};

class Herc : public Vehicle
{
public:
   Resource<SimActionMap> sae;           // +0xb30 (the "Herc.sae" sound/animation events, unlocked by the destructor)
   SimObject *unkB34;                    // +0xb34 (an object notified through onDeleteNotify)
   char   padb38[0xb6c - 0xb38];
   EmptyMember unkB6c;                   // +0xb6c (a member with an empty inline constructor: retail only takes its address)
   char   padb70[0xbc0 - 0xb70];
   StopWatch watchA;                     // +0xbc0
   StopWatch watchB;                     // +0xbd8
   char   padbf0[0xbf1 - 0xbf0];
   bool   flagBf1;                       // +0xbf1
   char   padbf2[0xc50 - 0xbf2];
   int    unkC50, unkC54, unkC58;        // +0xc50.. (set to 2 by initialize)
   char   padc5c[0xcb4 - 0xc5c];
   float  stepDelta;                     // +0xcb4 (time since the last step, set by stepGate)
   float  lastStep;                      // +0xcb8
   float  prevStep;                      // +0xcbc
   char   padcc0[0xcc4 - 0xcc0];
   int    unkCc4;                        // +0xcc4
   char   padcc8[0xccc - 0xcc8];
   float  unkCcc;                        // +0xccc
   char   padcd0[0xcd8 - 0xcd0];
   float  unkCd8;                        // +0xcd8
   char   padcdc[0xce4 - 0xcdc];
   int    unkCe4;                        // +0xce4
   char   padce8[0xd04 - 0xce8];
   char   unkD04[0xd20 - 0xd04];         // +0xd04 (an object, returned by vfunc 63)
   Herc();                               // 0x49ada0
   Herc(int type, int control);          // 0x49adf4
   ~Herc();                              // 0x49ae98
   void   reset();                       // 0x49ab04 (GUESS 0.3: clears the state; called by both constructors)
   static VehicleDef *findDef(int id);   // 0x49aacc
   bool   stepGate(float interval);      // 0x49aefc
   void   onSimTimerEvent();             // 0x49af58 (retail name from the scripting tables: processEvent case 0x40a)
   void   stepIfDue();                   // 0x49af74 (GUESS 0.2)
   void   tick();                        // 0x49afbc (GUESS 0.2: the per-step update, called by the two above)
   void   sub_49eb08();                  // GUESS names: sub_ADDR = a Herc function of the next 1999 file, name unknown
   void   sub_49e6b4();
   void   sub_4a3534();
   void   sub_49c5b0();
   void   sub_4a2f4c();
   void   sub_4a02c4();
   void   sub_4a298c();
   float  sub_471734();
   bool   sub_4a2c70(SimQuery *q);
   void   sub_49d1b8();
   // ---- virtuals this file defines (retail vtable 0x6c7ad4 slot; the constructor and destructor stay in the draft only) ----
   virtual bool processEvent(const SimEvent *);          // slot 8, 0x49b26c
   virtual bool processQuery(SimQuery *);                // slot 9, 0x49c148
   virtual void inspectRead(Inspect *);                  // slot 11, 0x49b884
   virtual void inspectWrite(Inspect *);                 // slot 12, 0x49ba00
   virtual bool onAdd();                                 // slot 13, 0x49b79c
   virtual void onRemove();                              // slot 14, 0x49b774
   virtual void onDeleteNotify(SimObject *);             // slot 18, 0x49b86c
   // inline virtuals (emitted after the type descriptor in retail)
   virtual void loadSoundAnimEvents();                   // slot 66, 0x49c2e0
   virtual void initialize();                            // slot 67, 0x49b5ec
   virtual int vfunc61() { return 6; }                   // 0x49c46c
   virtual void *vfunc63() { return &unkD04; }           // 0x49c474 (the object at +0xd04)
   virtual bool vfunc65() { return mode == 0; }          // 0x49c47c
   virtual void vfunc68() {}                             // 0x49c490
   bool   onSimMessageEvent(const SimMessageEvent *ev);  // 0x49be10 (retail name from the scripting tables is Vehicle::onSimMessageEvent)
   bool   onSimActionEvent(const SimActionEvent *ev);    // 0x49bae0 (processEvent case 0x40b; GUESS 0.4: the actions 0x7a121.. are the controls)
   bool   onSimRenderQueryImage(SimRenderQueryImage *q); // 0x49be28 (processQuery case 0x402; retail name Herc::getCollisionSphere is a script-table guess)
   bool   onSimCameraQuery(SimCameraQuery *q);           // 0x49c204 (processQuery case 0x400)
   bool   onSimObjectTransformQuery(SimQuery *q);        // 0x49c3d0 (processQuery case 0x401)
};
#endif
