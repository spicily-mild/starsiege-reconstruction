// Reconstruction (private header of vehicle_p3*.cpp = the net/persist file of the Vehicle sources, a copy of the Vehicle part of tank_p.h with the members
// of the net/persist functions added at their retail offsets; nothing else includes it).
// (older text of tank_p.h:) Not a 1999 header: where the 1999 source declared Tank is
// unknown. Every name is a GUESS (confidence 0.2-0.4 unless a string or a script names it). Layout evidence: retail RTTI Tank 3,312 B
// (0xcf0; type descriptor 0x430b4c, base Vehicle 2,864 B = 0xb30, vtable 0x6b911c, 77 slots) and the offsets the retail 1.000
// functions 0x42dafc-0x430918 use (decompilation data/ghidra_export_retail). Tank's own members start at 0xb30. The Vehicle members
// below are the ones these functions touch, taken over from herc_p.h (the Herc file is the twin: the same Vehicle base, the same
// stepGate/tick/onAdd shapes); the rest is padding at its real offsets. Vehicle virtuals from slot 55 are stubs named by slot number.
#ifndef _VEHICLE_P_H_
#define _VEHICLE_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simGame.h"
#include "tVector.h"
#include "inspect.h"
#include "simEv.h"
#include "ts_shapeinst.h"
#include "simAction.h"
#include "simResource.h"
#include <resManager.h>
#include "simRenderGrp.h"
#include "simCollision.h"
#include <m_mat3.h>
#include <timer.h>
class BayesNetInstance;   // (BayesNet.h is included by vehicle_p2.cpp only: it emits the ".bay" literal, which file C does not have)

// A count and up to 12 weapon ids (13 bytes), as in Weapon.h
struct WeaponList
{
   unsigned char count;
   unsigned char ids[12];
};
struct Weapon;
struct WeaponGroup { char pad[0x10]; bool isMember(int i); void setMember(int i, bool b); };   // 0x496db0, 0x496d88 (Weapon.h)
class SimVolume;
// veh3 (GUESS 0.3: the AI pilot record that Vehicle +0x9c4 points to; +0x9bc is its id): found by id in the global list 0x74c0ac or, for ids 1..15, in the table 0x74c16c.
// +0x34 names a volume file that is opened once (the SimVolume is kept at +0x38); +0x104..+0x114 scale the AI reaction timers, +0xf4 is handed to the weapons.
struct Obj9c4 { char pad[0xc]; int id; char pad10[0x20 - 0x10]; char *name; char pad24[0x34 - 0x24]; char *volName; SimVolume *vol; char pad3c[0xf4 - 0x3c]; float f0f4;
                char padf8[0x104 - 0xf8]; float f104, f108, f10c, f110, f114; };   // veh2: +0x10c is read by the fire spreading
struct PilotRef { int a; Obj9c4 *pilot; };                  // element of the global Vector at 0x74c0ac (8 B)
struct PilotTable { char pad[0x140]; int count; char pad144[0x14c - 0x144]; Obj9c4 **list; Obj9c4 *find(int id); };   // 0x74c16c (the find function is 0x556cdc; GUESS 0.2)
extern PilotTable pilotTable;                               // 0x74c16c
extern Vector<PilotRef> pilotList;                          // 0x74c0ac (count), array at +0xc
// the generator at 0x71f464 (getInt = 0x645938, as vehicleOrders.h) and its inline float form
class RandomGen
{
public:
   unsigned getInt();
   float getFloat(float lo, float hi) { float range = hi - lo; return getInt() * 2.3283064e-10f * range + lo; }   // GUESS inline (retail: fild qword of the unsigned, * 2^-32 * (hi - lo) + lo; the difference sits in a stack temporary)
};
extern RandomGen globalRandom;
// (the reaction timers at Vehicle +0x878.. are Tribes DeltaTimers (timer.h; set 0x55dd84, reset 0x55dda4, update 0x55ddb0, operator bool = the trip bits): veh3 found them)
// Order type masks (copied from vehicleOrders.h; GUESS names)
enum VehicleOrderType
{
   ORD_Clear = 0x1, ORD_Attack = 0x2, ORD_Guard = 0x4, ORD_Formation = 0x8, ORD_Speed = 0x10, ORD_Retreat = 0x20, ORD_Rotation = 0x40,
   ORD_ZigZag = 0x200, ORD_Acknowledge = 0x400, ORD_MakeLeader = 0x4000000, ORD_HoldFire = 0x8000000, ORD_HoldPosition = 0x10000000,
   ORD_Cloak = 0x20000000, ORD_UseActiveRadar = 0x40000000, ORD_ShutDown = 0x80000000
};
extern double unk6b4810;                  // 0x6b4810 (veh3 GUESS 0.1: a double the AI tick compares with 0)
extern bool missionStarted;               // 0x6b764c (as tank_p.h)
extern bool unk6c5b04;                    // 0x6c5b04 (as tank_p.h)
extern bool unk6c5b12;                    // 0x6c5b12 (veh3 GUESS 0.1: voice sounds enabled)
int  sub_4194c4(char team);               // 0x4194c4 (veh3 GUESS 0.2: 1, 2, 4, 8 -> 0, 1, 2, 3; else -1)
extern char hostileMask[];                // 0x71e074 (veh3 GUESS 0.2: per team index the teams that are hostile to it)
class Vehicle;
void __cdecl executeVehicleScript(Vehicle *v, int argc, const char *name, const char *a, const char *b);   // 0x47868c (cdecl; vehicleEvent__executeScript, GUESS signature; as vehicleOrders.h)
void sub_4bd0d0(SimObject *o, Point3F *out);   // 0x4bd0d0 (GUESS 0.2: the position of an object)
// the weapon stubs: the same names and offsets as Weapon.h (veh2: the file before the net file reads them; Weapon.h cannot be included here, it declares its own Vehicle)
class WeaponData
{
public:
   char  pad00[0xd4];
   bool  useAmmo;                        // +0xd4 (Weapon.h)
   bool  hasCooldown;                    // +0xd5
   char  padD6[0x12c - 0xd6];
   float cooldownTime;                   // +0x12c
   bool  cooldownDone(float elapsed) { if (!hasCooldown) return false; return cooldownTime <= elapsed; }   // Weapon.h
};
class ProjectileData { public: char pad00[0x6c]; float range; };   // +0x6c (Weapon.h)
class Weapon : public SimObject
{
public:
   int   typeId;                         // +0x4c
   char  pad50[0x54 - 0x50];
   WeaponData *data;                     // +0x54
   char  pad58[0x80 - 0x58];
   float nextFireTime;                   // +0x80
   float cooldownTime;                   // +0x84
   char  pad88[0x194 - 0x88];
   ProjectileData *projData;             // +0x194
   char  pad198[0x1a0 - 0x198];
   int   ammo;                           // +0x1a0
   bool  usesCooldown() { return data->hasCooldown; }   // Weapon.h
   bool  cooldownReady()                 // Weapon.h has data->cooldownDone(time - cooldownTime); retail 0x47c6f4 shows the test first, the elapsed time after it
   {
      return data->hasCooldown ? (data->cooldownTime <= manager->getCurrentTime() - cooldownTime) : false;
   }
   void  stampCooldown() { cooldownTime = manager->getCurrentTime(); }                                // Weapon.h
   float getReloadTime();                // 0x499ff4 (Weapon.h)
   bool  sub_499204(Vehicle *v, struct Obj604 *target, Point3F *out, int zero, int part);   // 0x499204 (veh3 GUESS 0.2: finds an aim point on the target for the mount)
   void  setNextFireTime(float t) { nextFireTime = t; }   // GUESS name (an inline in retail: the value goes through a stack temporary)
};
struct WeaponMount { char pad00[0xc8]; Weapon *weapon; char padcc[0x138 - 0xcc]; };   // 0x138-byte element of WeaponArray::mounts (Weapon.h, GUESS names)
class WeaponArray : public SimSet
{
public:
   Vector<WeaponMount> mounts;           // +0x60 (count at +0x60, array at +0x6c)
   char   pad70[0xe4 - 0x70];
   unsigned char firedMask;              // +0xe4
   char   pade5[0x10c - 0xe5];
   WeaponArray();                        // 0x496204
   void   setSelection(WeaponList *src); // 0x496284
   int    getCount();                    // 0x495b28 (Weapon.h)
   void   aimAll(float *angles, TMat3F *base, char force);   // 0x496128 (Weapon.h)
   void   sub_4964f4(void *list);        // 0x4964f4 (tank3 GUESS 0.2: sets up the weapons from the definition's list at +0x128)
   WeaponGroup *getGroup(int i);         // 0x4965e8 (Weapon.h)
   void   writeIds(BitStream *s);        // 0x495f30
   void   updateEffects(float arg);   // 0x497230 (Weapon.h has (int, int, float): the retail callers load no edx/ecx, so this stub declares the float only)
   void   writeAmmo(BitStream *s);       // 0x495b2c
   void   readIds(BitStream *s);         // 0x495f6c
   void   readAmmo(BitStream *s);        // 0x495bac
   void   readSelection(StreamIO *s);    // 0x495e48
   void   writeSelection(StreamIO *s);   // 0x495e94
   Weapon *getCurrentWeapon();           // 0x4965f8
   void   nextInGroup();                 // 0x496774
   void   selectInitial();               // 0x4967e0
   Weapon *getWeapon(int i) { if (i < mounts.size()) return mounts[i].weapon; return 0; }   // inline (Weapon.h)
   bool   fire(int i, Vehicle *v, void *p, struct Obj604 *c, int b);   // 0x495354 (Weapon.h; the arguments are GUESSES)
};
// The effect manager object (found in the sim manager by id 0x15); a stub, as in Weapon.h (names GUESSES 0.2)
class EffectManager : public SimObject
{
public:
   int   isPlaying(int handle);          // 0x5aedac
   void  sub_5af408(int id);             // 0x5af408 (vehicle-p3 GUESS 0.2: plays a sound/effect by tag)
   void  stop();                         // 0x5af654
   void  release();                      // 0x5af6fc (GUESS 0.2)
   void  setTransform(TMat3F *tm, const Point3F &p);   // 0x5af72c
   int   create(int id, TMat3F *tm, const Point3F &p);   // 0x5aefe8
};    // 268 B in retail (Weapon.h); only passed around and sent queries/events here


// What Vehicle +0x594 points to (owned; deleted through its virtual destructor). A stub: the flag at +0x44 and one member (0x4bc124). GUESS (0.2).
struct SeqThread;
struct ShapeHdr;
class AimObj
{
public:
   virtual ~AimObj();
   char   pad04[0x24 - 4];
   Vector<TMat3F> xforms;                // +0x24 (a Vector: its array is at +0x30; the 0x34-byte node transforms indexed by Vehicle +0x5c4; quirk C40, as herc_p.h: Vector::operator[] gives retail's indexing where a raw TMat3F * does not)
   char   pad34[0x44 - 0x34];
   char   flag44;                        // +0x44
   char   pad45[0x54 - 0x45];
   struct ShapeNode **nodes;             // +0x54 (an array of node pointers, indexed by Vehicle +0x5c4; probably inside a Vector at +0x48)
   char   pad58[0x70 - 0x58];
   struct Shape *shape;                  // +0x70 (findNode is a member of it, 0x615ddc)
   char   pad74[0xa0 - 0x74];
   TMat3F headXform;                     // +0xa0 (set to identity by the node set-up)
   char   padd4[0x1bc - 0xd4];           // tank3: the allocation size 0x1bc is in setVehicleType (operator new 0x1bc)
   AimObj(Resource<ShapeHdr> *res, ResourceManager *rm);   // 0x4bbf94 (GUESS 0.3)
   TMat3F &xformAt(int i) { return xforms[i]; }   // GUESS name (an inline accessor in retail)
   void   sub_4bc124();
   bool   sub_4bc6fc();                  // 0x4bc6fc (vehicle-p3 GUESS 0.2: the object has a name)
   void   sub_4bc574(char *buf);         // 0x4bc574 (vehicle-p3 GUESS 0.2: copies its name into buf)
   void   sub_4bc2e8(char *p);           // 0x4bc2e8 (vehicle-p3 GUESS 0.1)
   void   sub_4bc330(const char *name, ResourceManager *rm);   // 0x4bc330 (GUESS 0.1)
   void   sub_4bc7c4();                  // 0x4bc7c4 (GUESS 0.1)
   int    sub_4bc040(const char *name);   // 0x4bc040 (tank3 GUESS 0.4: the index of a named animation sequence, -1 if none)
   struct SeqThread *sub_620190();       // 0x620190 (tank3 GUESS 0.3: makes a thread for a sequence)
   void   sub_61ffec(int n) { ((TS::ShapeInstance *)this)->setDetailLevel(n); }   // 0x61ffec is TS::ShapeInstance::setDetailLevel (swapped ts_shapeInst; GUESS 0.4: AimObj is a shape instance); called with 0 and with the node counter
};
// a node transform of the shape instance: the same 13 dwords as a TMat3F, but retail copies it with one `rep movsd`, so it is a plain struct
struct NodeXform { int flags; float m[9]; float p[3]; };
struct Shape
{
   char pad00[4];
   float radius;                         // +4 (GUESS 0.2)
   Point3F center;                       // +8 (GUESS 0.2)
   int findNode(const char *name);
};   // 0x615ddc (retail name Shape::findNode)
struct ShapeNode
{
   RMat3F *mat;                          // +0
   RMat3F *parentMat;                    // +4 (of a child node: the matrix of its parent)
   char    pad08[9 - 8];
   char    flag9;                        // +9
   char    pad0a[0x10 - 0xa];
   ShapeNode *next;                      // +0x10 (a sibling chain)
   ShapeNode *child;                     // +0x14
};

// A control axis (the objects at Vehicle +0x5b0..+0x5bc); functions 0x483d68, 0x483fa4, 0x4843b0, 0x4843e0, 0x484428. GUESS (0.2).
struct Axis
{
   char   pad[0x44];
   float  value;                         // +0x44
   float  scale;                         // +0x48 (GUESS 0.2: the gain the controls multiply the value with)
   void   clear();                       // 0x430bd0 (GUESS 0.3: value = 0)
   void   sub_4843b0();                  // 0x4843b0 (vehicle-p3 GUESS 0.2)
   float  get();                         // 0x430bd8 (GUESS 0.3: updates from the device (0x484010), returns value)
};
struct IntRef
{
   int    *p;
   int    get() { return p ? *p : 0; }   // GUESS 0.3: retail reads it through an inline member (lea this, test, load)
};
struct Sub04 { char pad[0x20]; char f20; };   // what +0xb04 points to (GUESS 0.2: a flag byte at +0x20 blocks the controls)
struct NavTarget { char pad[0x48]; BitSet32 flags48; char pad4c[0x214 - 0x4c]; int unk214; };   // tank4 GUESS 0.2 (a Vehicle)
struct Navigator
{
   char   pad[0x78];
   NavTarget *target78;                  // +0x78 (tank4 GUESS 0.2: the object the navigator follows; a Vehicle: +0x48 flags, +0x214)
   char   pad7c[0xa4 - 0x7c];
   int    unkA4;
   char   pada8[0xe4 - 0xa8];
   int    maneuver;                      // +0xe4 (tank4: 7 is tested by sub_432cd8; as vehicleOrders.h)
   char   pade8[0x195 - 0xe8];
   char   flag195;                       // +0x195 (set to the same value navInit was given)
   void   sub_429e54(int a, int b);      // 0x429e54 (tank4 GUESS 0.2)
   void   sub_42d834(bool b);            // 0x42d834 (veh3 GUESS 0.2: set by aiTick from the zigzag output / true)
   int    getManeuver() { return maneuver; }   // inline in retail (tank4 GUESS: sub_432cd8 reloads the navigator pointer for each)
   NavTarget *getTarget() { return target78; }
};

// What +0x204 of a vehicle points to (the vehicle definition read from the datablock scripts, 1999 `hercData`). GUESS names.
// a pair of ints with Point2I's inline operator== (Point2I itself has a constructor, which a union member cannot have)
struct Int3 { int x, y, z; int operator ==(const Int3 &c) const { return (x == c.x) && (y == c.y) && (z == c.z); }
                          int operator !=(const Int3 &c) const { return (x != c.x) || (y != c.y) || (z != c.z); } };   // like a Point3I (no constructor)
struct IntPair { int x, y; int operator ==(const IntPair &c) const { return (x == c.x) && (y == c.y); } };
struct PosCode { char pad[0x28]; void sub_49045c(Point3F *pos, char *moved, char *zoneChanged); void sub_490564(BitStream *stream, bool full); };   // 0x49045c, 0x490564 (tank3 GUESS 0.2)
struct ResHolder { char pad[0x60]; ResourceManager *rm; };   // what the manager returns for id 2: the resource manager at +0x60 (as in SaveGame.h, GUESS)
class VehicleDef
{
public:
   int   id0;                            // +0x00
   int   id;                             // +0x04 (the lookup 0x49aacc compares it with the vehicle id)
   char  pad08[0x0c - 0x08];
   char  noSim;                          // +0x0c (GUESS 0.2: set -> the per-step client/ghost/aim work is skipped)
   char  pad0d[0x14 - 0x0d];
   char  field14[0x19 - 0x14];           // +0x14 (vehicle-p3 GUESS 0.1: passed by address to AimObj::sub_4bc2e8)
   char  shapeName[0x48 - 0x19];         // +0x19 (tank3: the shape resource name setVehicleType loads, GUESS 0.4)
   Point3F pos48;                        // +0x48 (GUESS 0.2: passed by value to the setup of the embedded object at Vehicle +0x518)
   float unk54;                          // +0x54 (passed to the navigator setup; a float: retail pushes it from memory)
   float unk58;                          // +0x58 (the mass: passed to the mass setter)
   char  pad5c[0x7c - 0x5c];
   float turn7c;                         // +0x7c (tank4 GUESS 0.2: turn rate terms of sub_43372c)
   char  pad80[0x88 - 0x80];
   float turn88, turn8c;                 // +0x88, +0x8c
   char  fireNet[0x20];                  // +0x90 (veh3: the names of the four .ai nets, passed by loadAIData)
   char  targetPartNet[0x20];            // +0xb0
   char  maneuverNet[0x20];              // +0xd0
   char  retreatNet[0x20];               // +0xf0
   char  smooth;                         // +0x110 (GUESS 0.3: 0 = the aim angles jump to their targets, else they ease by aimRate)
   char  pad111[0x118 - 0x111];
   struct { int count; int getCount() { return count; } } slotList;   // +0x118 (the slot count; read through an inline member in retail: write() takes the address first)
   char  pad11c[0x128 - 0x11c];
   unsigned char numBytes;               // +0x128
   char  pad129[0x138 - 0x129];
   char  list138[0x10];                  // +0x138 (tank3: a list passed to Obj234::sub_463b08)
   char  list148[0x10];                  // +0x148
   unsigned char bytes[0x164 - 0x158];   // +0x158 (copied into a local buffer for the weapon array)
   short slots[18];                      // +0x164 (numSlots shorts, copied to the vehicle at +0x728; the array runs on past +0x188)
   float aimRate;                        // +0x188 (GUESS 0.3: the largest change of an aim angle per second)
   short slotsTail[6];                   // +0x18c
   int   soundId;                        // +0x1a0 (GUESS 0.3: the id of the vehicle's looping sound; -1: none)
};

// the global Vector<int> of the second Tank file (retail 0x71e494; defined in tank_p2.cpp, its static constructor/destructor are 0x432ae0/0x432af0)
extern Vector<int> tankDamageLists;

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
   char   pad8c[0x224 - 0x8c];
   char   flag224;                       // +0x224 (GUESS 0.2)
   char   pad225[0x234 - 0x225];
   AimObj *unk234;                       // +0x234 (tank3: was int; setVehicleType stores the shape instance here)
   char   pad238[0x2e4 - 0x238];
};

struct RecordHost;
StreamIO *sub_41a498(RecordHost *host, class Vehicle *v);   // 0x41a498 (tank3 GUESS 0.2: the recorder's stream for an object, or 0)
float tmatHeading(TMat3F *tm);            // 0x4793e0 (GUESS 0.2: the heading of a transform)
VehicleDef *sub_4670c0(int id);           // 0x4670c0 (vehicle-p3 GUESS 0.3: the definition of a vehicle id)

struct Sub518 { char pad[0x78]; void sub_46d460(AimObj *o, bool b, Point3F v, float f); };   // 0x46d460 (GUESS 0.2: an embedded helper object; size unknown)
struct Part69c                           // what +0x69c points to (GUESS 0.2: a child vehicle part with its own transform and velocity)
{
   char    pad00[0x94];
   TMat3F  xf94;                         // +0x94
   char    pad_c8[0x194 - 0x94 - sizeof(TMat3F)];
   Point3F vel194;                       // +0x194
   char    pad1a0[0x308 - 0x1a0];
   float   t308;                         // +0x308
};
struct ShapeDef { char pad[0xc0]; int count; };
class AimObj;
struct Obj234 { char pad[0xc0]; void sub_462f20(int a, AimObj *o); void sub_463b08(bool a, bool b, void *l1, void *l2); void sub_46409c(BitStream *s); void sub_4646d0(BitStream *s); void sub_4623f8(int lo, int hi, Vector<int> *out); void sub_4642ac(BitStream *s); void sub_4646f0(BitStream *s); };   // 0x462f20, 0x463b08 (GUESS 0.2)         // +0xc0
struct ShapeHdr { char pad[0x14]; ShapeDef *def; };     // +0x14
struct ShapeHdr2 { char pad[4]; struct Part4 *p4; };
struct Part4 { char pad[0x98]; Point3F pos98; };
// vehicle-p3 helper stubs (GUESS names 0.2; layouts from the offsets the net functions use)
struct Elem18 { char pad[0x18]; float f18; };          // what a list5a0 entry points to
struct PairA { int id; Elem18 *p; };                   // list5a0 element (8 B)
struct PairB { int a; int b; };                        // list718 element (8 B)
struct ProbeA                                          // 0x18 B at Vehicle +0x3e4 (the helper 0x47f140)
{
   char   on;                                          // +0
   char   pad01[0x10 - 1];
   struct { char pad[0xc0]; float f; } *q10;           // +0x10 (the second helper 0x47f168 reads q10->f, 0 when null)
   struct { char pad[0x1c]; float f; } *r14;           // +0x14
   bool   sub_47f140();                                // 0x47f140 (retail out-of-line copy of an inline: on && r14->f > 0)
   void   sub_40e5d0(bool on, int a);                  // 0x40e5d0 (GUESS 0.2)
};
struct ToggledSystem                                   // at Vehicle +0x3fc (retail RTTI/name ToggledSystem, 0x40eae0 setActive; 0x18 B, GUESS layout)
{
   char   on;
   char   pad01[0x10 - 1];
   void  *q10;
   struct { char pad[0x1c]; float f; } *r14;
   bool   sub_47f184();                                // 0x47f184 (retail out-of-line copy of an inline)
   void   setActive(bool on, int a);                   // 0x40eae0 (retail name)
};
struct Obj9c8 { char pad[8]; void sub_54cf3c(Net::GhostManager *gm, DWORD mask, BitStream *stream); void sub_54cf98(Net::GhostManager *gm, BitStream *stream, bool initial); };   // 0x54cf98 (the reader twin)   // 0x54cf3c (GUESS 0.2: packs the state of the embedded object at +0x9c8)
struct ToggleB { int pad0; bool v; char pad5[3]; void sub_40dacc(bool b); };   // the object at Vehicle +0xad0 (GUESS 0.2: a flag byte at +4; 0x40dacc sets it)
class Vehicle;
struct Part60 { char pad[0x5c]; void sub_54d938(Vehicle *v, int zero, Point3F pos, float dt); };   // 0x54d938 (veh3 GUESS 0.2; the position is passed by value, then the step time)
struct PartBC { char pad[0x10]; void sub_40e204(float *f, Vehicle *v, float val, bool server); };   // 0x40e204 (veh3 GUESS 0.2)
struct FloatTarget { char pad[0xb4]; float f0b4; };
struct Sub0a04                                          // the object at Vehicle +0xa04 (GUESS 0.2, size unknown beyond +0xd4)
{
   IntRef ref;                                         // +0
   char   pad04[0x20 - 4];
   float  f20;                                         // +0x20 (vehicle +0xa24: veh3, passed to the helper 0x40e204)
   char   pad24[0x30 - 0x24];
   char   f30;                                         // +0x30 (vehicle +0xa34: read by unpackUpdate)
   char   pad31;
   char   f32;                                         // +0x32 (vehicle +0xa36)
   char   pad33[0x3c - 0x33];
   char   f3c, f3d, f3e;                               // +0x3c.. (set by packUpdate when mask & 0x200)
   char   pad3f[0x60 - 0x3f];
   Part60 p60;                                         // +0x60 (vehicle +0xa64, veh3 GUESS 0.2)
   PartBC pbc;                                         // +0xbc (vehicle +0xac0)
   ToggleB tgl;                                        // +0xcc (vehicle +0xad0; tgl.v = +0xad4 is a bool: retail passes the byte to writeFlag unchanged)
   float  sub_46565c();                                // 0x46565c (GUESS 0.2: returns a 0..1 float)
   void   sub_4662f8(BitStream *stream, int a, int c, int b);   // 0x4662f8 (retail pushes the last two arguments in the order 7, 5)
   void   sub_466438(BitStream *stream, int a, int c, int b);   // 0x466438 (the reader twin)
   void   sub_465704(bool a, int b, float c);          // 0x465704 (GUESS 0.1)
   float  getTargetF() { return ref.p ? ((FloatTarget *)ref.p)->f0b4 : 0.0f; }   // inline in retail (GUESS: reads +0xb4 of what the pointer at +0 refers to)
   void   markAll() { f3c = f3d = f3e = 1; }          // inline in retail (lea eax,[this]; mov dl,1; three byte stores)
};

namespace SimGui { class HudManager : public SimObject { public: char pad4c[0x288 - 0x4c]; void sub_509ca4(int a); }; }   // 0x509ca4 (GUESS 0.1; RTTI size 0x288, as tank_p.h)
struct MountAI                           // one record per weapon mount (0x38 B; GUESS names 0.3): the state floats bound to the fire net
{
   char   pad00[4];
   Point3F target;                       // +4 (GUESS 0.2: passed to WeaponArray::fire)
   char   pad10[0x1c - 0x10];
   float  range;                         // +0x1c ("Range")
   float  weaponLock;                    // +0x20 ("Weapon Lock")
   float  weaponReady;                   // +0x24 ("Weapon Ready")
   float  fire;                          // +0x28 ("Fire")
   char   pad2c[0x30 - 0x2c];
   char   hasAim;                        // +0x30 (veh3 GUESS 0.3: the weapon found an aim point)
   char   pad31[0x34 - 0x31];
   BayesNetInstance *net;                // +0x34
};
struct Obj604 : public SimMovement          // the object at Vehicle +0x604 (veh2 GUESS 0.2: the controlling/target object: a SimMovement, its position is read, +0x48 type bits)
{
   char   pad1fc[0x360 - 0x1fc];
   unsigned char team360;                // +0x360 (veh3 GUESS 0.2: a side/team bit mask of the non-vehicle objects (type bit 0x800000))
   char   pad361[0x428 - 0x361];
   unsigned char team428;                // +0x428 (the same for vehicles (type bit 0x200); Vehicle +0x428 is this value)
   unsigned char getSide()               // inline in retail (GUESS name)
   {
      unsigned char r = 0;
      BitSet32 a = type;
      if (a & 0x200)
         r = team428;
      else
      {
         BitSet32 b = type;
         if (b & 0x800000)
            r = team360;
      }
      return r;
   }
   BitSet32 getType() { return type; }   // GUESS (inline in retail: the value is copied to a temporary)
   void    sub_46963c(int controlType, int a);   // 0x46963c (GUESS 0.1)
};
// retail RTTI IssueOrderEvent (52 B, base SimEvent; a copy of vehicleOrders.h, which cannot be included here because it declares its own Vehicle)
class IssueOrderEvent : public SimEvent
{
public:
   bool  playSound;      // +0x20
   int   order;          // +0x24
   int   targetId;       // +0x28
   void *param;          // +0x2c
   int   speed;          // +0x30
   IssueOrderEvent() { type = 0x464; }
};
// 0x1c B: a Timer plus a started flag at +0x18 (inline pair in retail; the copies 0x47b080/0x47b08c belong to the helper set of this file). GUESS 0.3.
struct RunTimer
{
   Timer t;
   bool  started;
   void   reset();            // 0x47b080 (not expanded inline in retail: a call; the copies are in the helper set of each Vehicle file)
   double getElapsed();       // 0x47b08c
};
class Vehicle : public SimMovement
{
public:
   // ---- nested order classes (copied from vehicleOrders.h: GUESS names; the RTTI names are Vehicle::OrderAttack, Vehicle::OrderRetreat) ----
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
   char   pad20b[0x20d - 0x20b];
   bool   flag20d;                       // +0x20d (vehicle-p3, GUESS 0.2: a flag packUpdate sends right after the controlled flag)
   char   pad20e[0x210 - 0x20e];
   int    mode;                          // +0x210 (0: normal, 1 and 2: other modes)
   int    unk214;                        // +0x214 (tank4 GUESS 0.2: compared with a global by sub_432cd8)
   char   pad218[0x21c - 0x218];
   int    id21c;                         // +0x21c (veh3 GUESS 0.2: an object id; the container query results are read through it)
   union { char zone220[0x14];           // +0x220 (memset by reset)
           struct { char pad220[0xc]; IntPair lastAim; } ctl; };   // tank3: +0x22c (the last quantised aim and turn values sent: a Point2I, GUESS 0.3)
   Obj234 obj234;                        // +0x234 (0xc0 B; tank3: only the two members setVehicleType calls)
   Navigator *nav;                // +0x2f4 (the Navigator object)
   struct RecordHost *recHost;           // +0x2f8 (tank3: the object the recorded-controls functions ask for a stream; GUESS 0.2)
   char   flag2fc;                       // +0x2fc (vehicle-p3: tested at the end of packUpdate; 0x47793c is called when set)
   bool   flag2fd;                       // +0x2fd
   char   pad2fe[0x314 - 0x2fe];
   int    controlType;                   // +0x314 (0x800 = remote?)
   WeaponArray *weapons;                 // +0x318
   char   pad31c[0x32d - 0x31c];
   char   idString[0x338 - 0x32d];       // +0x32d (the id as text, passed to the scripts)
   char  *name338;                       // +0x338 (vehicle-p3: a name string written by write(), writeCharString; GUESS 0.3)
   char   pad33c[0x340 - 0x33c];
   char   scriptA[0x344 - 0x340];        // +0x340 (script event names, GUESS; the attack announcement passes +0x340)
   char   scriptB[0x350 - 0x344];        // +0x344
   char   pad350[0x358 - 0x350];
   char   scriptC[0x388 - 0x358];        // +0x358 (veh2: the script name passed to executeVehicleScript with the target id, GUESS 0.2)
   float  unk388;                        // +0x388 (tank4 GUESS 0.2: a factor of the turn rate in sub_43372c)
   char   pad38c[0x3a8 - 0x38c];
   float  f3a8;                          // +0x3a8 (vehicle-p3: sent with writeFloat(f, 3) by packUpdate; GUESS 0.2)
   char   pad3ac[0x3e4 - 0x3ac];
   ProbeA probe3e4;                      // +0x3e4 (vehicle-p3: 0x18 B, isOn() = 0x47f140)
   ToggledSystem probe3fc;                      // +0x3fc (isOn() = 0x47f184)
   char   pad414[0x428 - 0x414];
   int    unk428;                        // +0x428 (vehicle-p3: a 4-bit value sent with the shape name; written by write())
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
   Resource<ShapeHdr> hdr590;            // +0x590 (tank3: was ShapeHdr*; retail: a ResourceObject*, +0x14 is the resource) (GUESS 0.2: what the vehicle was made from; +0x14 -> definition, +0xc0 the node count)
   AimObj *obj594;                       // +0x594 (owned, deleted by the destructor)
   HercImage *image;                     // +0x598
   const char *name59c;                  // +0x59c (vehicle-p3: a name string; when 0 the name comes from obj594 (0x4bc574))
   Vector<PairA> list5a0;                // +0x5a0 (vehicle-p3: count at +0x5a0, array at +0x5ac, elements of 8 bytes)
   Axis  *axisA;                         // +0x5b0 (control axis objects: 0x5b0, 0x5b4, 0x5b8, 0x5bc)
   Axis  *axisB;                         // +0x5b4
   Axis  *axisC;                         // +0x5b8
   Axis  *axisD;                         // +0x5bc
   char   pad5c0[4];
   int    nodeIndex;                     // +0x5c4 (GUESS 0.3: the index of the vehicle's node/transform in the obj594 arrays)
   char   pad5c8[0x5d0 - 0x5c8];
   BitSet32 flags5d0;                    // +0x5d0
   BitSet32 flags5d4;                    // +0x5d4 (bit 0x40: powered)
   BitSet32 flags5d8;                    // +0x5d8 (bit 1: remote/ghost-controlled?)
   PosCode pos5dc;                       // +0x5dc (0x28 B: three words, the last position code sent; tank3)
   struct Obj604 *unk604;                // +0x604 (veh2: an object with the type bits at +0x48, GUESS 0.2: the controlling player/client object)
   char   pad608[0x648 - 0x608];
   Point3F v648;                         // +0x648 (GUESS 0.2: a direction the vehicle keeps normalised)
   char   pad654[0x660 - 0x654];
   int    unk660;                        // +0x660 (the first index of the damage lookup table)
   int    unk664;                        // +0x664
   Vector<int> *unk668;                  // +0x668 (points at a global Vector in the Tank file)
   int   *list66c;                       // +0x66c (vehicle-p3: a new[] block, count first, then the part ids; GUESS 0.3)
   char   pad670[0x67c - 0x670];
   char   *unk67c;                       // +0x67c (the damage lookup table, indexed by part minus unk660)
   int    unk680;                        // +0x680 (vehicle-p3: a part index, -1: none)
   float  f684, f688, f68c, f690, f694, f698;   // +0x684.. (vehicle-p3: velocity components sent scaled)
   Part69c *part69c;                     // +0x69c
   TMat3F xform6a0;                      // +0x6a0 (GUESS 0.3: the base transform of the part)
   char   pad6d4[0x714 - 0x6a0 - sizeof(TMat3F)];
   BitSet32 flags714;                    // +0x714 (bit 0x8000 tested by setMode: GUESS 0.2)
   Vector<PairB> list718;                // +0x718 (vehicle-p3: count +0x718, array +0x724; elements of 8 bytes)
   short  slotCopy[1];                   // +0x728 (VehicleDef::slots are copied here)
   char   pad72a[0x750 - 0x72a];
   BitSet32 flags750;                    // +0x750 (veh2: bit 0x8000000 skips the fire AI, GUESS 0.2)
   Vector<Order *> orders;               // +0x754 (veh3: as vehicleOrders.h; count, max, block, array +0x760)
   // ---- the AI state floats (veh2: the names are the state names the four .ai nets are bound to by loadFireAI/loadTargetPartAI/loadManeuverAI/loadRetreatAI,
   // 0x47c9d8-0x47d2c8; the member names are GUESSES 0.4, the offsets are the bound addresses). Several nets bind the same float.
   float  ai_zigzag;                     // +0x764
   BayesNetInstance *netTargetPart;      // +0x768 (loadTargetPartAI)
   BayesNetInstance *netManeuver;        // +0x76c (loadManeuverAI)
   BayesNetInstance *netRetreat;         // +0x770 (loadRetreatAI)
   float  ai_TrgtYes, ai_TrgtNo, ai_TFYes, ai_TFNo;            // +0x774..+0x780
   float  ai_Undetected, ai_Detected;                          // +0x784, +0x788
   float  ai_Targetuers1, ai_Targetuers2, ai_Targetuersn;      // +0x78c..+0x794
   float  ai_AgrHi, ai_AgrLo, ai_fitHi, ai_f7a4, ai_fitLo;     // +0x798..+0x7a8
   float  ai_Frontal, ai_Behind, ai_armed, ai_unarmed;         // +0x7ac..+0x7b8
   float  ai_imArmed, ai_imUnarmed;                            // +0x7bc, +0x7c0
   float  ai_DmgHi, ai_DmgMed, ai_DmgLo;                       // +0x7c4..+0x7cc
   float  ai_circle, ai_flank, ai_snipe, ai_ram, ai_straffe, ai_straightstop;   // +0x7d0..+0x7e4
   float  ai_Veteran, ai_Rookie, ai_retreat;                   // +0x7e8..+0x7f0
   float  ai_Left, ai_Right, ai_Straight;                      // +0x7f4..+0x7fc
   float  ai_targetLeftBody, ai_targetRightBody, ai_targetBody, ai_targetWeapon, ai_targetRandom;   // +0x800..+0x810
   char   pad814[0x828 - 0x814];
   int    targetPart;                    // +0x828 (veh2/veh3: the part index aiChooseTargetPart picked)
   MountAI *mountAI;                     // +0x82c (a new[] array with one 0x38-byte record per weapon mount)
   char pad830[0x86c - 0x830];
   Point3F aimCenter;                    // +0x86c (veh3 GUESS 0.3: the mean aim point of the mounts, or the target position)
   DeltaTimer aiTimer[7];                // +0x878..+0x8e8 (veh3 GUESS 0.3: aiTick: 0 target, 1 target part + maneuver pick, 2 fire, 3 visibility, 4 (set only), 5 nearby targets, 6 maneuver)
   RunTimer timer8e8;                    // +0x8e8 (0x1c B: a Timer and a started flag; reset 0x47b080, getElapsed 0x47b08c)
   char pad904[0x94c - 0x904];
   Timer  timer94c;                      // +0x94c (0x18 B)
   char pad964[0x96c - 0x964];
   float  f96c, f970;                    // +0x96c, +0x970 (veh3: the sound/voice intervals compared with timer94c)
   char pad974[0x9ac - 0x974];
   float  unk9ac, unk9b0, unk9b4;        // +0x9ac..
   char   unk9b8;                        // +0x9b8 (a flag byte: no pilot AI when set)
   char   pad9b9[3];
   int    unk9bc;                        // +0x9bc (vehicle-p3: written by write())
   char  *str9c0;                        // +0x9c0 (vehicle-p3: a string read by the initial unpackUpdate; GUESS 0.2)
   struct Obj9c4 *obj9c4;
   Obj9c8 obj9c8;                   // +0x9c8 (an object with a member taking the step time, 0x54cbf0)
   bool   powered;                       // +0x9d0
   char   pad9d1[0xa04 - 0x9d1];
   Sub0a04 sub0a04;                      // +0xa04 (vehicle-p3: the object tank_p.h calls refA04; ref at its +0)
   char   padA04b[0xb04 - 0xa04 - sizeof(Sub0a04)];
   Sub04 *ptrB04;                        // +0xb04
   char   padB08[0xb2c - 0xb08];
   char  *strB2c;                        // +0xb2c (vehicle-p3: a string, written last by write(); GUESS 0.3)
   virtual bool processEvent(const SimEvent *);
   virtual bool processQuery(SimQuery *);
   virtual void inspectRead(Inspect *);
   virtual void inspectWrite(Inspect *);
   virtual bool onAdd();
   virtual void onRemove();
   virtual void onDeleteNotify(SimObject *);
   virtual void setMode(int newMode);    // slot 55 (GUESS 0.3, Tank 0x432328)
   virtual void vfunc56();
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
   DECLARE_PERSISTENT(Vehicle);          // slot 5 getClass 0x481380, retail static 0x6c66d0 (TaggedClass<Vehicle>, tag 'VEHI')
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, Vehicle 0x481388
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // slot 1, Vehicle 0x48194c
   DWORD  packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, Vehicle 0x47f4b0
   void   unpackUpdate(Net::GhostManager *gm, BitStream *stream);          // slot 26 (Vehicle: address unknown, GUESS)
   bool   sub_46fc4c(int id);            // 0x46fc4c (vehicle-p3)
   void   sub_468690(bool b);            // 0x468690
   char   sub_4740c8(int a);             // 0x4740c8
   void   sub_478d0c(int a, int b);      // 0x478d0c
   void   sub_4728fc(int a);             // 0x4728fc
   void   sub_4738f4();                  // 0x4738f4
   void   sub_479640(int a, char b);     // 0x479640
   void   sub_479718(int a);             // 0x479718
   void   sub_4695b0(BitStream *stream); // 0x4695b0 (the reader twin of 0x469560)
   void   sub_469560(BitStream *stream); // 0x469560
   void   sub_47793c();                  // 0x47793c
   void   sub_47f204(BitStream *stream);   // 0x47f204 (vehicle-p3)
   void   sub_47f2f4(BitStream *stream);   // 0x47f2f4 (vehicle-p3)
   void   sub_477cc0();                  // 0x477cc0 (tank3 GUESS 0.2: copies the definition's slot list)
   void   sub_46cd58();                  // 0x46cd58 (GUESS 0.1)
   void   buildDamageLookup(int a, int b, bool c);   // 0x468950 (retail name Vehicle::buildDamageLookup)
   void   recalcMass();                  // 0x467ef8 (retail name Vehicle::recalcMass)
   void   sub_586878(TMat3F tm, bool flag);   // 0x586878 (tank4 GUESS 0.2: a SimMovement member taking the transform by value)
   void   setTransformMat(TMat3F *tm);   // 0x586508 (GUESS 0.2: a SimMovement member)
   bool   baseMessageEvent(const SimMessageEvent *ev);   // 0x46ab2c (GUESS)
   bool   baseActionEvent(const SimActionEvent *ev);   // 0x46b6f8 (GUESS 0.2: the Vehicle handler of the other actions)
   // veh2: the AI net loaders (0x47c9d8-0x47d2c8; retail names, scripting tables) and the other members of the file before the net file (GUESS names 0.2)
   bool   aiArtilleryFire();                     // 0x479954 (retail name Vehicle::aiArtilleryFire)
   void   setPilotId(int id);                    // 0x47b0a8 (veh3 GUESS 0.3: stores the pilot id +0x9bc; loads the AI data when the vehicle is in a manager)
   Obj9c4 *loadAIData();                         // 0x47b0bc (retail name; returns the pilot record)
   void   aiTick(float dt);                      // 0x47b56c (veh3 GUESS 0.3: the per-step AI/timer update, called from the Tank/Herc tick)
   void   aiAcquireNearby();
   void   aiUpdateAim();                         // 0x47bd10 (veh3 GUESS 0.3: the aim point of the weapons, sets the aim vector)
   void   aiChooseTargetPart();                  // 0x47e1ac (veh2 GUESS)
   void   aiUpdateManeuver();                    // 0x4ad060 (vehicleOrders.h)
   void   popOrder();                            // 0x4ac798 (vehicleOrders.h)
   bool   isFlag20() const { return flags5d8.test(0x20); }                     // 0x47ba48 (veh3 GUESS 0.3)
   bool   sub_479fbc(int id);                    // 0x479fbc (veh3 GUESS 0.2: the id is in the vector at +0x984)
   void   aiFire();                              // 0x47c498 (GUESS name 0.3: the per-step fire AI of the weapon mounts)
   void   aiSetRange();                          // 0x47c638 (GUESS 0.3: the Range inputs of the fire nets)
   void   aiSetReady();                          // 0x47c6f4 (GUESS 0.3: the Weapon Lock inputs)
   void   aiSetMountInputs(Weapon *w, int mount);   // 0x47d2c8 (GUESS 0.3: the other inputs of one mount's fire net)
   float  aiRangeScale(Obj604 *o);               // 0x47d8cc (GUESS 0.2)
   void   aiSpreadFire(int mount);
   bool   aiOutOfAmmo();                         // 0x47efe8 (GUESS 0.3: all weapons that use ammunition are empty: sets flags750 bit 0x2000000)
   bool   canSee(const Point3F *to, int objId);    // 0x47e648 (GUESS 0.3: a line from the vehicle to `to` hits the object with this id first; true for artillery)
   void   aiUpdateVisible();                     // 0x47e744 (GUESS 0.3: sets flags5d8 bit 0x80 from canSee of the target)
   void   aiUpdateTarget();                      // 0x47d93c (GUESS 0.3)
   Obj604 *aiChooseTarget();                  // 0x47dae4 (GUESS 0.3)
   void   aiEvaluateRetreat();                   // 0x47efd4 (GUESS 0.3: evaluates the retreat net)               // 0x47c7b4 (GUESS 0.3)
   int    nextSameType(int mount);               // 0x47c8fc (GUESS 0.3: the next mount holding a weapon of the same type, -1: none)
   bool   loadFireAI(const char *name);          // 0x47c9d8
   bool   loadTargetPartAI(const char *name);    // 0x47cbc0
   bool   loadManeuverAI(const char *name);   // 0x47cd94 (veh3: the second int parameter veh2 had is not needed: the 4-byte local is the Resource)
   bool   loadRetreatAI(const char *name);       // 0x47d130
   void   pushOrder(Order *o);                   // 0x4ac760 (vehicleOrders)
   void   setTarget(SimObject *obj);             // 0x46f30c (vehicleOrders.h)
   bool   playOrderSound(int sound, int prio, float a, float b, int unk);   // 0x4799f8 (vehicleOrders.h)
   void   pushAttack(int tgt)                    // inline in retail (as vehicleOrders.h)
   {
      OrderAttack *o = new OrderAttack;
      o->type = ORD_Attack;
      o->target = tgt;
      o->unk18 = 0;
      pushOrder(o);
   }
   void   pushRetreat(int tgt, const Point3F *p)   // inline in retail (as vehicleOrders.h)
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
   bool   isFlagged() const { return flags5d8.test(1); }
   bool   isFlag10() const { return flags5d8.test(0x10); }
   bool   isFlag4() const { return flags5d8.test(4); }       // inline in retail (tank3, GUESS name: the packUpdate tests show a bool-returning helper)
   bool   isMode0() { return mode == 0; }                  // inline in retail (GUESS names)
   bool   isPlayable() { return mode == 0 && !disabled; }   // inline in retail (the 0x49afbc test)
};
#endif
