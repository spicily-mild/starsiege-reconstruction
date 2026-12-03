// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x450b0c-0x450d9c: buildContainerBox, vtable slot 49). Function of staticShape_p1.cpp's
// "not written" list (see there for bounds and evidence; names are GUESSES, see staticShape_p.h).
#include "staticShape_p.h"
#include "baseShadowRenderImage.h"
#include <m_mul.h>
#include <simEv.h>

// 0x450b0c (retail slot 49): the box of the first object instance of the first node of the shape instance, moved by the transform; when the manager has no container 8 a
// SimMessageEvent 0x84 is posted to this shape (the time is the manager's plus a small constant); the Starsiege-only extra: when the object is in a client manager with
// shadows on, the shadow image takes the transform and the box of its cached shadow projection is merged in (GUESS 0.4)
void StaticShape::buildContainerBox(const TMat3F &mat, Box3F *box)
{
   TS::ShapeInstance *si;
   if (collImage.shapeInst)
      si = collImage.shapeInst;
   else if (image.shape)
      si = image.shape;
   else
   {
      box->fMin.set(-1e11f, -1e11f, -1e11f);
      box->fMax.set(-1e11f, -1e11f, -1e11f);
      return;
   }
   Box3F local;
   si->getNode(0)->fObjectList[0]->getBox(si, local);
   TMat3F tmp;
   m_mul(si->fRootDeltaTransform, mat, &tmp);
   m_mul(local, tmp, box);
   SimObject *c = manager->findObject(8);
   if (!c)
      SimMessageEvent::post(this, manager->getCurrentTime() + 1.0f, 0x84);
   SimManager *m = manager;
   if (m && SimPlanet::shadows && flag670 && m != SimGame::get()->getManager(SimGame::SERVER) && c)
   {
      image.castShadow = true;
      image.lightDirection = SimPlanet::shadowDirection;
      if (!image.root)
         image.root = findObject(manager, 7, image.root);
      image.transform = mat;
      image.shape = si;
      Box3F sb;
      if (image.getShadowBox(sb))
      {
         if (box->fMin.x > sb.fMin.x)
            box->fMin.x = sb.fMin.x;
         if (box->fMin.y > sb.fMin.y)
            box->fMin.y = sb.fMin.y;
         if (box->fMin.z > sb.fMin.z)
            box->fMin.z = sb.fMin.z;
         Point3F &mx = box->fMax;
         if (mx.x < sb.fMax.x)
            mx.x = sb.fMax.x;
         if (mx.y < sb.fMax.y)
            mx.y = sb.fMax.y;
         if (mx.z < sb.fMax.z)
            mx.z = sb.fMax.z;
      }
   }
   sub_457104();
}
