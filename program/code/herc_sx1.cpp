// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49be28-0x49c148: onSimRenderQueryImage, processQuery case 0x402).
// No Tank sibling is written (Tank 0x430330 is not in the recon); the shape follows StaticShape::sub_453db8 (staticShape_p2a.cpp: same
// preRenderShadow / sortValue / hazeValue tail). Retail name in the scripting tables is Herc::getCollisionSphere (a table guess); the
// body is a render query. All names GUESSES (0.2-0.3). The image record (HercImage, 0x2e4 B) is a ShadowRenderImage-like object, but
// herc_p.h only has a blob for it, so a local view with the retail offsets is used (REQUEST: herc_p.h gives HercImage these members).
// REQUESTS for herc_p.h: `bool unkCc8;` at +0xcc8 (set around stepIfDue by this query), WeaponArray::updateAll() (0x496168, Weapon.h).
#include "herc_p.h"
#include "simPlanet.h"
#include "baseShadowRenderImage.h"
#include "m_mat3.h"
#include <string.h>

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (a container of the manager by id)
extern bool hercAimMode;       // 0x6c7d70 (= ssAimMode of staticShape_p.h, GUESS 0.2)
extern int  hercGlobA, hercGlobB;   // 0x6c5b08, 0x6c5b0c (GUESS 0.1: two dwords copied into the image)
extern int  hercGlobC;         // 0x6c67a0 (GUESS 0.1)

extern void sub_496168(WeaponArray *w);   // 0x496168 (WeaponArray::updateAll in Weapon.h; REQUEST: herc_p.h/tank_p.h WeaponArray lacks it, 2026-12-04)
struct TwoP3 { Point3F a, b; };
struct Obj60 { char pad[0x60]; int v60; };
struct HercImageV   // the fields of the +0x598 record this query writes, at their retail offsets
{
   char    pad0[4];
   int     itype;               // +4
   float   sortValue;           // +8
   char    padc[4];
   float   hazeValue;           // +0x10
   char    pad14[8];
   int     f1c;                 // +0x1c
   char    pad20[0x58 - 0x20];
   TMat3F  xform;               // +0x58
   char    pad8c[4];
   int     f90;                 // +0x90
   char    f94;                 // +0x94
   char    pad95[0x208 - 0x95];
   Point3F lightDir;            // +0x208
   char    pad214[8];
   SimContainer *root;          // +0x21c
   int     f220;
   char    pad224[4];
   int     f228, f22c;
   char    pad230[4];
   int     f234;                // +0x234
   char    castShadow;          // +0x238
   char    pad239[0x294 - 0x239];
   Obj60  *obj294;
   Point3F f298;                // +0x298
   Point3F f2a4;                // +0x2a4
   Point3F f2b0;                // +0x2b0
   float   f2bc;                // +0x2bc
};
#define IM ((HercImageV *)image)
struct CtxVt { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
               virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
               virtual unsigned v12(); };

bool Herc::onSimRenderQueryImage(SimRenderQueryImage *q)
{
   q->count = 0;
   if (!IM->obj294)
   {
      Obj60 *o = (Obj60 *)manager->findObject((SimObjectId)2);
      IM->obj294 = (Obj60 *)(o ? o->v60 : 0);
   }
   switch (mode)
   {
   case 0:
   {
   *((char *)this + 0xcc8) = 1;   // unkCc8 (REQUEST)
   stepIfDue();
   *((char *)this + 0xcc8) = 0;
   sub_4a3354((ShapeHdr2 *)q->renderContext);
   IM->xform = xform;
   IM->root = findObject(manager, 7, IM->root);
   if (!IM->obj294)
   {
      Obj60 *o = (Obj60 *)manager->findObject((SimObjectId)2);
      IM->obj294 = (Obj60 *)(o ? o->v60 : 0);
   }
   IM->lightDir = SimPlanet::shadowDirection;
   IM->f94 = flag20a;
   IM->f228 = hercGlobA;
   IM->f22c = hercGlobB;
   if (hercAimMode)
   {
      Point3F *mv = (Point3F *)((char *)this + 0x70);   // two Point3F of SimMovement (position?, rotation?; REQUEST: names)
      Point3F *d = &IM->f298;
      d[0] = mv[0];
      d[1] = mv[1];
      IM->f2b0 = def->pos48;
      IM->f2bc = def->unk54;
   }
   sub_496168(weapons);
   SimContainer *cnt = getContainer();
   if (cnt)
      IM->hazeValue = cnt->getHazeValue(*q->renderContext, *(Point3F *)((char *)IM + 0x80));
   q->image[q->count] = (SimRenderImage *)image;
   q->count++;
   weapons->processQuery(q);
   IM->f90 = IM->f234;
   IM->f220 = hercGlobC;
   TSRenderContext *rc = q->renderContext;
   if (flag20a && !IM->castShadow)
      ((BaseShadowRenderImage *)IM)->preRenderShadow(*rc, manager->getCurrentTime());
   TS::Camera *camera = rc->getCamera();
   float nd = camera->getNearDist();
   Point3F pt;
   m_mul(*(Point3F *)((char *)IM + 0x80), camera->getTWC(), &pt);
   IM->sortValue = (pt.y <= nd) ? 0.99f : nd / pt.y;
   bool b = ((*(CtxVt **)rc)->v12() & 1) != 0;
   int t = b || IM->f1c != 0;
   if ((t & (IM->castShadow == 0)) || (IM->castShadow && b))
      IM->itype = 1;
   else
      IM->itype = 0;
   return true;
   }
   case 1:
      return false;
   }
   return false;
}
