// Reconstruction (partial file vf1 of projectile, Starsiege-only): retail 1.000 0x44d050 Projectile::processQuery (virtual slot 9; the Tribes
// form switches on the query type and calls onSimRenderQueryImage / onSimCollisionImageQuery / onSimLightQuery; the camera and transform
// answers are inline here). Names GUESSES (0.2-0.4); the layout is projectile_vf.h (a copy of projectile_ue.h with processQuery, f3ec, b2bc).
#include "code/projectile_vf.h"
#include <simLightGrp.h>
#include <simCollision.h>
#include <simTerrain.h>
#include <m_trig.h>
#include <m_mul.h>
#include "actionCoordinator.h"
#include <m_dot.h>
#include <g_surfac.h>
#include <simRenderGrp.h>

bool Projectile::processQuery(SimQuery *q)
{
   switch (q->type)
   {
      case 0x402:
         return onSimRenderQueryImage((SimRenderQueryImage *)q);
      case 0x407:
         return onSimCollisionImageQuery((SimCollisionImageQuery *)q);
      case 0x401:   // SimObjectTransformQuery: the transform advanced by the velocity
      {
         SimObjectTransformQuery *tq = (SimObjectTransformQuery *)q;
         tq->tmat = getTransform();
         Point3F v = getLinearVelocity();
         float dt = manager->getCurrentTime() - f3ec;
         v *= dt;
         tq->tmat.p += v;
         break;
      }
      case 0x403:   // SimLightQuery
      {
         if (b483)
            return false;
         SimLightQuery *lq = (SimLightQuery *)q;
         lq->count = 1;
         lq->light[0] = (TSLight *)&light;
         lq->ambientIntensity.set();
         break;
      }
      case 0x400:   // SimCameraQuery: the chase view behind the projectile
      {
         SimCameraQuery *cq = (SimCameraQuery *)q;
         cq->cameraInfo.fov = 0.89f;
         cq->cameraInfo.nearPlane = 0.3f;
         cq->cameraInfo.farPlane = 1e7f;
         ActionCoordinator::find(manager)->getFade(&cq->cameraInfo);
         TMat3F &tm = cq->cameraInfo.tmat;
         Point3F v = getLinearVelocity();
         if (v.isZero())
            stopSound();
         else
            v.normalize();
         tm.identity();
         if (v.x == 0.0f && v.y == 0.0f)
            tm.postRotateX(-1.5707964f);
         else
         {
            tm.postRotateX(m_asin(v.z));
            tm.postRotateZ(m_atan(v.x, v.y) - 1.5707964f);
         }
         tm.p = getTransform().p;
         tm.preTranslate(Point3F(0.0f, -5.0f, 1.0f));
         Point3F w = getLinearVelocity();
         float dt = manager->getCurrentTime() - f3ec;
         w *= dt;
         tm.postTranslate(w);
         SimTerrain *terr = (SimTerrain *)manager->findObject(8);
         CollisionSurface surf;
         if (terr->getSurfaceInfo(Point2F(tm.p.x, tm.p.y), &surf))
         {
            if (tm.p.z - surf.position.z < 3.0f)
               tm.p.z = surf.position.z + 3.0f;
            else if (tm.p.z - surf.position.z > 130.0f)
               stopSound();
         }
         break;
      }
      default:
         return SimMovement::processQuery(q);
   }
   return true;
}

#include <simExplosion.h>   // 0x715ea8 is SimExplosion::SoftwareTranslucency (simExplosion.cpp, swapped; Tribes simExplosion.h:113; lead 161st)
extern bool projLightFlag;          // 0x6c785c (GUESS 0.1: a global byte; no name known)

// 0x44d844 (Tribes onSimRenderQueryImage; Starsiege version: the translucent / opaque shape pair of the render image is chosen here, GUESS 0.3)
bool Projectile::onSimRenderQueryImage(SimRenderQueryImage *q)
{
   if (b483)
      return false;
   TSRenderContext *rc = q->renderContext;
   GFXSurface *surf = rc->getSurface();
   image.transform = getTransform();
   Point3F v = getLinearVelocity();
   if (b429)
   {
      Point3F n = v;
      if (m_dot(n, n) > 0.001f)
      {
         n.normalize();
         image.faceDirection(n);
      }
   }
   float dt = manager->getCurrentTime() - f3ec;
   v *= dt;
   image.transform.p += v;
   image.transform.flags |= TMat3F::Matrix_HasTranslation;
   if (data->f80 > 0.0f && projLightFlag)
   {
      light.setPosition(image.transform.p);
   }
   b482 = (surf->getCaps() & 1) != 0;
   bool tr = !((!b482 && !SimExplosion::SoftwareTranslucency && data->tagA[0] != 0) || data->tagB[0] == 0);
   if (!b481 || tr != image.drawTranslucent)
   {
      if (tr && image.translucentShape == 0)
         loadShape(data->tagB, &image.translucentShape, &image.translucentThread, &res224);
      else if (!tr && image.nonTranslucentShape == 0)
         loadShape(data->tagA, &image.nonTranslucentShape, &image.nonTranslucentThread, &res220);
      image.setTranslucent(tr);
   }
   image.setSortValue(rc->getCamera());
   if (data->b7b)
      image.faceAwayCamera(*rc, true);
   q->count = 1;
   q->image[0] = &image;
   b481 = true;
   return true;
}

// 0x44db14 (GUESS 0.4): answers the collision image query with the embedded image (+0x204), moved to the current transform
bool Projectile::onSimCollisionImageQuery(SimCollisionImageQuery *q)
{
   q->count = 1;
   q->image[0] = (SimCollisionImage *)i204;
   ((SimCollisionImage *)i204)->transform = getTransform();
   return true;
}
