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

// A count and up to 12 weapon ids (13 bytes), as in Weapon.h
struct WeaponList
{
   unsigned char count;
   unsigned char ids[12];
};
struct Weapon;
struct WeaponGroup { char pad[0x10]; bool isMember(int i); void setMember(int i, bool b); };   // 0x496db0, 0x496d88 (Weapon.h)
struct WeaponMount { char pad00[0xc8]; void *weapon; char padcc[0x138 - 0xcc]; };   // 0x138-byte element of WeaponArray::mounts (Weapon.h, GUESS names)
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
   void   writeAmmo(BitStream *s);       // 0x495b2c
   void   readIds(BitStream *s);         // 0x495f6c
   void   readAmmo(BitStream *s);        // 0x495bac
   void   readSelection(StreamIO *s);    // 0x495e48
   void   writeSelection(StreamIO *s);   // 0x495e94
   Weapon *getCurrentWeapon();           // 0x4965f8
   void   nextInGroup();                 // 0x496774
   void   selectInitial();               // 0x4967e0
   void  *getWeapon(int i) { if (i < mounts.size()) return mounts[i].weapon; return 0; }   // inline (Weapon.h)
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
   char  pad90[0x110 - 0x90];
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
struct Sub0a04                                          // the object at Vehicle +0xa04 (GUESS 0.2, size unknown beyond +0xd4)
{
   IntRef ref;                                         // +0
   char   pad04[0x30 - 4];
   char   f30;                                         // +0x30 (vehicle +0xa34: read by unpackUpdate)
   char   pad31;
   char   f32;                                         // +0x32 (vehicle +0xa36)
   char   pad33[0x3c - 0x33];
   char   f3c, f3d, f3e;                               // +0x3c.. (set by packUpdate when mask & 0x200)
   char   pad3f[0xcc - 0x3f];
   ToggleB tgl;                                        // +0xcc (vehicle +0xad0; tgl.v = +0xad4 is a bool: retail passes the byte to writeFlag unchanged)
   float  sub_46565c();                                // 0x46565c (GUESS 0.2: returns a 0..1 float)
   void   sub_4662f8(BitStream *stream, int a, int c, int b);   // 0x4662f8 (retail pushes the last two arguments in the order 7, 5)
   void   sub_466438(BitStream *stream, int a, int c, int b);   // 0x466438 (the reader twin)
   void   sub_465704(bool a, int b, float c);          // 0x465704 (GUESS 0.1)
   void   markAll() { f3c = f3d = f3e = 1; }          // inline in retail (lea eax,[this]; mov dl,1; three byte stores)
};

namespace SimGui { class HudManager : public SimObject { public: char pad4c[0x288 - 0x4c]; void sub_509ca4(int a); }; }   // 0x509ca4 (GUESS 0.1; RTTI size 0x288, as tank_p.h)
class Vehicle : public SimMovement
{
public:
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
   char   pad218[0x220 - 0x218];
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
   char   scriptA[0x344 - 0x33c];        // +0x33c (script event names, GUESS)
   char   scriptB[0x350 - 0x344];        // +0x344
   char   pad350[0x388 - 0x350];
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
   int    unk604;                        // +0x604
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
   char   pad72a[0x9ac - 0x72a];
   float  unk9ac, unk9b0, unk9b4;        // +0x9ac..
   int    unk9b8;
   int    unk9bc;                        // +0x9bc (vehicle-p3: written by write())
   char  *str9c0;                        // +0x9c0 (vehicle-p3: a string read by the initial unpackUpdate; GUESS 0.2)
   struct { char pad[0x20]; char *name; } *obj9c4;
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
   bool   isFlagged() const { return flags5d8.test(1); }
   bool   isFlag10() const { return flags5d8.test(0x10); }
   bool   isFlag4() const { return flags5d8.test(4); }       // inline in retail (tank3, GUESS name: the packUpdate tests show a bool-returning helper)
   bool   isMode0() { return mode == 0; }                  // inline in retail (GUESS names)
   bool   isPlayable() { return mode == 0 && !disabled; }   // inline in retail (the 0x49afbc test)
};
#endif
