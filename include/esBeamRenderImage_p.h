// Reconstruction (private header of esBeamRenderImage*.cpp; nothing else includes it). Not a 1999 header. Every name is a GUESS (0.2-0.3):
// no string, script or Tribes class names the members (Tribes has no ESBeam; the fork's LaserProjectile::BeamRenderImage is a relative of the
// render image only). What the code shows (retail 1.000, Ghidra + retdis; sources.py ESBeam found nothing but Weapon_p1.cpp's remark).
//
// ESBeam: retail RTTI 1352 B = 0x548, base SimContainer (0x94 B; ctor 0x579cdc sets its members up to 0x90, vtable 0x6c7678 is ESBeam's).
// Own members, from the init function 0x491504 (zeroes them in this order), 0x491660, 0x4929c4/0x492acc/0x492bf4 (node update) and 0x493194-0x4933b0:
//   0x94 dataId, 0x98 data (a record found by id with 0x4487dc: +0xa4 a byte flag, +0xfc a float = the beam's life/duration), 0xa0 Point3F (origin,
//   copied into node +0x14 by 0x492bf4, through the target's transform when the target's netFlags & 0x804200), 0xc4 Point3F (second point),
//   0xdc a SimObject* that onDeleteNotify clears, 0xe8/0xec floats (clamped by data+0xfc), 0xf4/0xf8/0xfc ints (node index, next index, node
//   count: 0x49234c advances 0xf8 modulo 0xfc), 0x104 a 1020-byte object built by 0x645878(seed 0x8377) (RandomGen-like), 0x500.. state,
//   0x510 float lastTime (manager time of the last step), 0x514 BeamNode* nodes (stride 200), 0x51c/0x520 flags, 0x530 SimObject* target
//   (onRemove clears the notify), 0x534 a 16-byte object made by 0x447160(5) (a Vector), 0x544 bool added, 0x545/0x546 bools.
// BeamNode (200 B): only the fields the update functions touch are named; the rest is padding.
// ESBeamRenderImage: retail RTTI 200 B, base SimRenderImage (2 vtable slots: 0x4940f0 and render 0x4909f8).
#ifndef _ESBEAMRENDERIMAGE_P_H_
#define _ESBEAMRENDERIMAGE_P_H_
#include <stddef.h>
#include <simBase.h>
#include <simRenderGrp.h>
#ifndef ESBEAM_RENDER_PART             // render's part (p17) must not pull simAction.h's ".sae" literal into its _DATA (C38; beam6)
#include <simEv.h>
#include <simGame.h>
#include <simContainer.h>
#include <netGhostManager.h>
#include <bitstream.h>
#include <shieldState.h>
#include <simDamageEv.h>
#endif
#include <m_point.h>
#include <m_mat3.h>
#include <m_mul.h>
#include <math.h>
#ifdef ESBEAM_CTOR_PART
#include <tVector.h>
#endif
#ifdef ESBEAM_CTOR_PART
#include <ts_material.h>
#endif
#ifdef ESBEAM_CTOR_PART
#include "randomGen_p.h"
#include <m_random.h>
#endif

struct BeamData                       // the record 0x4487dc finds by id (GUESS 0.2)
{
   char pad0[0x44];
   int expId44, expId48, expId4c;     // +0x44/+0x48/+0x4c: explosion ids (0x492f58 compares its expId with them; GUESS 0.3)
   int snd50, snd54, snd58;           // +0x50/+0x54/+0x58: sound id cached from the explosion record (record +0x10) of expId44/48/4c
   char pad5c[0x60 - 0x5c];
   float f60;                         // +0x60 (beam7: step: the simulation rate, dt * f60 advances the beam clock fec; GUESS 0.2)
   char pad64[0x68 - 0x64];
   float f68;                         // +0x68 (momentum scale - 1, 0x492cf8)
   float f6c;                         // +0x6c (pack: written when duration < f6c)
   char pad70[0x7b - 0x70];
   bool f7b;                          // +0x7b
   char pad7c[0x94 - 0x7c];
   float f94, f98;                    // +0x94/+0x98: damage at age fraction 1 / 0 (0x492cf8)
   float f9c, fa0;                    // +0x9c/+0xa0 (beam5: 0x4916c0 copies f9c into f504 and computes (fa0 - f9c) / f6c; GUESS 0.2)
   bool f_a4;                         // +0xa4
   char map1[0x20];                   // +0xa5 (beam8: query 0x402 copies it into the node material's map file when the colour mode is 0: GUESS 0.3)
   char map2[0x20];                   // +0xc5 (mode 1)
   char pade5[3];
   float fe8, fec, ff0;               // +0xe8/+0xec/+0xf0 (beam8: the three colour components, rounded for GFXPalette::GetNearestColor; GUESS 0.3)
   float ff4, ff8;                    // +0xf4 (copied into every node's +0xc0), +0xf8 (beam5: ceil(ff8 / duration) + 1 nodes; and -ec; GUESS 0.2)
   float duration;                    // +0xfc
   char pad100[0x108 - 0x100];
   bool f108;                         // +0x108 (a second object id is sent)
   char pad109[0x10c - 0x109];
   float f10c;                        // +0x10c (beam5: the second point is placed by the object when < 1.0; GUESS 0.2)
   float f110;                        // +0x110 (> 0: the random seed f100 is sent)
   char pad114[0x128 - 0x114];
   bool b128;                         // +0x128 (beam7: step: picks one of the two collision masks at 0x6b9cb0/b4; GUESS 0.2)
   char pad129[3];
};

#include "posCode_p.h"               // PosCode (0x1c B), shared with the vehicle headers since 2026-11-28

namespace TS { class Camera; }
struct BeamSwitch                     // helper object of 0x491394 (GUESS 0.2: int at +4, float at +8; vtable or base at +0)
{
   int pad0;
   int kind;                          // +4
   float value;                       // +8
   void update(TS::Camera *cam);      // 0x491394 (beam8: the query 0x402 passes the render context's camera in edx; the function ignores it; GUESS 0.3)
};

struct BeamHit                        // what 0x492f58 reads from its second argument (GUESS 0.3)
{
   int pad0;
   Point3F pos;                       // +4
   Point3F axis;                      // +0x10
};

// ESBeamRenderImage (retail RTTI 200 B, base SimRenderImage 0x14 B, vtable 0x6c7664: slot 0 deleting destructor 0x4940f0, slot 1 render 0x4909f8).
// beam4 (2026-11-28): ESBeam's destructor 0x4914ac calls __vector_delete_(nodes, 200, 0, 0x1b, 0x4940f0): the nodes array holds ESBeamRenderImage
// objects (stride 200 = its size, element destructor 0x4940f0 which destroys the TS::Material at +0x74), so the old BeamNode IS this class (typedef
// below). Ctor 0x49411c: RenderItem/SimRenderImage inline constructors (itype 0x100, sort value -1.0), vptr, Material ctor at +0x74.
// Members between 0x14 and 0x74 are the ones the update functions touch (GUESS 0.2 names).
#ifdef ESBEAM_CTOR_PART
class ESBeamRenderImage : public SimRenderImage
{
public:
   Point3F pos;                       // +0x14
   Point3F vel;                       // +0x20
   float i2c;                         // +0x2c (a float since beam7: it is fe4's value) (beam5: 0x491d64's third argument)
   bool b30, b31;                     // +0x30/+0x31 (beam5: cleared on the client)
   char pad32[0x34 - 0x32];
   Point3F v34;                       // +0x34 (beam6: render lerps v34 -> v40 by f4c / f50 for the half width of the two ends; GUESS 0.2)
   Point3F v40;                       // +0x40
   float f4c;                         // +0x4c
   float f50;                         // +0x50
   Point3F prev;                      // +0x54
   Point3F next;                      // +0x60
   int fill6c;                        // +0x6c (beam6: the palette index of setFillColor(fill6c, -1) in render's untextured branch; GUESS 0.2)
   bool b70;                          // +0x70 (beam5: set from ESBeam::f51c)
   char pad71[3];
   TS::Material mat;                  // +0x74 (0x4c B)
   float fc0;                         // +0xc0 (beam5: data->ff4; not touched by the constructor)
   bool bc4, bc5;                     // +0xc4/+0xc5 (beam6: render: alpha-blend flag, and last frame's copy)
   char padc6[2];
   virtual void render(TSRenderContext &rc);   // 0x4909f8 (slot 1)
};
typedef ESBeamRenderImage BeamNode;
#else
struct BeamNode                       // 200 B (stride in 0x4929c4); the plain form every part but p13 uses (the class below pulls the vtable and Material templates into the object)
{
   char pad0[0x14];
   Point3F pos;                       // +0x14
   Point3F vel;                       // +0x20
   char pad2c[0x4c - 0x2c];
   float f4c;                         // +0x4c
   float f50;                         // +0x50
   Point3F prev;                      // +0x54
   Point3F next;                      // +0x60
   char pad6c[200 - 0x6c];
};
#endif

#ifndef ESBEAM_RENDER_PART
// the object a beam hangs on (+0x48 flags word as SimNetObject::netFlags, +0x94 a transform): a SimMovement-like class (GUESS 0.2)
class BeamTarget : public SimContainer
{
public:
   TMat3F tm;                         // +0x94
   const BitSet32 &typeMask() { return type; }   // +0x48 is SimObject::type (protected); netFlags is at +0x4c
};

// what 0x492cf8 reads from the object it hit and from the beam's target (GUESS 0.3: a vehicle-like SimMovement; type bits 2, 0x200, 0x800000)
class BeamVictim : public BeamTarget
{
public:
   char pad_c8[0x360 - 0xc8];
   unsigned char b360;                // +0x360 (read when type & 0x800000)
   char pad361[0x428 - 0x361];
   int i428;                          // +0x428 (read when type & 0x200)
   char pad42c[0xa04 - 0x42c];
   ShieldState shield;                // +0xa04 (getLevelFraction, as ShieldState_p2)
};

// the collision record 0x492cf8 receives (GUESS 0.3, resembles Tribes' SimCollisionInfo: +4 the object hit); a pointer to the hit block of 0x492f58 is at +0x1c
struct BeamCollision
{
   int pad0;
   BeamVictim *obj;                   // +4
   char pad8[0x1c - 8];
   BeamHit *hit;                      // +0x1c (a pointer: 0x492cf8 loads it for 0x492f58; GUESS 0.3, the array of Tribes' surface list)
};

#ifdef ESBEAM_CTOR_PART
extern RandomGen beamRandom;               // 0x720098 (esBeamRenderImage_p14.cpp)
// 0x6458ac is Tribes' Random::setSeed (m_random.h; name table: LS_Exec): rng is a RandomGen (randomGen_p.h, same 0x3fc B), so the call casts it.
struct BeamQuery495 : public SimQuery      // reply of processQuery 0x495 (as AimQuery495 / vehicle_m4.h Query495): the transform at +4, three vectors
{
   TMat3F tm;                         // +4
   Point3F v38, v44;                  // +0x38, +0x44 (not used here; retail frame: 0x50 B between the query and the next local)
   BeamQuery495() { type = 0x495; }
};
#endif

class ESBeam : public SimContainer
{
public:
   typedef SimContainer Parent;
   static Persistent::TaggedClass<ESBeam> t;   // retail 0x6c7588 (the TaggedClass static; getClass 0x493a98 returns it)
   virtual Persistent::AbstractTaggedClass *getClass();   // Persistent::Base slot 5
   virtual float getUpdatePriority(CameraInfo *camInfo, DWORD updateMask, int updateSkips);   // SimNetObject slot 23, 0x493fe8
   int dataId;                        // +0x94
   BeamData *data;                    // +0x98
   int f9c;                           // +0x9c
   Point3F origin;                    // +0xa0
   Point3F pac;                       // +0xac (retail zeroes the 12-byte groups at 0xa0, 0xac, 0xb8, 0xc4, 0xd0 like Point3F::set(0,0,0))
   Point3F pb8;                       // +0xb8
   Point3F second;                    // +0xc4
   Point3F pd0;                       // +0xd0
   SimNetObject *notifyObj;             // +0xdc
   bool fe0;                          // +0xe0
   char pade1[3];
   float fe4;                         // +0xe4 (beam7: a float: step adds the duration to it and passes it to sub_491d64; was int)
   float fe8;                         // +0xe8
   float fec;                         // +0xec
   float ff0;                         // +0xf0 (a float: 0x492cf8 computes fabs(data->f6c - ff0); resetState only zeroes it)
   int curNode;                       // +0xf4
   int nextNode;                      // +0xf8
   int nodeCount;                     // +0xfc
   int f100;                          // +0x100
#ifdef ESBEAM_CTOR_PART
   RandomGen rng;                     // +0x104 (0x645878 object, 0x3fc B)
#else
   char rng[0x3fc];                   // same bytes for the other parts: naming Vector<int>/RandomGen members instantiates templates and moves the emission of p1-p12 (p6 grew 6 B -> 760 B)
#endif
   float f500;                        // +0x500 (beam5: float, (data->fa0 - data->f9c) / data->f6c)
   float f504;                          // +0x504
   bool f508;                         // +0x508
   char pad509;
   bool f50a;                         // +0x50a
   char pad50b;
   float f50c;                        // +0x50c
   float lastTime;                    // +0x510
   BeamNode *nodes;                   // +0x514
   int f518;                          // +0x518
   bool f51c;                         // +0x51c
   char pad51d[3];
   int f520;                          // +0x520
   float f524;                        // +0x524
   bool f528;                         // +0x528
   char pad529[3];
   int f52c;                          // +0x52c (beam8: 0 or 1 from f528; stored into every node's +4 (SimRenderImage::itype))
   BeamVictim *target;                // +0x530
#ifdef ESBEAM_CTOR_PART
   Vector<unsigned int> vec;          // +0x534: ctor(short 5); the ctors call 0x447160, the dtor 0x447130 = the Vector<unsigned int> copies (tools/communal_pins.txt), so the element mangles as unsigned int (UInt32 is unsigned long here: tul); was Vector<int> (2026-11-28 lead)
#else
   char vec[0x10];                    // +0x534 (see rng)
#endif
   bool added;                        // +0x544
   bool f545;                         // +0x545
   bool f546;                         // +0x546
   char pad547;

#ifdef ESBEAM_CTOR_PART
   ESBeam();                          // 0x491470
   ESBeam(int id, int owner, Point3F *vOrigin, Point3F *vPb8, Point3F *vPac, SimObject *tgt);   // 0x4913a8 (GUESS 0.2 for the roles)
   // Declared only where the destructor is defined (p13): declaring it makes it the class's first non-inline virtual and moves the vtable/type
   // descriptor emission into every other part (esBeamRenderImage_p6 grew from 6 B to 760 B of text).
   ~ESBeam();                         // 0x4914ac
#endif
   void resetState();                 // 0x491504
   void pickMode();                   // 0x491660
   void sub_4916c0();                 // 0x4916c0 (1700 B)
   void sub_491d64(Point3F *a, Point3F *b, float c);   // 0x491d64 (1512 B; this in eax, a in edx, b in ecx, c on the stack; GUESS 0.2)
   void sub_492cf8(BeamCollision *ev);   // 0x492cf8
   void sub_492f58(BeamHit *hit, int expId, int arg, bool debris);   // 0x492f58
   void advanceNode();                // 0x49234c
   void step(float dt);               // 0x492364 (1632 B, beam7 p18)
   void stepA();                      // 0x4929c4
   void stepB();                      // 0x492acc
   void setupNode();                  // 0x492bf4
   void sub_49324c();                 // 0x49324c
   bool onMessageEvent(const SimMessageEvent *ev);   // 0x49328c
   bool onTimeEvent(const SimEvent *ev);             // 0x493360
   bool sub_4933c8(SimRenderQueryImage *q);      // 0x4933c8 (1744 B, not written)
   DWORD packUpdate(Net::GhostManager *gm, DWORD updateMask, BitStream *stream);   // 0x493aa0 (slot 25)
   void unpackUpdate(Net::GhostManager *gm, BitStream *stream);                    // 0x493d28 (slot 26)
   bool onAdd();                      // 0x493194
   void onRemove();                   // 0x4931d0
   void onDeleteNotify(SimObject *obj);   // 0x493200
   bool processEvent(const SimEvent *ev); // 0x493170
   bool processQuery(SimQuery *q);    // 0x4933b0
};
typedef char esbeam_chk1[(offsetof(ESBeam, dataId) == 0x94) ? 1 : -1];
typedef char esbeam_chk2[(offsetof(ESBeam, f500) == 0x500) ? 1 : -1];
typedef char esbeam_chk3[(offsetof(ESBeam, target) == 0x530) ? 1 : -1];
typedef char esbeam_chk4[(sizeof(ESBeam) == 0x548) ? 1 : -1];
typedef char esbeam_chk5[(sizeof(BeamNode) == 200) ? 1 : -1];
#endif   // ESBEAM_RENDER_PART
#endif
