// 160th: copy of projectile_zb.h plus DECLARE_PERSISTENT (retail slot 5 0x44dc14 returns a static at 0x6b9cd4 whose ctor/dtor are 0x44f0ec/0x44f140).
// Reconstruction (private header of projectile.cpp and its parts; nothing else includes it). Not a 1999 header: where the 1999 source
// declared Projectile is unknown. Class name and the base (SimMovement) from retail RTTI (type descriptor 0x44f188: Projectile, 1160 B =
// 0x488, base SimMovement@0, 508 B = 0x1fc; vtable 0x6b9dd8, 62 slots). The AlexHuck fork header (python3 -I scripts/fork_names.py
// Projectile) has a different base (GameBase) and layout; only some of its member names are used here, every name is a GUESS
// (confidence 0.2-0.4). Own members start at 0x1fc; only the members the functions of projectile*.cpp touch are declared, the rest is
// padding at its real offsets (evidence: the offsets used by the retail 1.000 functions 0x4487dc-0x44f2f4, Ghidra export).
#ifndef _PROJECTILE_W17_P_H_
#define _PROJECTILE_W17_P_H_
#include "simBase.h"
#include "simNetObject.h"
#include "simMovement.h"
#include "simGame.h"
#include "m_mat3.h"
#include "m_dot.h"
#include "tVector.h"
#include "netGhostManager.h"
#include "bitStream.h"
#include <simDamageEv.h>
#include <simEv.h>
#include "vehicle_p.h"
#include "fxRenderImage.h"
#include "simResource.h"

// The projectile definition read through Projectile::data (+0x20c). Offsets from the retail code, GUESSES 0.3.
class ProjDef
{
public:
   // datplugin 2026-11-29: a constructor (retail 0x4108a0 tests operator new's result before its memset, which Borland emits only for a
   // class with one) and the size 0x164 (the memset and the allocation of 0x4108a0; was 0x144 here).
   ProjDef() {}
   int   id;                 // +0x00 (the lookup 0x4487dc compares it)
   char  tagA[0x20];         // +0x04 (vf: shape file name, loadShape's tag; GUESS 0.3)
   char  tagB[0x20];         // +0x24 (the translucent one)
   char  pad44[0x50 - 0x44];
   int   i50;                // +0x50 (-1 in a new definition, 0x4108a0)
   int   i54;                // +0x54 (-1 likewise)
   int   i58;                // +0x58 (-1 likewise)
   float f5c;                // +0x5c (compared with a constant in 0x44a4e8)
   char  pad60[0x64 - 0x60];
   float f64;                // +0x64
   char  pad68[0x78 - 0x68];
   bool  b78;                // +0x78 (loadShape 0x44db44: a client creates the animation thread for it; wd_proj_b)
   bool  b79;                // +0x79
   bool  b7a;                // +0x7a
   bool  b7b;                // +0x7b
   bool  b7c;                // +0x7c (onAdd 0x44cc60, ue2: a client-side object other than the server's)
   char  pad7d[0x80 - 0x7d];
   float f80;                // +0x80 (onAdd: > 0 puts the projectile in set 0xe)
   char  pad84[0x101 - 0x84];
   bool  b101;               // +0x101
   char  pad102[0x108 - 0x102];
   bool  b108;               // +0x108
   bool  b109;               // +0x109 (ecmthermal 2026-11-29: the ECM tick 0x40e630 jams only projectiles with this byte set; was ProjDef109, ecmthermal_p.h)
   bool  b10a;               // +0x10a (the thermal diffuser tick 0x40eb40 tests this one instead, retail 0x40ec6b; was ProjDef10a)
   char  pad10b[0x118 - 0x10b];
   float f118;               // +0x118
   int   i11c;               // +0x11c (2: the projectile detonates when it ends)
   char  pad120[8];
   bool  b128;               // +0x128 (onAdd: sets type bit 0x1000000; we_proj request)

   bool  b129;               // +0x129
   char  pad12a[0x12c - 0x12a];
   float f12c;               // +0x12c
   float f130;               // +0x130
   bool  b134;               // +0x134
   char  pad135[0x136 - 0x135];
   bool  b136;               // +0x136
   bool  b137;               // +0x137
   bool  b138;               // +0x138
   char  pad139[0x13c - 0x139];
   float f13c;               // +0x13c
   float f140;               // +0x140 (damage radius, guess)
   char  pad144[0x164 - 0x144];
};

// the projectile's light (vf: b4 and pos are what 0x44d844 writes: retail +0x2c0 and +0x360; GUESS 0.2)
struct ProjLight
{
   char pad0[4];
   bool b4;
   char pad5[0xa4 - 5];
   Point3F pos;
   char padb0[0xec - 0xb0];
   void setPosition(const Point3F &p) { pos = p; b4 = false; }
};

class ProjDef;
// retail 0x71e58c count, 0x71e598 array (GUESS name)
extern Vector<ProjDef *> projDefs;

// the event the three handlers 0x44d030-0x44d044 receive (only +0x24 is read; GUESS)
struct ProjEvent { char pad00[0x24]; float arg; };

// the shooter looked up by id (GUESS 0.3: type bits 0x200 -> int at +0x428, 0x800000 -> byte at +0x360, as ESBeam's BeamVictim)
class ProjShooter : public SimObject
{
public:
   char pad_a[0x360 - sizeof(SimObject)];
   unsigned char b360;
   char pad361[0x428 - 0x361];
   int i428;
   BitSet32 flags() { return type; }
};
// w17: the owner as 0x44e54c reads it from the ghost (retail +0xbc a Point3F, +0x314 an int; GUESSES 0.2; the +0x428 of ProjShooter above is
// what the writer 0x44deb0 reads, the reader uses +0x314: the two offsets are kept apart on purpose)
class ProjOwnerR   // a view of the ghost's object (SimObject id at +0x3c, type mask at +0x48), not derived: the reader takes &type into a local
{
public:
   char padA[0x3c];
   int id;
   char padB[0x48 - 0x40];
   unsigned int tm;
   char padC[0xbc - 0x4c];
   Point3F v0bc;
   char padD[0x314 - 0xc8];
   int i314;
};
class Vehicle;
struct ProjScoreArg { Vehicle *obj; Point3F pos; Point3F v10; float f1c; };   // GUESS 0.2: what 0x44eee0 reads (+0 object, +4 position, +0x10 vector, +0x1c float)
struct ProjHit { int pad0; SimObject *obj; };   // collision record (+4 the object hit)

class Projectile : public SimMovement
{
public:
   bool   b1fc;                  // +0x1fc
   char   pad1fd[3];
   int    i200, i204;            // +0x200
   int    datId;                 // +0x208
   ProjDef *data;                // +0x20c
   Point3F aim;                  // +0x210
   int    shooterId;             // +0x21c
   Resource<TS::Shape> res220, res224;   // +0x220 (vf: the shape resources 0x44d844 passes to loadShape; GUESS 0.3)
   fxRenderImage image;          // +0x228 (vf: the render image; its transform is +0x268, the thread/shape members +0x29c-0x2b4, as the loadShape calls use them; size 0x90)
   float  timeStamp;             // +0x2b8 (0x449468)
   ProjLight light;              // +0x2bc (vf: the light the 0x403 query answers with; a TS::Light in Tribes, size 0xec up to b3a8; GUESS 0.2)
   bool   b3a8;                  // +0x3a8
   char   pad3a9[0x3ac - 0x3a9];
   Point3F p3ac;                 // +0x3ac (accumulated thrust, guess)
   float  f3b8, f3bc;            // +0x3b8
   float  f3c0;                  // +0x3c0
   bool   b3c4;                  // +0x3c4
   char   pad3c5[3];
   float  f3c8;                  // +0x3c8
   bool   b3cc;                  // +0x3cc
   char   pad3cd[3];
   float  f3d0;                  // +0x3d0
   bool   b3d4, b3d5;            // +0x3d4
   char   pad3d6[2];
   float  f3d8, f3dc;            // +0x3d8
   Point3F p3e0; float f3ec;   // +0x3e0 (w17: the lead vector read by 0x44e54c, 9-bit normal times 13-bit length; was pad3e0[0xc], GUESS 0.2) and +0x3ec (vf: the time stamp 0x44d050 subtracts from the current time; GUESS 0.2)
   SimObject *shooter;           // +0x3f0 (onDeleteNotify compares it)
   bool   b3f4;                  // +0x3f4
   char   pad3f5[3];
   Point3F p3f8;                 // +0x3f8
   int    i404;                  // +0x404 (vf: written with 3 bits by 0x44deb0; GUESS 0.2)
   bool   b408, b409, b40a, b40b, b40c;   // +0x408
   char   pad40d[0x410 - 0x40d];
   float  f410;                  // +0x410
   bool   b414;                  // +0x414
   char   pad415[0x418 - 0x415];
   float  f418;                  // +0x418
   Point3F p41c;                 // +0x41c (terrain normal, guess)
   bool   b428, b429, b42a;      // +0x428
   char   pad42b[1];
   Vehicle *v42c;                // +0x42c (onAdd: the vehicle told about artillery, 0x4798f4)
   float  f430;                  // +0x430 (onAdd: 0.1 * distance to the shooter)
   char   pad434[0x440 - 0x434];
   bool   b440;                  // +0x440
   // retail 0x44dc1c/0x44dd5c (wd_proj_b): the persist state, GUESSES 0.3
   bool   b441;                  // +0x441
   char   pad442[2];
   int    i444;                  // +0x444 (shape/data id, -1 unset; wire 8 bits of i444 - 0x55c1c)
   int    i448;                  // +0x448 (owner connection id, 0 none)
   Point3F p44c;                 // +0x44c (position sent through PosCode)
   Point3F p458;                 // +0x458 (normal vector, 3+3 bits)
   Point3F p464;                 // +0x464
   Point3F p470;                 // +0x470 (the shooter's velocity)
   bool   b47c, b47d, b47e, b47f, b480;   // +0x47c
   bool   b481, b482;
   bool   b483, b484, b485;      // +0x483
   char   pad486[2];

   static ProjDef *findDef(int id);   // 0x4487dc
   void   reset();               // 0x448b18
   void   leaveSet();            // 0x44bb58
   bool   isArmed()              // inline copy in 0x449338, 0x449478, 0x44a4e8 and 0x44b9ee (guess: the fuse condition)
   {
      return !data->b129 || (b3c4 && !b3cc && (!data->b137 || b40b));
   }
   void   checkNear(Point3F *target);   // 0x44a630 (guess)
   bool   accelerate(int a, int b, float dt);   // 0x449710 (virtual slot 58, guess)
   // The seven new virtuals of Projectile (slots 55-61 after SimMovement's 55; retail 0x448e5c, 0x449468, 0x44a428, 0x449710, 0x449b70,
   // 0x44c83c, 0x44cbd0). They are declared here by placeholder name only so that the virtual calls of the functions below get the right
   // slot; the functions the parts define for 0x449468, 0x449710 and 0x44cbd0 (markTimeStamp, accelerate, expire) are non-virtual twins.
   virtual void vfunc55();   // 0xdc (ue2: called without arguments)
   virtual void vfunc56();   // 0xe0
   virtual void vfunc57();
   virtual bool vfunc58(int a, int b, float dt);
   virtual void move(float dt);                // slot 59, 0x449b70 (guess)
   virtual void spawnExplosion(Point3F *dir, Point3F *pos, int a4, int *def, char arg);   // slot 60, 0x44c83c (guess)
   virtual bool vfunc61();
   bool   advance(float dt);     // 0x4495e0 (guess)
   void   addTime(int a, int b, float t);   // 0x449338 (guess)
   void   setVelocity(Point3F *v);   // 0x448d60 (guess)
   float  perpRatio(Point3F &a, Point3F &b, bool *forward);   // 0x44ee04 (guess)
   DWORD  packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // 0x44ed00 (virtual slot 25)
   void   unpackUpdate(Net::GhostManager *gm, BitStream *stream);   // 0x44ed2c (virtual slot 26)
   void   writeInitialPacket(Net::GhostManager *gm, BitStream *stream);   // 0x44deb0 (fork name)
   void   readInitialPacket(Net::GhostManager *gm, BitStream *stream);   // 0x44e54c (fork name)
   void   kill(int a, int b);   // 0x44998c (guess)
   float  probeTerrain(Point3F *normal);   // 0x44a71c (guess; returns the height in st0)
   bool   canExplode(int mask);   // 0x44b9ee (guess)
   bool   stepGround(float *p);   // 0x4497ec (guess)
   bool   processEvent(const SimEvent *e);   // 0x44cc30 (virtual slot 8; twin J10I44cc30::processEvent)
   void   onRemove();           // 0x44cf60 (virtual slot 14)
   void   stopSound();           // 0x448ab0 (guess)
   void   tick(float dt);        // 0x44a8c8 (guess; the float arrives on the stack)
   void   loadShape(const char *tag, TS::ShapeInstance **shape, TS::ShapeInstance::Thread **thread, Resource<TS::Shape> *res);   // 0x44db44 (GUESS 0.2)
   void   writeMoveState(Net::GhostManager *gm, BitStream *stream);   // 0x44dc1c (GUESS 0.2)
   void   readMoveState(Net::GhostManager *gm, BitStream *stream);   // 0x44dd5c (GUESS 0.2)
   bool   onKillEvent();                      // 0x44d030 (guess)
   bool   onDetonateEvent();                  // 0x44d038 (guess)
   bool   onTickEvent(ProjEvent *ev);         // 0x44d044 (guess)
   void   detonate(int arg);     // 0x44bc0c
   void   explode(Point3F *dir, Point3F *pos, void *def, int a4, char arg);
   void   applyDamage(Point3F *pos);   // 0x44bd3c (guess)
   void   scheduleRemoval();   // 0x44cfa8 (guess)   // 0x44bb70 (guess)

   bool   expire();              // 0x44cbd0 (virtual slot 61, guess)
   bool   arm();                 // 0x44a4e8 (guess)
   bool   update(float *t);      // 0x449478 (guess)
   void   markTimeStamp();       // 0x449468
   void   armFuse();             // 0x44a5b4
   void   startFade();           // 0x44a5d0
   bool   isShort(Point3F *v);   // 0x44a6f0
   void   bounce(Point3F *n);    // 0x44ba74
   void   setAim(Point3F *p);    // 0x448ce8
   void   setImpact(int t);    // 0x448d3c
   void   onDeleteNotify(SimObject *obj);  // 0x449968
   float  scoreTarget(struct ProjScoreArg *a, int unused);   // 0x44eee0 (GUESS 0.2)
   void   hitTarget(struct ProjHit *info);   // 0x44c5e4 (wb_projectile2 GUESS)
   bool   onAdd();               // 0x44cc60 (virtual slot 13)
   bool   processQuery(SimQuery *q);   // 0x44d050 (virtual slot 9)
   bool   onSimRenderQueryImage(SimRenderQueryImage *q);   // 0x44d844 (GUESS name 0.4, Tribes onSimRenderQueryImage)
   bool   onSimCollisionImageQuery(SimCollisionImageQuery *q);   // 0x44db14 (GUESS name 0.4)
   DECLARE_PERSISTENT(Projectile);   // GUESS (0.5): slot 5 returns the static tag object 0x6b9cd4, see projectile_ue1.cpp
};
#endif
