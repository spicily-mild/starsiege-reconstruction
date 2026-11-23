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
struct SeqThread;
struct ShapeHdr;
namespace TS { class Shape; }
class ESShapeInstance   // was AimObj (esshape 2026-11-23: the retail class ESShapeInstance, RTTI)
{
public:
   virtual ~ESShapeInstance();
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
   ESShapeInstance(const Resource<TS::Shape> &res, ResourceManager &rm);   // 0x4bbf94 (signature from esShapeInstance.cpp, esshape 2026-11-23; was AimObj(Resource<X> *, ResourceManager *))
   TMat3F &xformAt(int i) { return xforms[i]; }   // GUESS name (an inline accessor in retail)
   void   updateDetail();
   int    findSequence(const char *name);   // 0x4bc040 (tank3 GUESS 0.4: the index of a named animation sequence, -1 if none)
   struct SeqThread *sub_620190();       // 0x620190 (tank3 GUESS 0.3: makes a thread for a sequence)
   void   sub_61ffec(int n) { ((TS::ShapeInstance *)this)->setDetailLevel(n); }   // 0x61ffec is TS::ShapeInstance::setDetailLevel (swapped ts_shapeInst; GUESS 0.4: AimObj is a shape instance); called with 0 and with the node counter
};
typedef ESShapeInstance AimObj;   // the stand-in name the vehicle/staticShape files use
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
class ESShapeInstance;
struct Damage { char pad[0xc0]; void sub_462f20(int a, AimObj *o);  };   // the vehicle files' view of Damage (the base of ESDamage; full classes: esDamage.h)
struct ESDamage : Damage {void sub_463b08(bool a, bool b, void *l1, void *l2);  };   // 0x462f20, 0x463b08 (GUESS 0.2)         // +0xc0
typedef ESDamage Obj234;
struct ShapeHdr { char pad[0x14]; ShapeDef *def; };     // +0x14
struct ShapeHdr2 { char pad[4]; struct Part4 *p4; };
struct Part4 { char pad[0x98]; Point3F pos98; };
class Vehicle : public SimMovement
{
public:
   bool   sub_471854(const SimEvent *ev);           // 0x471854 (moved from Tank 2026-11-22: a Vehicle member in retail, TWO-NAMES fix)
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
   char   pad218[0x220 - 0x218];
   union { char zone220[0x14];           // +0x220 (memset by reset)
           struct { char pad220[0xc]; IntPair lastAim; } ctl; };   // tank3: +0x22c (the last quantised aim and turn values sent: a Point2I, GUESS 0.3)
   Obj234 obj234;                        // +0x234 (0xc0 B; tank3: only the two members setVehicleType calls)
   Navigator *nav;                // +0x2f4 (the Navigator object)
   struct RecordHost *recHost;           // +0x2f8 (tank3: the object the recorded-controls functions ask for a stream; GUESS 0.2)
   char   pad2fc[1];
   bool   flag2fd;                       // +0x2fd
   char   pad2fe[0x314 - 0x2fe];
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
   Resource<ShapeHdr> hdr590;            // +0x590 (tank3: was ShapeHdr*; retail: a ResourceObject*, +0x14 is the resource) (GUESS 0.2: what the vehicle was made from; +0x14 -> definition, +0xc0 the node count)
   AimObj *obj594;                       // +0x594 (owned, deleted by the destructor)
   HercImage *image;                     // +0x598
   char   pad59c[0x5b0 - 0x59c];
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
   bool   sub_46cd58(SimQuery *q);       // 0x46cd58 (Vehicle processQuery case 0x495, vehicle_m4b.cpp; the query is passed through)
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


// Tank +0xbbc and +0xbd4 are Tribes Timer objects (0x18 B, #pragma option -a4: bool, int64, double, ulong): constructor 0x55dcb8 (timer.cpp
// Timer::Timer), reset 0x55dcf4, getElapsed 0x55dd14.

struct EmptyMember
{
   float  v;                             // tank3: the time of the last net-state update (read as a float by 0x43579c; the type was int)
   EmptyMember() {}
};

// A thread of the shape instance (what AimObj makes for an animation sequence; GUESS 0.2: +0x18 is the time scale)
struct SeqThread
{
   char   pad00[0x18];
   float  timeScale;                     // +0x18
   void   sub_61d114(int seq, bool a, int b);   // 0x61d114 (GUESS 0.3: start the sequence on the thread)
};
// The recorded values of Tank::readRecordedControls (tank3, GUESS names 0.2): five floats at +0xb38, +0xb3c, +0xb5c, +0xb60, +0xb64
struct TankRecorded
{
   float  time34;                        // +0xb34 (tank4 GUESS 0.2: copied to +0xbf8 by sub_4349a8)
   float  heading, b3c;                  // +0xb38, +0xb3c
   struct { float x, y, z; } pos40;      // +0xb40 (tank4 GUESS 0.3: the recorded position, copied to the transform)
   char   padb4c[0xb5c - 0xb4c];
   float  b5c, b60, b64;                 // +0xb5c.. (the recorded 0x4f4 value, aim angle and turn angle)
};
// The tread/flashlight animation state at +0xc54 (0x24 B, memset by reset; tank3 GUESS names 0.3 from 0x435478)
struct TankTreads
{
   char   haveBoth;                      // +0xc54 (left and right tread sequences exist)
   char   haveAny;                       // +0xc55
   char   padc56[2];
   SeqThread *left, *right, *rear;       // +0xc58, +0xc5c, +0xc60 (threads)
   int    seqLeft, seqLeftRev, seqRight, seqRightRev, seqStand;   // +0xc64, +0xc68, +0xc6c, +0xc70, +0xc74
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
// retail 1.000 (vtable 0x6b90e8, 2026-11-22): the class overrides getClass, read, write, pack and unpack (the functions are in the
// Weapon file, 0x49a00c-0x49a1b4), so the 1999 declaration had DECLARE_PERSISTENT and the four out of line, as ESDestroyEvent.
class WeaponArrayMountEvent : public SimEvent
{
public:
   int   mount;                          // +0x20
   int   weaponType;                     // +0x24
   WeaponArrayMountEvent() { type = 0x44a; flags.set(1); flags.set(8); }
   DECLARE_PERSISTENT(WeaponArrayMountEvent);                             // slot 5 getClass, retail 0x49a00c
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, retail 0x49a014
   Persistent::Base::Error write(StreamIO &sio, int version, int user);   // slot 1, retail 0x49a070
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);     // slot 6, retail 0x49a170
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);   // slot 7, retail 0x49a0d8
};
struct TankEvent24 : public SimEvent
{
   int    a20;
   float  b24;
};

struct TankFrame { int pad0; Point3F a, b, c; void setC(const Point3F &s) { c.x = s.x; c.y = s.y; c.z = s.z; } };   // tank4 GUESS 0.2: what sub_433154 fills (+4, +0x10, +0x1c)
class Tank : public Vehicle
{
public:
   Resource<SimActionMap> sae;           // +0xb30 (the sound/animation events, "Herc.sae" as in Herc; unlocked by the destructor)
   union { char zoneB34[0x34]; TankRecorded rec; };   // +0xb34
   EmptyMember emptyB68;                 // +0xb68 (a member with an empty inline constructor: retail only takes its address, as in Herc)
   // +0xb6c..+0xbbc (reset memsets 0xb68, 0x54 B). tank3, GUESS names 0.3 from 0x43579c: the values last sent (sent*) and the current ones
   int    nb6c;                          // +0xb6c
   int    sentB70, sentB74;              // +0xb70, +0xb74 (last sent curB98, curB9c: the heading and the aim)
   Int3   sentVel;                       // +0xb78 (last sent curVel: the velocity)
   int    sentB84, sentB88;              // +0xb84, +0xb88 (last sent curBac, curBb0)
   int    sentB8c, sentB90;              // +0xb8c, +0xb90 (last sent curBb4, curBb8)
   int    curB94;                        // +0xb94
   int    curB98, curB9c;                // +0xb98, +0xb9c
   Int3   curVel;                        // +0xba0 (the velocity, quantised)
   int    curBac, curBb0, curBb4, curBb8;   // +0xbac..
   Timer  watchA;                     // +0xbbc
   Timer  watchB;                     // +0xbd4
   char   zoneBec[1];                    // +0xbec (reset memsets 0x40 B from here)
   bool   flagBed;                       // +0xbed
   char   zoneBee[0xbf4 - 0xbee];
   float  netTime;                       // +0xbf4 (tank4 GUESS 0.2: the time of the newest net correction)
   float  netBf8;                        // +0xbf8 (tank4 GUESS 0.1: set from rec.time34 by sub_4349a8)
   Point3F netVel;                       // +0xbfc (the corrected linear velocity)
   float  netAngZ;                       // +0xc08 (aVelocity.z)
   float  net4f0, net4f4;                // +0xc0c, +0xc10
   char   netFlag;                       // +0xc14
   char   padc15[0xc1c - 0xc15];
   float  netC1c;                        // +0xc1c (tank4 GUESS 0.1: cleared by sub_4349a8)
   char   padc20[4];
   float  netC24;                        // +0xc24 (tank4 GUESS 0.1)
   char   padc28[0xc2c - 0xc28];
   float  stepDelta;                     // +0xc2c (time since the last step, set by stepGate)
   float  lastStep;                      // +0xc30
   float  prevStep;                      // +0xc34
   char   inStepC38;                     // +0xc38 (set around a stepIfDue in the render query)
   char   padc39[3];
   char   flagC3c;                       // +0xc3c (memset by reset: 0x18 B from here)
   char   padc3d[7];
   float  unkC44;                        // +0xc44 (a float: sub_430f70 compares the turn input with it)
   char   flagC48;                       // +0xc48
   char   padc49[3];
   int    unkC4c;                        // +0xc4c
   float  unkC50;                        // +0xc50
   union { char zoneC54[0x24]; TankTreads treads; };   // +0xc54 .. 0xc78
   SeqThread *unkC78;                  // +0xc78 (the "Seq04_FLASHLIGHT" thread; tank3: was int)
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
   // +0xcb8 .. 0xcf0 (reset clears it as one block: memset(&unkCb8, 0, 0x38); the members are named from setMode and sub_432790)
   float   unkCb8;
   Point3F vCbc;                         // +0xcbc
   Point3F vCc8;                         // +0xcc8 (0, 0, 1 after sub_432790)
   float   padCd4;
   float   unkCd8;                       // +0xcd8 (GUESS 0.3: the time of the last ghost correction)
   float   padCdc;
   float   unkCe0;                       // +0xce0 (-1000 after sub_432790)
   char    padCe4[0xcec - 0xce4];
   char    flagCec;                      // +0xcec (tank4 GUESS 0.2: set while the followed vehicle holds the order)
   char    padCed[0xcf0 - 0xced];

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
   void   sub_434788();                  // 0x434788
   void   sub_434bf0();
   void   sub_4338c8();                  // tank4 (file C head; GUESS names sub_ADDR)
   void   sub_433d9c();
   void   sub_43337c();
   void   sub_435110();
   void   sub_434784();
   void   sub_42e37c();
   void   sub_478eb0();                  // a Vehicle member in retail
   void   sub_478f90();                  // a Vehicle member in retail
   void   sub_432e54(Point3F *pos, char flag);
   void   sub_433154(TankFrame *out);
   void   sub_43329c();
   float  sub_43372c();
   void   sub_4349a8();
   void   sub_432cd8();
   void   sub_430f70();
   float  sub_430eac();                  // 0x430eac (GUESS 0.2: the eased turn when the turn control is released)
   void   sub_431064();                  // 0x431064 (GUESS 0.2: builds the eye transform and normalises it; mode 1: follows the part, else orbitCamera)
   void   sub_431414(ShapeHdr2 *o);      // 0x431414 (GUESS 0.2: sets the image flag at +0x224 when a point is near the eye)
   void   sub_4336e8();
   bool   sub_434434(const SimEvent *ev);
   bool   sub_475b18(const SimEvent *ev);   // a Vehicle member in retail
   bool   sub_432a80(SimQuery *q);
   float  sub_471734();   // a Vehicle member in retail
   void   sub_432790();                  // 0x432790 (GUESS 0.3: sets up the bounding box, flags and mass from the definition)
   void   sub_435478();                  // 0x435478 (tank3 GUESS 0.4: starts the tread and flashlight animation sequences)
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
   // ---- the end of file C (tank_p3*.cpp) ----
   virtual void writePacketControlled(BitStream *stream);   // slot 73, 0x436804
   virtual void readPacketControlled(BitStream *stream);    // slot 74, 0x436914
   virtual void writeRecordedControls();                    // slot 75, 0x436d04
   virtual void readRecordedControls(StreamIO *stream);     // slot 76, 0x436dc4
   virtual void setVehicleType(int id);                     // slot 64, 0x436b10
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, 0x4369f0
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // slot 1, 0x436a84
   DWORD  packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, 0x435b7c
   void   unpackUpdate(Net::GhostManager *gm, BitStream *stream);          // slot 26, 0x435e5c
   virtual bool processArguments(int argc, const char **argv);   // 0x436c48 (a SimObject virtual)
   DECLARE_PERSISTENT(Tank);             // slot 5 getClass 0x4369e8, retail static 0x6b9324 (TaggedClass<Tank>)
   bool   onSimMessageEvent(const SimMessageEvent *ev);  // 0x430318 (processEvent case 0x401)
   bool   onSimActionEvent(const SimActionEvent *ev);    // 0x42ff44 (processEvent case 0x40b)
   bool   onSimRenderQueryImage(SimRenderQueryImage *q); // 0x430330 (processQuery case 0x402)
   bool   onSimCameraQuery(SimCameraQuery *q);           // 0x430730 (processQuery case 0x400)
   bool   onSimObjectTransformQuery(SimQuery *q);        // 0x4308fc (processQuery case 0x401)
   virtual void loadSoundAnimEvents();                   // slot 66, 0x43080c
   // ---- the middle of the Tank sources (tank_p2*.cpp) ----
   virtual void updateAimVector();                       // slot 69, 0x430918
   virtual void setAimFromVector(const Point3F *v);      // slot 70, 0x430940
   virtual Point3F getEyePosition();                     // slot 72, 0x430cc4
   virtual void getEyeTransform(TMat3F *out);            // slot 62, 0x430df4
   virtual void initShapeNodes();                        // slot 60, 0x431480
   virtual void setMode(int newMode);                    // slot 55, 0x432328
   virtual void vfunc58(const Point3F *v);               // slot 58, 0x4324f0
   virtual void vfunc59();                               // slot 59, 0x43296c
   virtual void getMountPosition(int mount, Point3F *out);   // slot 71, 0x432a30
   virtual bool addForce(int ftype, const Point3F &vector, bool ignoreMass = false);   // SimMovement slot 53, 0x432a88
   bool   sub_432a58(SimImageTransformQuery *q);                       // 0x432a58 (nothing calls it: GUESS 0.1)
};
#endif
