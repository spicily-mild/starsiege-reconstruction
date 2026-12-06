// Reconstruction (private copy of projectile_p.h for projectile_w15*.cpp; nothing else includes it). Run projw15 (2026-12-05): the never-written
// Projectile::move 0x449b70, tick 0x44a8c8 and terrainHit 0x44b1fc. projectile_p.h itself may not be edited in a parallel run: this copy adds
// b3a9 (+0x3a9, was pad3a9) and the member terrainHit; the requests are in the report. Everything else is projectile_p.h as it is.
// Reconstruction (private header of projectile.cpp and its parts; nothing else includes it). Not a 1999 header: where the 1999 source
// declared Projectile is unknown. Class name and the base (SimMovement) from retail RTTI (type descriptor 0x44f188: Projectile, 1160 B =
// 0x488, base SimMovement@0, 508 B = 0x1fc; vtable 0x6b9dd8, 62 slots). The AlexHuck fork header (python3 -I scripts/fork_names.py
// Projectile) has a different base (GameBase) and layout; only some of its member names are used here, every name is a GUESS
// (confidence 0.2-0.4). Own members start at 0x1fc; only the members the functions of projectile*.cpp touch are declared, the rest is
// padding at its real offsets (evidence: the offsets used by the retail 1.000 functions 0x4487dc-0x44f2f4, Ghidra export).
#ifndef _PROJECTILE_W15_P_H_
#define _PROJECTILE_W15_P_H_
#include "simBase.h"
#include "simNetObject.h"
#include "simMovement.h"
#include "simGame.h"
#include "m_mat3.h"
#include "m_dot.h"
#include "tVector.h"
#include "netGhostManager.h"
#include "bitStream.h"
#include "fxRenderImage.h"
#include "ts_light.h"
#include <simContainer.h>
#include <simCollision.h>
#include <simTerrain.h>
#include <grdcollision.h>
#include <m_mul.h>
#include <m_point.h>

// The projectile definition read through Projectile::data (+0x20c). Offsets from the retail code, GUESSES 0.3.
class ProjDef
{
public:
   // datplugin 2026-11-29: a constructor (retail 0x4108a0 tests operator new's result before its memset, which Borland emits only for a
   // class with one) and the size 0x164 (the memset and the allocation of 0x4108a0; was 0x144 here).
   ProjDef() {}
   int   id;                 // +0x00 (the lookup 0x4487dc compares it)
   char  pad04[0x4c - 4];
   int   i4c;                // +0x4c (projw15 tick: &data->i4c is the explosion definition handed to explode; GUESS 0.2)
   int   i50;                // +0x50 (-1 in a new definition, 0x4108a0)
   int   i54;                // +0x54 (-1 likewise)
   int   i58;                // +0x58 (-1 likewise)
   float f5c;                // +0x5c (compared with a constant in 0x44a4e8)
   char  pad60[0x64 - 0x60];
   float f64;                // +0x64
   char  pad68[0x78 - 0x68];
   bool  b78;                // +0x78 (projw15 tick 0x44a8c8: advance the shape thread on the client; GUESS 0.2)
   bool  b79;                // +0x79
   bool  b7a;                // +0x7a
   char  pad7b[0x7c - 0x7b];
   bool  b7c;                // +0x7c (tick: the armed shot calls virtual slot 57; GUESS 0.2)
   char  pad7d[0x101 - 0x7d];
   bool  b101;               // +0x101
   char  pad102[0x108 - 0x102];
   bool  b108;               // +0x108
   bool  b109;               // +0x109 (ecmthermal 2026-11-29: the ECM tick 0x40e630 jams only projectiles with this byte set; was ProjDef109, ecmthermal_p.h)
   bool  b10a;               // +0x10a (the thermal diffuser tick 0x40eb40 tests this one instead, retail 0x40ec6b; was ProjDef10a)
   char  pad10b[0x10c - 0x10b];
   float f10c;               // +0x10c (projw15 move 0x449b70: turn rate while b3d4 is clear; GUESS 0.3)
   float f110;               // +0x110 (turn rate while b3d4 is set; GUESS 0.3)
   bool  b114;               // +0x114 (move: keep the nose off the ground normal; GUESS 0.2)
   char  pad115[0x118 - 0x115];
   float f118;               // +0x118
   int   i11c;               // +0x11c (2: the projectile detonates when it ends)
   int   i120;               // +0x120
   float f124;               // +0x124 (tick: > 0 turns on the proximity probe 0x44b750; projectile_ud.h calls it the radius, GUESS 0.3)
   bool  b128;               // +0x128 (154th R41, from 152nd we_proj: picks the second collision mask in onHit 0x44b5b8; guess)
   bool  b129;               // +0x129
   char  pad12a[0x12c - 0x12a];
   float f12c;               // +0x12c
   float f130;               // +0x130
   bool  b134;               // +0x134
   bool  b135;               // +0x135 (tick: detonate instead of delete when the lifetime ends; GUESS 0.3)
   bool  b136;               // +0x136
   bool  b137;               // +0x137
   bool  b138;               // +0x138
   char  pad139[0x13c - 0x139];
   float f13c;               // +0x13c
   float f140;               // +0x140 (damage radius, guess)
   char  pad144[0x164 - 0x144];
};

class ProjDef;
// retail 0x71e58c count, 0x71e598 array (GUESS name)
extern VectorPtr<ProjDef *> projDefs;   // 154th R40 (H-032, 152nd we_proj): VectorPtr; retail loads count 0x71e58c and array 0x71e598 per
                                        // iteration; DatPlugin_p2 0x4188d4 already took its address as VectorPtr<ProjDef *> *

// the event the three handlers 0x44d030-0x44d044 receive (only +0x24 is read; GUESS)
struct ProjEvent { char pad00[0x24]; float arg; };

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
   char   pad220[0x228 - 0x220];
   // Run H ha, request 1: merged from projectile_ve.h (rimg, light) beside the sources of the 161st bf_proj_a; evidence there: the
   // render image's faceDirection at 0x228 and its transform at 0x268, size 0x90 (so the old i29c at +0x29c is rimg.shape);
   // the light at +0x2bc is a TS::Light, 0xec bytes up to b3a8 (type at +0x44 of it, fRange at +0x84). sources.py ProjLight: only
   // projectile_vf.h's stand-in struct, no Tribes/fork/debug-build match, so TS::Light (ve) is kept. Names GUESS 0.3.
   fxRenderImage rimg;           // +0x228 (size 0x90; was pad220 up to 0x29c, i29c = rimg.shape at +0x29c, pad2a0)
   float  timeStamp;             // +0x2b8 (0x449468)
   TS::Light light;              // +0x2bc (0xec bytes; was pad2bc)
   bool   b3a8;                  // +0x3a8
   bool   b3a9;                  // +0x3a9 (projw15: terrainHit 0x44b1fc, "was above the ground"; GUESS 0.3)
   char   pad3aa[0x3ac - 0x3aa];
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
   Point3F p3e0;                 // +0x3e0 (projw15 tick: fade offset; was pad3e0; GUESS 0.2)
   float  f3ec;                  // +0x3ec (tick: time of the last tick)
   SimObject *shooter;           // +0x3f0 (onDeleteNotify compares it)
   bool   b3f4;                  // +0x3f4
   char   pad3f5[3];
   Point3F p3f8;                 // +0x3f8
   int    f404;                  // +0x404 (was pad404; the second argument of kill 0x44998c, a mount index: projectile_rd2.cpp passes it to getMountPosition; name GUESS 0.2, 155th R6)
   bool   b408, b409, b40a, b40b, b40c;   // +0x408
   char   pad40d[0x410 - 0x40d];
   float  f410;                  // +0x410
   bool   b414;                  // +0x414
   char   pad415[0x418 - 0x415];
   float  f418;                  // +0x418
   Point3F p41c;                 // +0x41c (terrain normal, guess)
   bool   b428, b429, b42a;      // +0x428
   char   pad42b[1];
   SimObject *f42c;              // +0x42c (projw15 tick: an object whose +0x604 is compared with the shooter, receives message 0x11; was int; GUESS 0.2)
   float  f430;                  // +0x430 (tick: distance limit, was int)
   Point3F p434;                 // +0x434 (was pad434; kill 0x44998c fills it with the shooter position through query 0x495, projectile_rd2.cpp; name GUESS 0.2, 155th R6)
   bool   b440;                  // +0x440
   char   pad441[0x464 - 0x441];
   Point3F p464;                 // +0x464
   Point3F p470;                 // +0x470 (the shooter's velocity)
   bool   b47c, b47d, b47e, b47f, b480;   // +0x47c
   bool   b481, b482;             // +0x481 (projw15: b481 read by tick; was pad481[2])
   bool   b483, b484, b485;      // +0x483
   char   pad486[2];

   // H-042 (wg_weapon_b): declaration only. Call sites 0x4990a3/0x49913f/0x499184 in 0x498f78: edx = id, ecx = tm, vel then owner pushed
   // left to right (Borland: this in eax, then edx/ecx, the rest on the stack). sources.py: Tribes has Projectile(const Int32 in_datFileId)
   // only (tribes/program/code/projectile.cpp:167), so the four-argument form is Starsiege's; no fork or debug-build match.
   Projectile(int datId, TMat3F *tm, Point3F *vel, int owner);   // 0x448810
   static ProjDef *findDef(int id);   // 0x4487dc
   void   reset();               // 0x448b18
   void   leaveSet();            // 0x44bb58
   bool   isArmed()              // inline copy in 0x449338, 0x449478, 0x44a4e8 and 0x44b9ee (guess: the fuse condition)
   {
      return !data->b129 || (b3c4 && !b3cc && (!data->b137 || b40b));
   }
   void   checkNear(Point3F *target);   // 0x44a630 (guess)

   // The seven new virtuals of Projectile (slots 55-61 after SimMovement's 55; retail 0x448e5c, 0x449468, 0x44a428, 0x449710, 0x449b70,
   // 0x44c83c, 0x44cbd0). They are declared here by placeholder name only so that the virtual calls of the functions below get the right
   // slot; the functions the parts define for 0x449468, 0x449710 and 0x44cbd0 (markTimeStamp, accelerate, expire) are non-virtual twins.
   virtual void vfunc55(int a, int b, int c);
   virtual void vfunc56();
   virtual void vfunc57();
   virtual bool vfunc58(float dt);   // projw15: tick 0x44a8c8 calls slot 58 with the float only (was (int, int, float))
   virtual void move(float dt);                // slot 59, 0x449b70 (guess)
   virtual void spawnExplosion(Point3F *dir, Point3F *pos, int a4, void *def, char arg);   // slot 60, 0x44c83c (guess)
   virtual bool vfunc61();
   bool   advance(float dt);     // 0x4495e0 (guess)
   void   addTime(int a, int b, float t);   // 0x449338 (guess)
   void   setVelocity(Point3F *v);   // 0x448d60 (guess)
   float  perpRatio(Point3F &a, Point3F &b, bool *forward);   // 0x44ee04 (guess)
   DWORD  packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // 0x44ed00 (virtual slot 25)
   void   unpackUpdate(Net::GhostManager *gm, BitStream *stream);   // 0x44ed2c (virtual slot 26)
   void   writeInitialPacket(Net::GhostManager *gm, BitStream *stream);   // 0x44deb0 (fork name)
   void   readInitialPacket(Net::GhostManager *gm, BitStream *stream);   // 0x44e54c (fork name)
   bool   terrainHit(Point3F *from, Point3F *to, CollisionSurface *surf);   // 0x44b1fc (projw15, guess 0.3)
   void   kill(int a, int b);
   void   detonateInfo(SimCollisionInfo *info, bool b);   // 0x44bc58 (projw15, guess 0.2; called by tick with edx = info, cl = 1)
   bool   probeSphere(Point3F *pos);   // 0x44b750 (projectile_ud.h)   // 0x44998c (guess)
   float  probeTerrain(Point3F *normal);   // 0x44a71c (guess; returns the height in st0)
   bool   canExplode(int mask);   // 0x44b9ec (guess; 154th R43: the start is 0x44b9ec `push ebx`, 0x44b9ee was a false start)
   bool   stepGround(Point3F *p);   // 0x4497ec (guess)
   bool   processEvent(const SimEvent *e);   // 0x44cc30 (virtual slot 8; twin J10I44cc30::processEvent)
   void   onRemove();           // 0x44cf60 (virtual slot 14)
   bool   onHit(Point3F *from, Point3F *to, SimCollisionInfo *info);   // 0x44b5b8 (152nd we_proj, guess; was in projectile_q.h)
   void   stopSound();           // 0x448ab0 (guess)
   void   tick(float dt);        // 0x44a8c8 (guess; the float arrives on the stack)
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
   void   bounce(Point3F *n, Point3F *at);   // 0x44ba74 (154th R42: both callers 0x44b345 and 0x44b6b7 pass edx = surface+0x10 and
                                            // ecx = surface+4; the body overwrites ecx at 0x44ba8c, so `at` is unused; name of `at` a guess)
   void   setAim(Point3F *p);    // 0x448ce8
   void   setImpact(int t);    // 0x448d3c
   void   onDeleteNotify(SimObject *obj);  // 0x449968
};
// compile-time size checks (negative-array trick; RTTI 0x488, TS::Light 0xec)
typedef char _chk_Projectile_size[(sizeof(Projectile) == 0x488) ? 1 : -1];
typedef char _chk_Projectile_light[(sizeof(TS::Light) == 0xec) ? 1 : -1];
#endif
