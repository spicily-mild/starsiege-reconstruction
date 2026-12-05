// Reconstruction (private header of dustManager*.cpp; nothing else includes it). Not a 1999 header. Every name is a GUESS (0.2-0.4) unless
// noted: no string, script or Tribes class names them (sources.py DustManager: only the console command flushDustManager 0x4be802 and the
// ten retail strings "fx_dust_*.dts"; Tribes and the forks have no such class).
//
// DustManager: retail RTTI 1276 B = 0x4fc, base SimContainer (0x94 B; Footprints/ESBeam have the same base size), vtable 0x6c3aec (44 slots, it
// overrides only ~DustManager, processEvent, processQuery, onAdd, onRemove and slot 5 = getClass). Members, from the ctor 0x45bb1c, onAdd
// 0x45bbc4, emit 0x45bd48, render query 0x45bf88, timer event 0x45c2a0 and the pool functions:
//   0x3c  SimObject::id is set to 0x28e by the ctor (retail: mov [this+0x3c],0x28e): the manager finds the one DustManager by that id
//         (the static 0x45bbb8, called from PlayerManager, ESPluginInstance and two SimGui delegates, does findObject(0x28e)).
//   0x94  ResourceManager *rm   set by onAdd (SimResource::get(manager) inline: findObject(2)->+0x60)
//   0x98  Random rng            0x3fc B, seed 0x8377 (= Tribes Random's default PRIME); emit() takes getFloat(0.75, 0.95) from it
//   0x494 DustPool *pools[15]   one pool per dust kind (low byte of the emit argument); memset to 0 by onAdd, deleted by clearPools 0x45c3d0
//   0x4d0 Resource<TS::Shape> shapes[11]   [1..9] loaded by onAdd from the string table at 0x6c3948 (fx_dust_bl .. fx_dust_dyl); [0], [10] unused
//         (the loop runs 1 .. 9; the type descriptor block of the file holds Resource<TS::Shape>[11], which fixes the count)
// DustPuff (0xa4 B): a flag byte, then the nested fxRenderImage (+4, 0x90 B, retail RTTI 144), then two floats, then the list links.
// DustPool (16 B): free list head/tail and active list head/tail (doubly linked through DustPuff::next/prev).
#ifndef _DUSTMANAGER_H_
#define _DUSTMANAGER_H_
#include <simBase.h>
#include <simEvDcl.h>
#include <simEv.h>
#include <simRenderGrp.h>
#include <simContainer.h>
#include <fxRenderImage.h>
#include <resManager.h>
#include <simResource.h>
#include <ts.h>
#include <m_point.h>
#include <m_mat3.h>
#include <m_random.h>
#include <string.h>
#include "persist.h"

struct DustPuff                               // 0xa4 B (GUESS name 0.3); ctor 0x45c410, dtor 0x45c498
{
   bool active;                               // +0   set by emit, cleared when the animation has run through (updatePuff)
   fxRenderImage image;                       // +4
   float timeLeft;                            // +0x94 life left (emit: random 0.75 .. 0.95)
   float fadeDelay;                           // +0x98 emit stores 0.25; updatePuff counts it down before anything else happens
   DustPuff *next;                            // +0x9c
   DustPuff *prev;                            // +0xa0
   DustPuff();
   ~DustPuff();
};

struct DustPool                               // 16 B (GUESS name 0.3); ctor 0x45c4d8, dtor 0x45c4ec
{
   DustPuff *freeHead;
   DustPuff *freeTail;
   DustPuff *activeHead;
   DustPuff *activeTail;
   DustPool();
   ~DustPool();
};

class DustManager : public SimContainer
{
public:
   typedef SimContainer Parent;
   ResourceManager *rm;                       // +0x94
   Random rng;                                // +0x98
   DustPool *pools[15];                       // +0x494
   Resource<TS::Shape> shapes[11];            // +0x4d0

   DECLARE_PERSISTENT(DustManager);           // slot 5 getClass 0x45c544, t at 0x6c3974 (tag 0x28e)

   DustManager();                             // 0x45bb1c
   ~DustManager();                            // slot 7, 0x45bb70
   static DustManager *get(SimManager *mgr);  // 0x45bbb8 (GUESS 0.4: the callers pass the manager; findObject(0x28e))
   bool onAdd();                              // slot 13, 0x45bbc4
   void onRemove();                           // slot 14, 0x45bc90
   void makePool(int kind);                   // 0x45bca4 (GUESS 0.3: 50 puffs on the free list)
   void emit(const Point3F &pos, int kind, float unused);// 0x45bd48 (GUESS 0.3: takes a puff from the pool of kind & 0xff, shape from the table)
                                              // retail `ret 4`: a 4th stack argument never read (run dust2; the caller ESPluginInstance 0x4a0846 pushes [[obj+0x598]+0x230])
   bool onSimRenderQueryImage(SimRenderQueryImage *q);   // 0x45bf88 (GUESS 0.4)
   bool updatePuff(DustPuff *p, float dt);    // 0x45c1dc (GUESS 0.3; this unused)
   bool onSimTimerEvent(const SimTimerEvent *ev);        // 0x45c2a0 (GUESS 0.4)
   bool processQuery(SimQuery *query);        // slot 9, 0x45c3a8
   bool processEvent(const SimEvent *event);  // slot 8, 0x45c3bc
   void clearPools();                         // 0x45c3d0 (GUESS 0.3)
};
#endif
