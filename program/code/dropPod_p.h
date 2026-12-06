// Reconstruction (private header of recon/program/code/dropPod_x*.cpp, wb_droppod run 2026-12-03). The shared fearPlugin_p.h declares
// DropPod with padding where these parts need named members and the virtuals onAdd/onRemove, and the shared header may not be edited
// in this run: this header re-declares the whole class (RTTI size 0x134, base SimNetObject) and must not be included beside
// fearPlugin_p.h. Layout (retail evidence, drafts wa_droppod_x2..x5): +0x68 startPos, +0x74 dir, +0x80 pos, +0x8c carried-object name,
// +0x90 polled object, +0x94 an embedded fxRenderImage (to +0x124; its members +0x108.. see below), +0x124 arrived, +0x125
// flag, +0x126 flagA (landed), +0x127 flagB (triggered), +0x128 hasEndPos, +0x12c lastTime, +0x130 lastAnimTime. All names GUESSES (0.3).
// HEADER REQUEST (lead): replace the padding in fearPlugin_p.h's DropPod by these members and add onAdd/onRemove/advance.
#ifndef _DROPPOD_P_H_
#define _DROPPOD_P_H_

#include "simNetObject.h"
#include "bitstream.h"
#include "ts_shapeInst.h"
#include "m_point.h"
#include "fxRenderImage.h"

struct DropPodPolled : public SimObject      // the polled SimMovement: +0x94 transform, +0x5d4 state word (retail)
{
   char pad[0x94 - sizeof(SimObject)];
   TMat3F transform;
   char pad2[0x5d4 - 0x94 - sizeof(TMat3F)];
   BitSet32 state;
};

class DropPod : public SimNetObject
{
  public:
   char pad4c[0x68 - sizeof(SimNetObject)];
   Point3F startPos;          // +0x68
   Point3F dir;               // +0x74
   Point3F endPos;            // +0x80
   char *carriedName;         // +0x8c
   DropPodPolled *polledSet;  // +0x90
   fxRenderImage image;       // +0x94 (fxRenderImage is 144 B in retail 1.000: 0x94+0x90 = 0x124; the ctor stores its vtable, 0x4ad994)
                              // image.shape +0x108, image.thread +0x10c, image.translucentShape +0x114, image.nonTranslucentShape +0x118,
                              // image.translucentThread +0x11c, image.nonTranslucentThread +0x120; image.transform.p +0xfc
   bool arrived;              // +0x124
   bool flag125;              // +0x125
   bool flagA;                // +0x126
   bool flagB;                // +0x127
   bool hasEndPos;            // +0x128
   char pad129[0x12c - 0x129];
   float lastTime;            // +0x12c
   float lastAnimTime;        // +0x130
   // run H hb (2026-12-05): the two constructors, declared only (fresh_write 0x4ad994 is the unwritten 768 B). sources.py DropPod: Starsiege-only, no
   // Tribes/fork/June 1999 line. Retail: both are register calls (this in eax, then edx, ecx, one stack word for the second); the vehicle name
   // is the carried object's name (+0x8c); the caller is fearCC/042_dropPod.inc (dropPod(marker|x,y,z|x,y,z,x,y,z,[vehicle]) console command).
   // Argument types follow that caller's stand-ins (const Point3F *, const char *); GUESS (0.3) that they are references in the 1999 file.
   DropPod() {}                                                                      // the default one the persistent create() needs (was implicit)
   DropPod(const Point3F &pos, const char *vehicle);                                // 0x4ad994 (768 B)
   DropPod(const Point3F &start, const Point3F &end, const char *vehicle);          // 0x4adb34
   bool onAdd();                                                         // 0x4add4c (slot 13)
   void onRemove();                                                      // 0x4adf54 (slot 14)
   void onDeleteNotify(SimObject *obj);                                  // 0x4adfbc (slot 18)
   bool processQuery(SimQuery *query);                                   // 0x4ae184 (slot 9)
   bool processEvent(const SimEvent *event);                             // 0x4ae19c (slot 8)
   void advance(bool anim);                                              // 0x4adfd4 (GUESS)
   bool getRenderImage(SimRenderQueryImage *q);                         // 0x4ae2e8 (GUESS 0.3: answers the render query)
   bool onTrigger();                                                     // 0x4ae1b4 (GUESS)
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // 0x4ae77c
   void unpackUpdate(Net::GhostManager *gm, BitStream *stream);              // 0x4ae7c4
   DECLARE_PERSISTENT(DropPod);                                               // getClass 0x4ae774
   void loadShape(int tag, TS::ShapeInstance **shape, TS::ShapeInstance::Thread **thread);   // 0x4ae6d8 (GUESS 0.3)
};

#endif
