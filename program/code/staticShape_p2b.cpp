// Reconstruction (partial file of the StaticShape middle, Starsiege-only; retail 1.000 0x454240-0x454a78: SSRenderImage::setShadowDetails and render, the two target-vector helpers). Exact functions of staticShape_p2.cpp (see there; names are GUESSES, see staticShape_p.h). No literals (the float constants sit in the code).
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>
#include <g_surfac.h>

// 0x454240 (virtual of BaseShadowRenderImage, retail name SSRenderImage::setShadowDetails): the base choice, but never a shorter update period than the object's shadow period
void SSRenderImage::setShadowDetails(TS::RenderContext &rc)
{
   BaseShadowRenderImage::setShadowDetails(rc);
   if (shadowSettings.updateDelta < owner->f66c)
      shadowSettings.updateDelta = owner->f66c;
   shadowSettings.useFloor = true;
}

// 0x454274 (retail name SSRenderImage::render): BaseShadowRenderImage::render with the scene's ambient and first light scaled by lightScale,
// the AimObj helpers when ssAimMode is set, and the bounding box of the owner drawn when SimShape::getDrawShapeBBox() is on
void SSRenderImage::render(TS::RenderContext &rc)
{
   TS::SceneLighting *lights = rc.getLights();
   ColorF ambient = lights->getAmbientIntensity();
   ColorF scaled = ambient;
   scaled *= lightScale;
   lights->setAmbientIntensity(scaled);
   ColorF lightColor;
   ColorF lc;
   if (lights->size() > 0)
   {
      TS::Light *light = (*lights)[0];
      lightColor.set(light->fLight.fRed, light->fLight.fGreen, light->fLight.fBlue);
      lc.red = lightColor.red;
      lc.green = lightColor.green;
      lc.blue = lightColor.blue;
      lc *= lightScale;
      light->setIntensity(lc.red, lc.green, lc.blue);
   }
   transform.flags |= TMat3F::Matrix_HasTranslation;
   rc.getCamera()->pushTransform(transform);
   if (ssAimMode)
   {
      owner->shapeInst->pushCollisionDetail();
      owner->shapeInst->useAltMats(true);
   }
   else
   {
      int detail;
      if (owner->shapeInst == shape)
         detail = owner->shapeInst->selectDetailAll(rc, -1, -1);
      else
         detail = shape->selectDetail(rc, -1, -1);
      if (detail == -1)
      {
         rc.getCamera()->popTransform();
         lights->setAmbientIntensity(ambient);
         if (lights->size() > 0)
            (*lights)[0]->setIntensity(lightColor);
         return;
      }
   }
   shape->setPerspectiveScale(ssPerspective);
   shape->animate();
   shape->render(rc);
   rc.getCamera()->popTransform();
   lights->setAmbientIntensity(ambient);
   if (lights->size() > 0)
      (*lights)[0]->setIntensity(lightColor);
   if (castShadow && !IsEqual(shadowDetailScale, 0.0f))
      drawShadow(rc);
   if (ssAimMode)
   {
      owner->shapeInst->popCollisionDetail();
      owner->shapeInst->useCurrentMats();
   }
   if (SimShape::getDrawShapeBBox() == true)
   {
      TS::PointArray *pArray = rc.getPointArray();
      Point3F bboxPts[8];
      Box3F bbox = owner->getBoundingBox();
      bboxPts[0].set(bbox.fMin.x, bbox.fMin.y, bbox.fMin.z);
      bboxPts[1].set(bbox.fMin.x, bbox.fMax.y, bbox.fMin.z);
      bboxPts[2].set(bbox.fMin.x, bbox.fMax.y, bbox.fMax.z);
      bboxPts[3].set(bbox.fMin.x, bbox.fMin.y, bbox.fMax.z);
      bboxPts[4].set(bbox.fMax.x, bbox.fMin.y, bbox.fMin.z);
      bboxPts[5].set(bbox.fMax.x, bbox.fMax.y, bbox.fMin.z);
      bboxPts[6].set(bbox.fMax.x, bbox.fMax.y, bbox.fMax.z);
      bboxPts[7].set(bbox.fMax.x, bbox.fMin.y, bbox.fMax.z);
      pArray->reset();
      int start = pArray->addPoints(8, bboxPts);
      rc.getSurface()->setFillColor(244, (DWORD)-1);
      pArray->drawLine(start + 0, start + 1, 244);
      pArray->drawLine(start + 1, start + 2, 244);
      pArray->drawLine(start + 2, start + 3, 244);
      pArray->drawLine(start + 3, start + 0, 244);
      pArray->drawLine(start + 4, start + 5, 244);
      pArray->drawLine(start + 5, start + 6, 244);
      pArray->drawLine(start + 6, start + 7, 244);
      pArray->drawLine(start + 7, start + 4, 244);
      pArray->drawLine(start + 0, start + 4, 244);
      pArray->drawLine(start + 1, start + 5, 244);
      pArray->drawLine(start + 2, start + 6, 244);
      pArray->drawLine(start + 3, start + 7, 244);
   }
}

// 0x454a20 (GUESS name 0.3): does any entry of the target vector carry this value (the entry's second dword)?
bool StaticShape::hasTargetValue(int value)
{
   for (Vector<TargetEntry>::iterator e = targets.begin(); e != targets.end(); e++)
      if (value == (*e).value)
         return true;
   return false;
}

// 0x454a54 (GUESS name 0.3): index of the target entry with this object id, -1 when absent
int StaticShape::findTarget(int id)
{
   for (int i = 0; i < targets.size(); i++)
      if (targets[i].id == id)
         return i;
   return -1;
}
