// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x4386e4-0x438d0c: onSimRenderQueryImage, processQuery case 0x402; 1576 B).
// Copy of the Tank twin tank_ua1.cpp (0x430330) plus the pod loop (up to numPods pod shape instances, one of two shapes by the viewer flag). Names GUESSES (0.2).
#include "code/flyer_vg.h"
#include "simPlanet.h"
#include "baseShadowRenderImage.h"
#include "m_mat3.h"
#include <string.h>

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (a container of the manager by id)
extern bool hercAimMode;       // 0x6c7d70 (GUESS 0.2)
extern int  hercGlobA, hercGlobB;   // 0x6c5b08, 0x6c5b0c (GUESS 0.1)
extern int  hercGlobC;         // 0x6c67a0 (GUESS 0.1)
// was extern void sub_496168(WeaponArray *w);   // 0x496168 (stand-in for WeaponArray::updateAll, 2026-12-04)
inline ResourceManager *getResourceManager(SimManager *m)   // the inline helper of tank_p3d.cpp / SaveGame.cpp (retail copies the manager pointer)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}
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
   bool castShadow;          // +0x238
   char    pad239[0x294 - 0x239];
   ResourceManager *obj294;
   Point3F f298;                // +0x298
   Point3F f2a4;                // +0x2a4
   Point3F f2b0;                // +0x2b0
   float   f2bc;                // +0x2bc
};
#define IM ((HercImageV *)image)
struct CtxVt { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
               virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
               virtual unsigned v12(); };

struct FlyerViewRef;
// the definition seen through its two shape names (+0x188, +0x1a8, 0x20 B each) and the pod count (+0x1c8) (as flyer_rb8.cpp)
struct FlyerDefV { char pad[0x188]; char shape188[0x20]; char shape1a8[0x20]; int numPods; };

bool Flyer::onSimRenderQueryImage(SimRenderQueryImage *q)
{
   if (!IM->obj294)
   {
      IM->obj294 = getResourceManager(manager);
   }
   switch (mode)
   {
   case 0:
   {
   inStepC88 = 1;
   stepIfDue();
   inStepC88 = 0;
   sub_439854((FlyerViewRef *)q->renderContext);
   obj594->animateRoot();
   obj594->updateDetail();
   IM->xform = xform;
   IM->root = findObject(manager, 7, IM->root);
   if (!IM->obj294)
   {
      IM->obj294 = getResourceManager(manager);
   }
   IM->lightDir = SimPlanet::shadowDirection;
   IM->f94 = 0;
   IM->f228 = hercGlobA;
   IM->f22c = hercGlobB;
   weapons->updateAll();
   SimContainer *cnt = getContainer();
   if (cnt)
      IM->hazeValue = cnt->getHazeValue(*q->renderContext, *(Point3F *)((char *)IM + 0x80));
   q->count = 1;
   q->image[0] = (SimRenderImage *)image;
   weapons->processQuery(q);
   IM->f90 = IM->f234;
   IM->f220 = hercGlobC;
   TSRenderContext *rc = q->renderContext;
   if (flag20a && !IM->castShadow)
      ((BaseShadowRenderImage *)IM)->preRenderShadow(*rc, manager->getCurrentTime());
   float nd = rc->getCamera()->getNearDist();
   Point3F pt;
   const Point3F *pa = (Point3F *)((char *)IM + 0x80);
   const TMat3F *tm = &rc->getCamera()->getTWC();
   m_mul(*pa, *tm, &pt);
   IM->sortValue = (pt.y <= nd) ? 0.99f : nd / pt.y;
   bool b = ((*(CtxVt **)rc)->v12() & 1) != 0;
   if ((((char)(b || IM->f1c != 0)) & (char)!IM->castShadow) || (IM->castShadow && b))
      IM->itype = 1;
   else
      IM->itype = 0;
   if (flagD68 && !(flags5d8.test(1) && controlled))
   {
      for (int i = 0; i < ((FlyerDefV *)def)->numPods; i++)
      {
         if (b)
         {
            if (!podInstA[i])
            {
               ResourceManager *rm = getResourceManager(manager);
               if (i == 0)
                  podShapeA = rm->load(((FlyerDefV *)def)->shape188, true);
               podInstA[i] = new TS::ShapeInstance(podShapeA, *rm);
               podThr[4 + i] = podInstA[i]->CreateThread();
               podThr[4 + i]->SetPosition(i * 0.25f);
            }
         }
         else if (!podInstB[i])
         {
            ResourceManager *rm = getResourceManager(manager);
            if (i == 0)
               podShapeB = rm->load(((FlyerDefV *)def)->shape1a8, true);
            podInstB[i] = new TS::ShapeInstance(podShapeB, *rm);
            podThr[8 + i] = podInstB[i]->CreateThread();
            podThr[8 + i]->SetPosition(i * 0.25f);
         }
         pods[i].shape = b ? podInstA[i] : podInstB[i];
         podThr[i] = b ? podThr[4 + i] : podThr[8 + i];
         if (pods[i].shape && !(podPart[i] != 0 && podPart[i]->hidden != 0))
         {
            {
               q->image[q->count++] = (SimRenderImage *)&pods[i];
               (RMat3F &)pods[i].xform = (RMat3F &)IM->xform;
               Point3F *dp = &pods[i].xform.p;
               m_mul(podPos[i], IM->xform, dp);
               pods[i].itype = 1;
               pods[i].sortValue = IM->sortValue + 0.01f;
               pods[i].shape->animate();
            }
         }
      }
   }
   return true;
   }
   case 1:
      return false;
   default:
      return false;
   }
}
