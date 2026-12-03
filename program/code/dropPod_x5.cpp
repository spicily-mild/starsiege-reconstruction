// DIFF, not swappable: 36.6% strict, 78.9% -S (try_func.py). Retail copies both m_dot operands to stack temporaries (esp+0x3c, 0x48:
// frame 0x6c against our 0x58) and reloads rc->getCamera() for the far-distance read; no spelling tried (named/unnamed diff,
// Point3F() copies) reproduced the copies. Two rounds, stop rule.
// Reconstruction (wb_droppod 2026-12-03): retail 1.000 0x4ae2e8 DropPod::getRenderImage (1008 B; GUESS name 0.3), the render query of the
// pod: steps the pod (advance(true)), moves the embedded fxRenderImage to the pod position (pulled in to 0.9 of the visible distance),
// picks the translucent or opaque shape by the surface capability / softwareTranslucency, loads it on demand with loadShape (tags
// 0x55d17..0x55d1a by distance), faces the camera and appends the image to the query. Same shape as DustManager::onSimRenderQueryImage.
#include "code/dropPod_p.h"
#include "simGame.h"
#include "simTerrain.h"
#include <g_surfac.h>

extern bool softwareTranslucency;   // 0x715ea8

bool DropPod::getRenderImage(SimRenderQueryImage *q)
{
   TSRenderContext *rc = q->renderContext;
   GFXSurface *srf = rc->getSurface();
   advance(true);
   image.transform.p = endPos;
   TSCamera *cam = rc->getCamera();
   const TMat3F &tcw = cam->getTCW();
   const Point3F &camPos = tcw.p;
   Point3F fwd;
   tcw.getRow(1, &fwd);
   Point3F d = endPos - camPos;
   float depth = m_dot(fwd, d);
   if (!(depth >= 0.0f))
      return false;
   float limit;
   if (SimTerrain::CurrentVisibleDistance > 0.0f)
      limit = 0.9f * SimTerrain::CurrentVisibleDistance;
   else
      limit = 0.9f * cam->getFarDist();
   bool clipped = false;
   float scale;
   if (depth > limit)
   {
      clipped = true;
      scale = limit / depth;
      image.transform.p.x = scale * d.x;
      image.transform.p.y = scale * d.y;
      image.transform.p.z = scale * d.z;
      image.transform.p.x = camPos.x + image.transform.p.x;
      image.transform.p.y = camPos.y + image.transform.p.y;
      image.transform.p.z = camPos.z + image.transform.p.z;
   }
   bool translucent = (srf->getCaps() & 1) || softwareTranslucency;
   if (!flag125 || translucent != image.drawTranslucent)
   {
      float d2 = m_dot(d, d);
      if (translucent && !image.translucentShape)
      {
         int tag = 0x55d18;
         if (1000.0f * 1000.0f <= d2)
            tag = 0x55d1a;
         loadShape(tag, &image.translucentShape, &image.translucentThread);
      }
      else if (!translucent && !image.nonTranslucentShape)
      {
         int tag = 0x55d17;
         if (1000.0f * 1000.0f <= d2)
            tag = 0x55d19;
         loadShape(tag, &image.nonTranslucentShape, &image.nonTranslucentThread);
      }
      image.setTranslucent(translucent);
   }
   image.itype = SimRenderImage::Normal;
   if (!flag125)
   {
      Point3F nd(-dir.x, -dir.y, -dir.z);
      image.setRotationAxis(nd);
   }
   if (!flag125 || image.shape->getDetailLevel() != 0)
   {
      image.faceCamera(*rc);
      if (clipped)
      {
         image.transform.m[0][0] *= scale;
         image.transform.m[0][1] *= scale;
         image.transform.m[0][2] *= scale;
         image.transform.m[1][0] *= scale;
         image.transform.m[1][1] *= scale;
         image.transform.m[1][2] *= scale;
         image.transform.m[2][0] *= scale;
         image.transform.m[2][1] *= scale;
         image.transform.m[2][2] *= scale;
         image.transform.flags |= TMat3F::Matrix_HasScale;
      }
   }
   image.setSortValue(cam);
   q->image[q->count++] = &image;
   flag125 = true;
   return true;
}
