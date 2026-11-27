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
#include <simEv.h>
#include <simGame.h>
#include <simContainer.h>
#include <simRenderGrp.h>
#include <m_point.h>
#include <m_mat3.h>
#include <m_mul.h>

struct BeamData                       // the record 0x4487dc finds by id (GUESS 0.2)
{
   char pad0[0xa4];
   bool f_a4;                         // +0xa4
   char pada5[0xfc - 0xa5];
   float duration;                    // +0xfc
   char pad100[4];
};

struct BeamNode                       // 200 B (stride in 0x4929c4)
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

// the object a beam hangs on (+0x48 flags word as SimNetObject::netFlags, +0x94 a transform): a SimMovement-like class (GUESS 0.2)
class BeamTarget : public SimContainer
{
public:
   TMat3F tm;                         // +0x94
   const BitSet32 &typeMask() { return type; }   // +0x48 is SimObject::type (protected); netFlags is at +0x4c
};

class ESBeam : public SimContainer
{
public:
   typedef SimContainer Parent;
   int dataId;                        // +0x94
   BeamData *data;                    // +0x98
   int f9c;                           // +0x9c
   Point3F origin;                    // +0xa0
   Point3F pac;                       // +0xac (retail zeroes the 12-byte groups at 0xa0, 0xac, 0xb8, 0xc4, 0xd0 like Point3F::set(0,0,0))
   Point3F pb8;                       // +0xb8
   Point3F second;                    // +0xc4
   Point3F pd0;                       // +0xd0
   SimObject *notifyObj;              // +0xdc
   bool fe0;                          // +0xe0
   char pade1[3];
   int fe4;                           // +0xe4
   float fe8;                         // +0xe8
   float fec;                         // +0xec
   int ff0;                           // +0xf0
   int curNode;                       // +0xf4
   int nextNode;                      // +0xf8
   int nodeCount;                     // +0xfc
   int f100;                          // +0x100
   char rng[0x500 - 0x104];           // +0x104 (0x645878 object)
   int f500;                          // +0x500
   int f504;                          // +0x504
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
   char pad529[7];
   BeamTarget *target;                // +0x530
   char vec[0x544 - 0x534];           // +0x534 (0x447160 object)
   bool added;                        // +0x544
   bool f545;                         // +0x545
   bool f546;                         // +0x546
   char pad547;

   void resetState();                 // 0x491504
   void pickMode();                   // 0x491660
   void sub_4916c0();
   void step(float dt);               // 0x492364 (1632 B, not written)
   void stepA();                      // 0x4929c4
   void stepB();                      // 0x492acc
   void setupNode();                  // 0x492bf4
   void sub_49324c();                 // 0x49324c
   bool onMessageEvent(const SimMessageEvent *ev);   // 0x49328c
   bool onTimeEvent(const SimEvent *ev);             // 0x493360
   bool sub_4933c8(SimQuery *q);      // 0x4933c8 (1744 B, not written)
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
#endif
