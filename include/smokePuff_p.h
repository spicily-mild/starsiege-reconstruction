// Reconstruction (private header of smokePuff.cpp and its parts; nothing else includes it). Not a 1999 header. All own names are GUESSES
// (0.3-0.5) except where noted. Retail 1.000 RTTI: SmokePuff 692 B = 0x2b4, base SimMovement@0 (0x1fc B), vtable 0x6b9ef4 (55 slots, it
// overrides ~SmokePuff, processEvent, processQuery, onAdd, buildContainerBox), type descriptor 0x44f9b4. Starsiege-only (first seen in build 0.147).
// Intent and member names: Tribes SimSmoke (tribes/darkstar/SimObjects/Code/simSmoke.cpp): getShape (0x44f5c8), the render query
// (0x44f7fc, strings tags 0x55c47 / 0x55c51 = shape / translucent shape) and onAdd (random axis spin, container add) correspond line by line.
// Members, from the retail functions 0x44f340-0x44f9a4:
//   0x1fc Point3F pos        ctor argument 1 (onAdd makes the start matrix from it)
//   0x208 Point3F vel        ctor argument 2 (onAdd: setLinearVelocity)
//   0x214 Resource<TS::Shape> hShape   (dtor unlocks it; getShape 0x44f5c8 replaces it)
//   0x218 float startTime    onAdd = manager time; processEvent deletes the object after one second (const 0x6b9ed0 = 1.0)
//   0x21c float lastTime     the tick 0x44f498 advances by (now - lastTime)
//   0x220 fxRenderImage image (0x90 B, vtable chain 0x6b5530/0x6b944c/0x6b9dc4 stored by the ctor); the dtor deletes image.translucentShape (+0x2a0)
//         and image.nonTranslucentShape (+0x2a4), the way SimSmoke::onRemove does
//   0x2b0 bool renderedYet
#ifndef _SMOKEPUFF_P_H_
#define _SMOKEPUFF_P_H_
#include "simBase.h"
#include "simNetObject.h"
#include "simMovement.h"
#include "simRenderGrp.h"
#include "simResource.h"
#include "fxRenderImage.h"
#include "m_random.h"

class SmokePuff : public SimMovement
{
   typedef SimMovement Parent;
public:
   Point3F pos;                      // +0x1fc
   Point3F vel;                      // +0x208
   Resource<TS::Shape> hShape;       // +0x214
   float startTime;                  // +0x218
   float lastTime;                   // +0x21c
   fxRenderImage image;              // +0x220
   bool renderedYet;                 // +0x2b0

   SmokePuff(const Point3F &_pos, const Point3F &_vel);     // 0x44f340
   ~SmokePuff();                                            // slot 7, 0x44f41c
   void tick();                                             // 0x44f498 (GUESS 0.3)
   void buildContainerBox(const TMat3F &mat, Box3F *box);   // slot 49, 0x44f530
   void getShape(int shapeTag, TSShapeInstance **ppShape, TSShapeInstance::Thread **ppThread);   // 0x44f5c8 (SimSmoke::getShape)
   bool onAdd();                                            // slot 13, 0x44f6a0
   bool onRenderQuery(SimRenderQueryImage *q);              // 0x44f7fc (SimSmoke::processQuery's render branch)
   static void preLoad(SimPreLoadManager *pm);              // 0x44f910 (GUESS 0.3)
   bool processEvent(const SimEvent *event);                // slot 8, 0x44f940
   bool processQuery(SimQuery *query);                      // slot 9, 0x44f98c
};
#endif
