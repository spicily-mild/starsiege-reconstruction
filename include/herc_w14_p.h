// hercw14 private copy of herc_p.h (nothing else includes it) with additions marked hercw14; request list in the report.
// Reconstruction (private header of herc_p1.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared Herc
// is unknown. Every name is a GUESS (confidence 0.2-0.4 unless a string or a script names it). Layout evidence: retail RTTI Herc 3,360 B
// (0x49c40c, base Vehicle 2,864 B = 0xb30, vtable 0x6c7ad4, 77 slots) and the offsets the retail 1.000 functions 0x49aacc-0x49c4c4 use
// (decompilation data/ghidra_export_retail). Herc's own members start at 0xb30; the Vehicle members below are only the ones these
// functions touch (the rest is padding at its real offsets). SimMovement is the Tribes class (508 B in retail, as in
// vehicleOrders.h). Vehicle virtuals from slot 55 are stubs named by slot number (retail names from the scripting project's tables
// are in the comments).
#ifndef _HERC_W14_P_H_
#define _HERC_W14_P_H_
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
#include "ts_shapeinst.h"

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
   void   sub_4964f4(void *list);        // 0x4964f4 (tank3 GUESS 0.2: sets up the weapons from the definition's list at +0x128)
   void   updateAll();                   // 0x496168 (as Weapon.h, swapped Weapon_p7/flyer_vg1/turret_p8 use it; was the free stand-in sub_496168(WeaponArray*) in herc_sx1/tank_ua1, 2026-12-04)
};
// (was the stand-in class EffectManager, the simulation object 0x15: it is Sfx::Manager of soundFX.h; 2026-11-26, 74th session the
// drafts use soundFX.h: isPlaying -> selectHandle 0x5aedac, create -> playAt 0x5aefe8, sub_5af408/start -> play 0x5af408/0x5af5d0)


// The object at Vehicle +0x594 is an ESShapeInstance (esShapeInstance.h, the one definition; the stand-in member names of this header
// are mapped to it there).
#include "esShapeInstance.h"
// a node transform of the shape instance: the same 13 dwords as a TMat3F, but retail copies it with one `rep movsd`, so it is a plain struct
struct NodeXform { int flags; float m[9]; float p[3]; };
// was struct Shape (stand-in: radius +4, center +8, findNode/findDetail; vehicle_p.h also count0c0 +0xc0) = TS::Shape (fRadius, fCenter,
// fDetails.size(); W-008, 2026-11-24, layout from Dynamix's June 1999 dmts3.pdb). was struct ShapeHdr { pad[0x14]; ShapeDef *def; } = the
// ResourceObject (+0x14 resource) and struct ShapeDef { pad[0xc0]; int count; } = TS::Shape (+0xc0 fDetails.element_count).
// was struct ShapeNode (stand-in: mat +0, parentMat +4, flag9 +9, next +0x10, child +0x14) = TS::ShapeInstance::NodeInstance
// (fpTransform, fpParentTransform, fActive, fpNext, fpChild; ts_shapeInst.h, same offsets; W-014, 2026-11-25).

// A control axis (the objects at Vehicle +0x5b0..+0x5bc); functions 0x483d68, 0x483fa4, 0x4843b0, 0x4843e0, 0x484428. GUESS (0.2).
struct Axis
{
   char   pad[0x44];
   float  value;                         // +0x44
   float  scale;                         // +0x48 (GUESS 0.2: the gain the controls multiply the value with)
   void   clear();                       // 0x430bd0 (GUESS 0.3: value = 0)
   float  get();                         // 0x430bd8 (GUESS 0.3: updates from the device (0x484010), returns value)
};
struct IntRef
{
   int    *p;
   int    get() { return p ? *p : 0; }   // GUESS 0.3: retail reads it through an inline member (lea this, test, load)
};
struct Sub04 { char pad[0x20]; char f20; };   // what +0xb04 points to (GUESS 0.2: a flag byte at +0x20 blocks the controls)
struct NavTarget { char pad[0x48]; BitSet32 flags48; char pad4c[0x214 - 0x4c]; int unk214; };   // tank4 GUESS 0.2 (a Vehicle)
class Vehicle;
struct Navigator
{
   char   pad[0x78];
   void   sub_42a1e0(SimObject *obj);   // 0x42a1e0 (hercw14: aiManeuver_p.h name; a member of the real Navigator)
   NavTarget *target78;                  // +0x78 (tank4 GUESS 0.2: the object the navigator follows; a Vehicle: +0x48 flags, +0x214)
   char   pad7c[0xa4 - 0x7c];
   int    unkA4;
   char   pada8[0xe4 - 0xa8];
   int    maneuver;                      // +0xe4 (tank4: 7 is tested by sub_432cd8; as vehicleOrders.h)
   char   pade8[0x195 - 0xe8];
   char   flag195;                       // +0x195 (set to the same value navInit was given)
   void   sub_429e54(int a, int b);      // 0x429e54 (tank4 GUESS 0.2)
   void   sub_42a0f4(Vehicle *v, bool b, float x);   // 181st: x is a float (retail copies it as a dword into the +0x10 that 0x427d30 reads with fld; callers push VehicleDefinition +0x54, a float; aiManeuver_p23 strict SAME-SHAPE with float)
     // 0x42a0f4 (aiManeuver_p.h / swapped aiManeuver_p23.cpp, GUESS 0.2: attach to a vehicle; was the free stand-in navInit(nav, v, a, b) in herc_p1/tank_p1, 2026-12-04)
   int    getManeuver() { return maneuver; }   // inline in retail (tank4 GUESS: sub_432cd8 reloads the navigator pointer for each)
   NavTarget *getTarget() { return target78; }
};

// What +0x204 of a vehicle points to (the vehicle definition read from the datablock scripts, 1999 `hercData`). GUESS names.
// a pair of ints with Point2I's inline operator== (Point2I itself has a constructor, which a union member cannot have)
struct Int3 { int x, y, z; int operator ==(const Int3 &c) const { return (x == c.x) && (y == c.y) && (z == c.z); }
                          int operator !=(const Int3 &c) const { return (x != c.x) || (y != c.y) || (z != c.z); } };   // like a Point3I (no constructor)
struct IntPair { int x, y; int operator ==(const IntPair &c) const { return (x == c.x) && (y == c.y); }
                           int operator !=(const IntPair &c) const { return (x != c.x) || (y != c.y); } };
#include "posCode_p.h"              // PosCode (0x1c B; was a 0x28 B stand-in here that held lastPos +0x5f8 too, 2026-11-28)
#ifndef RESHOLDER_DECLARED                 // one stand-in, declared in several private headers (each guards it)
#define RESHOLDER_DECLARED
struct ResHolder { char pad[0x60]; ResourceManager *rm; };   // what the manager returns for id 2: the resource manager at +0x60 (as in SaveGame.h, GUESS)
#endif
class VehicleDef
{
public:
   int   id0;                            // +0x00
   int   id;                             // +0x04 (the lookup 0x49aacc compares it with the vehicle id)
   char  pad08[0x0c - 0x08];
   char  noSim;                          // +0x0c (GUESS 0.2: set -> the per-step client/ghost/aim work is skipped)
   char  pad0d[0x19 - 0x0d];
   char  shapeName[0x48 - 0x19];         // +0x19 (tank3: the shape resource name setVehicleType loads, GUESS 0.4)
   Point3F pos48;                        // +0x48 (GUESS 0.2: passed by value to the setup of the embedded object at Vehicle +0x518)
   float unk54;                          // +0x54 (passed to the navigator setup; a float: retail pushes it from memory)
   float unk58;                          // +0x58 (the mass: passed to the mass setter)
   char  pad5c[0x7c - 0x5c];
   float turn7c;                         // +0x7c (tank4 GUESS 0.2: turn rate terms of sub_43372c)
   char  pad80[0x88 - 0x80];
   float turn88, turn8c;                 // +0x88, +0x8c
   char  pad90[0x110 - 0x90];
   char  smooth;                         // +0x110 (GUESS 0.3: 0 = the aim angles jump to their targets, else they ease by aimRate)
   char  pad111[0x118 - 0x111];
   int   numSlots;                       // +0x118
   char  pad11c[0x128 - 0x11c];
   unsigned char numBytes;               // +0x128
   char  pad129[0x138 - 0x129];
   char  list138[0x10];                  // +0x138 (tank3: a list passed to Obj234::sub_463b08)
   char  list148[0x10];                  // +0x148
   unsigned char bytes[0x164 - 0x158];   // +0x158 (copied into a local buffer for the weapon array)
   short slots[18];                      // +0x164 (numSlots shorts, copied to the vehicle at +0x728; the array runs on past +0x188)
   float aimRate;                        // +0x188 (GUESS 0.3: the largest change of an aim angle per second)
   short slotsTail[10];                  // +0x18c (was [6], which put soundId at +0x198: Tank::soundStart 0x42fa44 reads +0x1a0, 74th session)
   int   soundId;                        // +0x1a0 (GUESS 0.3: the id of the vehicle's looping sound; -1: none)
};

// the global Vector<int> of the second Tank file (retail 0x71e494; defined in tank_p2.cpp, its static constructor/destructor are 0x432ae0/0x432af0)
extern Vector<int> hercDamageLists;

// Retail: a global Vector of the Tank definitions (0x71e484 count, 0x71e490 array; its static constructor
// and destructor are in the end block of the file). GUESS name.
extern Vector<VehicleDef *> hercDefs;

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
   char   pad8c[0x224 - 0x8c];
   char   flag224;                       // +0x224 (GUESS 0.2)
   char   pad225[0x234 - 0x225];
   ESShapeInstance *unk234;                       // +0x234 (tank3: was int; setVehicleType stores the shape instance here)
   char   pad238[0x2e4 - 0x238];
};

struct RecordHost;
StreamIO *sub_41a498(RecordHost *host, class Vehicle *v);   // 0x41a498 (tank3 GUESS 0.2: the recorder's stream for an object, or 0)
float tmatHeading(TMat3F *tm);            // 0x4793e0 (GUESS 0.2: the heading of a transform)

struct Sub518 { char pad[0x78]; void sub_46d460(ESShapeInstance *o, bool b, Point3F v, float f); };   // 0x46d460 (GUESS 0.2: an embedded helper object; size unknown)
struct Part69c                           // what +0x69c points to (GUESS 0.2: a child vehicle part with its own transform and velocity)
{
   char    pad00[0x94];
   TMat3F  xf94;                         // +0x94
   char    pad_c8[0x194 - 0x94 - sizeof(TMat3F)];
   Point3F vel194;                       // +0x194
   char    pad1a0[0x308 - 0x1a0];
   float   t308;                         // +0x308
};
class ESShapeInstance;
struct DamageShapeOwner;   // esDamage.h
class SimDamageEvent;   // esDamage.h / simEv.h
// The 0x1c-byte block at Herc +0xc34 (layout from hercf_w10_p.h, hercfw10 run: sub_49f33c fills it, sub_49f3c8 restores it). Names GUESSES 0.3.
struct AnimBlock
{
   unsigned short packed;                // +0: prev << 8 | cur << 4 | requested
   unsigned char  state;                 // +2: the thread's state (TS::ShapeInstance::Thread::States)
   float          scale;                 // +4: Herc +0xcb0
   float          pos;                   // +8: the thread's position
   int            seq, trans, fwd, back; // +0xc..+0x18: sequence, transition, forward and backward transition indices
};
struct Damage { char pad[0xc0]; void addProfile(int key, DamageShapeOwner *owner); bool adjustAll(bool flag, float amount); /* 0x462e44 (esDamage.h; H-038/H-053/H-058) */ };   // addProfile 0x462f20 (esDamage.h; was the stand-in sub_462f20(int, ESShapeInstance*), 151st)   // the vehicle files' view of Damage (the base of ESDamage; full classes: esDamage.h)
struct ESDamage : Damage {void sub_463b08(bool a, bool b, void *l1, void *l2);  };   // 0x462f20, 0x463b08 (GUESS 0.2)         // +0xc0
typedef ESDamage Obj234;
struct ShapeHdr2 { char pad[4]; struct Part4 *p4; };
struct Part4 { char pad[0x98]; Point3F pos98; };
// hercw14 stand-ins (GUESS 0.2): the collision image of the movement info and of an entry (read off 0x4a1c24: image +0x10 a TMat3F,
// +0x4c a shape block whose +0x44 holds the local centre) and the block +0x70 of the shape instance (a float at +4: scaled by 0.25 as a damage figure)
struct W14ImgShape { char pad[0x44]; Point3F center; };
struct W14Image { char pad0[0x10]; TMat3F xf; char pad1[0x4c - 0x10 - sizeof(TMat3F)]; W14ImgShape *shape; };
struct W14ShapeInner { float f0, f4; };
struct W14ShapeInst { char pad[0x70]; W14ShapeInner *inner; };
class Vehicle : public SimMovement
{
public:
   char   sub_4740c8(SimDamageEvent *ev);   // 0x4740c8 (vehicle_p.h name; H-053/H-058: applies a damage event)
   void   placeAtDropPointCaller();      // 0x46cdc0 (vehicle_vm_p.h name; H-053/H-058)
   struct Peer1fc *getUnk1fc();          // 0x479ed4 (vehicle_p.h getUnk1fc, there int; H-058: a pointer to a vehicle-like object, view struct Peer1fc defined by the user)
   float  sub_471734();                  // 0x471734 (vehicle_p.h: veh7 GUESS 0.2, steps the smoothed level toward its goal; moved here from the subclass 2026-11-30)
   void   sub_475dc0(const Point3F *p, int id, float radius, float dmg);   // 0x475dc0 (vehicle_p.h veh5)
   void   sub_475220(SimObject *other, const Point3F *hit);   // 0x475220 (vehicle_p.h veh5; there Vehicle *other)
   void   sub_4757d4(SimObject *other, const Point3F *p, char applyDamage);   // 0x4757d4 (vehicle_p.h veh5)
   void   sub_471f70(int part, Point3F *out, char shapeFrame);   // 0x471f70 (as vehicle_p.h, veh6: the position of a part; hercfw13 request, 181st)
   void   sub_4721e4(int part, Box3F *out);   // 0x4721e4 (as vehicle_p.h, veh7 GUESS 0.3; hercfw13 request, 181st)
   void   sub_46ff84();                  // 0x46ff84 (as vehicle_p.h, veh8 GUESS 0.3: loads the $hudPref:: variables; was the free stand-in vehicleGhostInit(Vehicle*) in herc_p1/tank_p1, 2026-12-04)
   Vehicle();                            // 0x4670f8
   ~Vehicle();                           // virtual in retail (slot 7); the base destructor
   char   pad1fc[4];
   // ---- 0x200 .. 0xb30; names GUESSES (0.2), only what the Tank functions of this file use ----
   int    vehicleId;                     // +0x200
   VehicleDef *def;                      // +0x204
   VehicleDef *getDef() { return def; }  // inline in retail (tank4 GUESS: sub_43372c loads the definition twice)
   char   pad208[0x209 - 0x208];
   bool   ready;                         // +0x209 (set at the end of the initialisation, vfunc 67)
   bool   flag20a;                       // +0x20a (set for the vehicle the local player drives?)
   char   pad20b[0x210 - 0x20b];
   int    mode;                          // +0x210 (0: normal, 1 and 2: other modes)
   int    unk214;                        // +0x214 (tank4 GUESS 0.2: compared with a global by sub_432cd8)
   char   pad218[0x21c - 0x218];
   char   flag21c;                       // +0x21c (hercw14 GUESS 0.2: set once a collision surface was processed; tested with the damage branch)
   char   pad21d[0x220 - 0x21d];
   union { char zone220[0x14];           // +0x220 (memset by reset)
           struct { char pad220[0xc]; IntPair lastAim; } ctl; };   // tank3: +0x22c (the last quantised aim and turn values sent: a Point2I, GUESS 0.3)
   Obj234 obj234;                        // +0x234 (0xc0 B; tank3: only the two members setVehicleType calls)
   Navigator *nav;                // +0x2f4 (the Navigator object)
   struct RecordHost *recHost;           // +0x2f8 (tank3: the object the recorded-controls functions ask for a stream; GUESS 0.2)
   char   pad2fc[1];
   bool   flag2fd;                       // +0x2fd
   char   pad2fe[2];
   char   flag300;                       // +0x300 (GUESS 0.2: cleared by sub_4a298c)
   char   pad301[3];
   Point3F prevVel;                      // +0x304 (hercw14 GUESS 0.3: the velocity at the start of processCollision, copied from lVelocity +0x194)
   char   pad310[4];
   int    controlType;                   // +0x314 (0x800 = remote?)
   WeaponArray *weapons;                 // +0x318
   char   pad31c[0x32d - 0x31c];
   char   idString[0x33c - 0x32d];       // +0x32d (the id as text, passed to the scripts)
   char   scriptA[0x344 - 0x33c];        // +0x33c (script event names, GUESS)
   char   scriptB[0x350 - 0x344];        // +0x344
   char   pad350[0x388 - 0x350];
   float  unk388;                        // +0x388 (tank4 GUESS 0.2: a factor of the turn rate in sub_43372c)
   char   pad38c[0x42c - 0x38c];
   int    unk42c;                        // +0x42c (-1: none)
   bool   disabled;                      // +0x430
   char   pad431[0x444 - 0x431];
   Point3F aimVec;                       // +0x444 (zeroed by the camera-mount event)
   Point3F v450;                         // +0x450 (reset: 1.3066 (0x3fa78d36), 0, 0)
   AimData aimBlock;                     // +0x45c (0x1c B; the aim vector, see updateAimVector)
   TMat3F xform;                         // +0x478 (its translation at +0x28 = +0x4a0)
   TMat3F xform2;                        // +0x4ac (copied into the camera query reply)
   Point3F eyePos;                       // +0x4e0 (GUESS 0.3: the eye/camera offset the eye transform is built with)
   bool   controlled;                    // +0x4ec (a char: retail tests it with cmp byte ptr)
   char   pad4ed[0x4f0 - 0x4ed];
   float  unk4f0, unk4f4, unk4f8, unk4fc, unk500;   // +0x4f0..+0x500
   float  unk504;                        // +0x504 (tank4: a float, the turn input; was int)
   char   pad508[0x518 - 0x508];
   Sub518 sub518;                        // +0x518 (an embedded object; 0x46d460 is its member, GUESS 0.2)
   Resource<TS::Shape> hdr590;            // +0x590 (W-008: was Resource<ShapeHdr>/Resource<Shape>; tank3: was ShapeHdr*; retail: a ResourceObject*, +0x14 is the resource) (GUESS 0.2: what the vehicle was made from; +0x14 -> definition, +0xc0 the node count)
   ESShapeInstance *obj594;                       // +0x594 (owned, deleted by the destructor)
   HercImage *image;                     // +0x598
   char   pad59c[0x5b0 - 0x59c];
   Axis  *axisA;                         // +0x5b0 (control axis objects: 0x5b0, 0x5b4, 0x5b8, 0x5bc)
   Axis  *axisB;                         // +0x5b4
   Axis  *axisC;                         // +0x5b8
   Axis  *axisD;                         // +0x5bc
   char   pad5c0[4];
   int    nodeIndex;                     // +0x5c4 (GUESS 0.3: the index of the vehicle's node/transform in the obj594 arrays)
   int    nodeA;                         // +0x5c8 (GUESS 0.3: the index of the eye/camera node in the obj594 arrays; -1: none)
   int    nodeB;                         // +0x5cc (GUESS 0.3: a second node/detail index; -1: none)
   BitSet32 flags5d0;                    // +0x5d0
   BitSet32 flags5d4;                    // +0x5d4 (bit 0x40: powered)
   BitSet32 flags5d8;                    // +0x5d8 (bit 1: remote/ghost-controlled?)
   PosCode pos5dc;                       // +0x5dc (0x1c B: the position coder; the Vehicle ctor 0x4670f8 calls its ctor 0x490884 on +0x5dc)
   Point3F lastPos;                      // +0x5f8 (was pos5dc.lastPos in the 0x28 B stand-in; GUESS 0.2)
   int    unk604;                        // +0x604
   char   pad608[0x648 - 0x608];
   Point3F v648;                         // +0x648 (GUESS 0.2: a direction the vehicle keeps normalised)
   char   pad654[0x660 - 0x654];
   int    unk660;                        // +0x660 (the first index of the damage lookup table)
   int    unk664;                        // +0x664
   Vector<int> *unk668;                  // +0x668 (points at a global Vector in the Tank file)
   char   pad66c[0x67c - 0x66c];
   char   *unk67c;                       // +0x67c (the damage lookup table, indexed by part minus unk660)
   char   pad680[0x69c - 0x680];
   Part69c *part69c;                     // +0x69c
   TMat3F xform6a0;                      // +0x6a0 (GUESS 0.3: the base transform of the part)
   char   pad6d4[0x714 - 0x6a0 - sizeof(TMat3F)];
   BitSet32 flags714;                    // +0x714 (bit 0x8000 tested by setMode: GUESS 0.2)
   char   pad718[0x728 - 0x718];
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
   virtual void setMode(int newMode);    // slot 55 (GUESS 0.3, Tank 0x432328)
   virtual int vfunc56();
   virtual void setPowered(bool on);       // slot 57 (retail name Vehicle::setPowered)
   virtual void vfunc58(const Point3F *v);   // slot 58 (Tank 0x4324f0)
   virtual void vfunc59();               // slot 59 (Tank 0x43296c; builds the damage lookup)
   virtual void initShapeNodes();        // slot 60 (retail name Vehicle::initShapeNodes)
   virtual int vfunc61();
   virtual void getEyeTransform(TMat3F *out);   // slot 62 (Tank 0x430df4; scripting-table name)
   virtual void *vfunc63();
   virtual void setVehicleType(int id);  // slot 64 (retail name Vehicle::setVehicleType, scripting tables)
   virtual bool vfunc65();
   virtual void loadSoundAnimEvents();   // slot 66 (retail name Vehicle::loadSoundAnimEvents, scripting tables)
   virtual void initialize();            // slot 67 (retail name Vehicle::initialize, scripting tables)
   virtual void vfunc68();
   virtual void updateAimVector();       // slot 69 (retail name Vehicle::updateAimVector, scripting tables)
   virtual void setAimFromVector(const Point3F *v);   // slot 70 (Tank 0x430940; scripting-table name)
   virtual void getMountPosition(int mount, Point3F *out);   // slot 71 (retail: Vehicle 0x470218; scripting-table name)
   virtual Point3F getEyePosition();     // slot 72 (Tank 0x430cc4; scripting-table name)
   virtual void writePacketControlled(BitStream *stream);   // slot 73 (Vehicle 0x47621c; GUESS name from the Tank twin of slot 74, retail name readPacketControlled)
   virtual void readPacketControlled(BitStream *stream);    // slot 74 (Vehicle 0x4766cc, retail name Tank::readPacketControlled)
   virtual void writeRecordedControls();                    // slot 75 (retail name)
   virtual void readRecordedControls(StreamIO *stream);     // slot 76 (retail name)
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, Vehicle 0x481388
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // slot 1, Vehicle 0x48194c
   DWORD  packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, Vehicle 0x47f4b0
   void   unpackUpdate(Net::GhostManager *gm, BitStream *stream);          // slot 26 (Vehicle: address unknown, GUESS)
   void   sub_477cc0();                  // 0x477cc0 (tank3 GUESS 0.2: copies the definition's slot list)
   bool   sub_46cd58(SimQuery *q);       // 0x46cd58 (Vehicle processQuery case 0x495, vehicle_m4b.cpp)
   void   buildDamageLookup(int a, int b, int c);   // 0x468950 (retail name Vehicle::buildDamageLookup; retail pushes 2 for c in Herc, 1 in Tank)
   void   recalcMass();                  // 0x467ef8 (retail name Vehicle::recalcMass)
   // 0x586878 / 0x586508 are the inherited SimMovement::setPosition(TMat3F, bool) / setTransform(const TMat3F &) (simMovement.h, simMovement.cpp swapped):
   // were the stand-ins void sub_586878(TMat3F tm, bool flag) and void setTransformMat(TMat3F *tm) declared here, 2026-12-04
   bool   baseMessageEvent(const SimMessageEvent *ev);   // 0x46ab2c (GUESS)
   bool   baseActionEvent(const SimActionEvent *ev);   // 0x46b6f8 (GUESS 0.2: the Vehicle handler of the other actions)
   bool   isFlagged() const { return flags5d8.test(1); }
   bool   isFlag10() const { return flags5d8.test(0x10); }
   bool   isFlag4() const { return flags5d8.test(4); }       // inline in retail (tank3, GUESS name: the packUpdate tests show a bool-returning helper)
   bool   isMode0() { return mode == 0; }                  // inline in retail (GUESS names)
   bool   isPlayable() { return mode == 0 && !disabled; }   // inline in retail (the 0x49afbc test)
};



// was class StopWatch { pad[0x18]; StopWatch() 0x55dcb8; restart() 0x55dcf4; elapsed() 0x55dd14 } (placeholder; unused since 2026-11-21, the members
// at +0xbc0/+0xbd8 are Timer: ctor/reset/getElapsed; removed 2026-12-04 as in herc_qh.h)

struct EmptyMember
{
   float  v;                             // the time of the last net-state update (read as a float by 0x4a3534)
   EmptyMember() {}
};

class Herc : public Vehicle
{
public:
   Resource<SimActionMap> sae;           // +0xb30 (the "Herc.sae" sound/animation events, unlocked by the destructor)
   SimObject *unkB34;                    // +0xb34 (an object notified through onDeleteNotify)
   float  rec38;                         // +0xb38 (hercw14 GUESS 0.3: the net time of the last state, see herc_w14.cpp unpackUpdate)
   float  rec3c, rec40;                  // +0xb3c, +0xb40 (the recorded values of readRecordedControls: the heading and the angular velocity; GUESS 0.2)
   Point3F rec44;                        // +0xb44 (hercw14: the position of the net state: copied from pos5dc.decoded)
   Point3F rec50;                        // +0xb50 (hercw14: three 12-bit values (v*1/32 - 64))
   float  rec5c;                         // +0xb5c (hercw14: a 6-bit signed value)
   float  rec60, rec64, rec68;           // +0xb60.. (the recorded +0x4f4 value and the two aim values)
   EmptyMember unkB6c;                   // +0xb6c (a member with an empty inline constructor: retail only takes its address)
   char   padb70[0xb74 - 0xb70];
   // ---- the net-state block (sub_4a3534; Tank twin 0x43579c): the values last sent and the current ones (GUESS names 0.3) ----
   int    sentHeading;                   // +0xb74
   int    sentVelZ;                      // +0xb78
   Int3   sentVel;                       // +0xb7c
   int    sentThrottle;                  // +0xb88
   int    sentB8c;                       // +0xb8c
   IntPair sentAim;                      // +0xb90
   int    curTime;                       // +0xb98
   int    curHeading;                    // +0xb9c
   int    curVelZ;                       // +0xba0
   Int3   curVel;                        // +0xba4
   int    curThrottle;                   // +0xbb0
   int    curB4;                         // +0xbb4
   IntPair curAim;                       // +0xbb8
   Timer     watchA;                     // +0xbc0 (Tribes Timer, timer.cpp swapped: ctor 0x55dcb8, reset 0x55dcf4, getElapsed 0x55dd14;
   Timer     watchB;                     // +0xbd8  was the placeholder StopWatch until 2026-11-21, as tank_p.h)
   char   padbf0[0xbf1 - 0xbf0];
   bool   flagBf1;                       // +0xbf1
   char   padbf2[0xbfc - 0xbf2];
   float  unkBfc;                        // +0xbfc (hercw14 GUESS 0.2: set to the net time rec38 when the update is the first or too far)
   char   padc00[0xc18 - 0xc00];
   bool   flagC18;                       // +0xc18 (hercw14 GUESS 0.3: the 'has aim' flag of the controlled branch of unpackUpdate)
   char   padc19[0xc2c - 0xc19];
   bool   flagC2c;                       // +0xc2c (hercw14: the contact flag, the pair of packUpdate's writeFlag(contact))
   char   padc2d[3];
   bool   flagC30;                       // +0xc30 (hercw14: set for the first update (no manager); the first byte of the 4-byte slot before blockC34)
   char   padc31[0xc34 - 0xc31];
   char   blockC34[0x1c];                // +0xc34 (GUESS 0.2: a 0x1c-byte state block filled by sub_49f33c and sent whole by packUpdate when the mask has bit 1)
   int    unkC50, unkC54, unkC58;        // +0xc50.. (set to 2 by initialize)
   char   padc5c[0xcb4 - 0xc5c];
   float  stepDelta;                     // +0xcb4 (time since the last step, set by stepGate)
   float  lastStep;                      // +0xcb8
   float  prevStep;                      // +0xcbc
   char   padcc0[0xcc4 - 0xcc0];
   int    unkCc4;                        // +0xcc4
   char   padcc8[0xccc - 0xcc8];
   float  unkCcc;                        // +0xccc
   char   padcd0[0xcd4 - 0xcd0];
   float  unkCd4;                        // +0xcd4 (GUESS 0.3: the throttle-like value quantised by sub_4a3534)
   float  unkCd8;                        // +0xcd8
   char   padcdc[0xce4 - 0xcdc];
   int    unkCe4;                        // +0xce4
   char   padce8[0xcf0 - 0xce8];
   float  unkCf0;                        // +0xcf0 (the time of the last mode change; setMode herc_qd.cpp)
   float  unkCf4;                        // +0xcf4 (cleared by sub_4a298c)
   Point3F vCf8;                         // +0xcf8 (cleared by sub_4a298c)
   Point3F unkD04;                       // +0xd04 (an object, returned by vfunc 63; (0, 0, 1) after sub_4a298c)
   char   padd10[0xd20 - 0xd10];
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
   void   sub_4a3354(struct ShapeHdr2 *o);   // 0x4a3354 (GUESS 0.2; Tank twin 0x431414)
   void   sub_4a02c4();
   void   sub_4a298c();
   virtual bool processCollision(MovementInfo *info);   // slot 46 (hercw14: 0x4a1c24; the script-table name Herc::initFromDefinition is a wrong guess: the body calls SimMovement::processCollision 0x588920)
   // sub_471734: moved to class Vehicle above (retail Vehicle::sub_471734 0x471734, vehicle_m2a.cpp; 2026-11-30)
   bool   sub_4a2c70(SimQuery *q);
   bool   sub_4a2c48(SimImageTransformQuery *q);   // 0x4a2c48 (GUESS 0.1; nothing calls it)
   void   sub_49d1b8();
   // ---- virtuals this file defines (retail vtable 0x6c7ad4 slot; the constructor and destructor stay in the draft only) ----
   virtual void getMountPosition(int mount, Point3F *out);   // slot 71 override (0x4a1bfc)
   virtual void vfunc59();                               // slot 59 override (0x4a2b88)
   virtual void getEyeTransform(TMat3F *out);            // slot 62 override (0x4a2e60)
   virtual void initShapeNodes();                        // slot 60 override (0x4a33c0)
   virtual bool addForce(int ftype, const Point3F &vector, bool ignoreMass);   // SimMovement slot 53 override (0x4a2cf4)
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
   // ---- the end of the file with the net/persist functions (herc_p2*.cpp; Tank twins tank_p3*.cpp) ----
   virtual void writePacketControlled(BitStream *stream);   // slot 73, 0x4a464c
   virtual void readPacketControlled(BitStream *stream);    // slot 74, 0x4a4730
   virtual void writeRecordedControls();                    // slot 75, 0x4a4b14
   virtual void readRecordedControls(StreamIO *stream);     // slot 76, 0x4a4bd4
   virtual void setVehicleType(int id);                     // slot 64, 0x4a4920
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, 0x4a4800
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // slot 1, 0x4a4894
   DWORD  packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, 0x4a3920
   void   unpackUpdate(Net::GhostManager *gm, BitStream *stream);          // slot 26, 0x4a3c1c
   virtual bool processArguments(int argc, const char **argv);   // 0x4a4a58 (a SimObject virtual)
   DECLARE_PERSISTENT(Herc);             // slot 5 getClass 0x4a47f8, retail static 0x6c7c78 (TaggedClass<Herc>)
   AnimBlock sub_49f33c();               // 0x49f33c (GUESS 0.1: the 0x1c-byte block stored at +0xc34; H-060: returned by value, retail returns the destination pointer in eax; was void sub_49f33c(char *block))
   bool   onSimMessageEvent(const SimMessageEvent *ev);  // 0x49be10 (retail name from the scripting tables is Vehicle::onSimMessageEvent)
   bool   onSimActionEvent(const SimActionEvent *ev);    // 0x49bae0 (processEvent case 0x40b; GUESS 0.4: the actions 0x7a121.. are the controls)
   bool   onSimRenderQueryImage(SimRenderQueryImage *q); // 0x49be28 (processQuery case 0x402; retail name Herc::getCollisionSphere is a script-table guess)
   bool   onSimCameraQuery(SimCameraQuery *q);           // 0x49c204 (processQuery case 0x400)
   bool   onSimObjectTransformQuery(SimQuery *q);        // 0x49c3d0 (processQuery case 0x401)
};
#endif
