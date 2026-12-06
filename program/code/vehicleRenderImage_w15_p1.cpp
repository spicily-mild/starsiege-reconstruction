// Reconstruction (partial file of the VehicleRenderImage file, Starsiege-only; retail 1.000 0x4820a8-0x4828c8: render (slot 1), the literal pool 0x4827f8-0x482804 and vriDrawLine 0x482804). All names are GUESSES.
// Bounds (evidence): the VehicleRenderImage file runs from the constructor 0x481f34 to the TaggedClass end block 0x48398c (see vehicleRenderImage_p1.cpp's head). This part lies between the swapped
// vehicleRenderImage_p1b (setShadowDetailsA 0x482078-0x4820a8) and vehicleRenderImage_p2 (vriDrawBox 0x4828c8). Retail 0x482804 is a function of its own (196 B, not in the Ghidra export): the same
// as vriDrawBox for two points. The float pool 0x4827f8 (2.5f, 1.0f, 0.0001f) sits between them. The file's first datum 0x6c67a0 (float 1.0f) is vriShadowScale, defined here.
// Sources: SSRenderImage::render (staticShape_p2.cpp) is the same scheme (scene ambient and first light scaled, camera transform pushed, detail select, draw shadow).
#include "vehicleRenderImage_w15_p.h"
#include "simPlanet.h"
#include <ts.h>
#include <g_surfac.h>
#include "simContainer.h"

float vriShadowScale = 1.0f;

// 0x482804 (GUESS 0.2): the line between the box's two points (the box at +0x298 holds the vehicle's centre box; a diagonal)
void vriDrawLine(Box3F *b, TS::RenderContext *rc, int color)
{
   rc->getSurface()->setFillColor(color, (DWORD)-1);
   TS::PointArray *pArray = rc->getPointArray();
   Point3F a, c;
   Point3F pts[2];
   a = b->fMin;
   pts[0] = a;
   c = b->fMax;
   pts[1] = c;
   pArray->reset();
   int start = pArray->addPoints(2, pts);
   pArray->drawLine(start, start + 1, color);
}

// 0x4820a8 (slot 1): pushes the image's transform, picks the detail (a scaled level unless the aim flag is set), lights the shape with the scene lights scaled by the image's scale (or the
// skin colour when the shape is skinned), renders it, restores the lights, draws the shadow when the shadow scale allows, and with the aim flag draws the box and the centre box
void VehicleRenderImage::render(TS::RenderContext &rc)
{
   rc.getCamera()->pushTransform(transform);
   if (ssAimMode)
   {
      esShape->setDetailScaleAll(1.0f);
      esShape->pushCollisionDetail();
      esShape->useAltMats(true);
   }
   else
   {
      if (flag224)
      {
         float f = (float)esShape->getShape().fDetails.size() - 2.5f;
         int a = (int)((1.0f - *(float *)&unk22c) * f);
         int b = 0;
         int c = (int)f;
         esShape->setDetailLevel(vriMax(vriMin(c, a), b));
         esShape->selectDetailChildren(rc, -1, -1);
      }
      else
      {
         esShape->setDetailScaleAll(*(float *)&unk228);
         esShape->selectDetailAll(rc, -1, -1);
      }
   }
   if (esShape->getDetailLevel() != -1)
   {
      vriGroundProbe(this);
      Vector<Point3F> saved(5);
      ColorF ambient;
      if (skinned)
      {
         ambient = rc.getLights()->getAmbientIntensity();
         rc.getLights()->setAmbientIntensity(*(ColorF *)&skinColor);
         rc.getLights()->lightsOff();
         if (rc.getSurface()->getCaps() & 1)
            esShape->setAlphaAll(true, 1.0f);
      }
      else
      {
         TS::SceneLighting *lights = rc.getLights();
         ambient = lights->getAmbientIntensity();
         ColorF scaled = ambient;
         scaled *= scale;
         lights->setAmbientIntensity(scaled);
         for (int i = 0; i < lights->size(); i++)
         {
            TS::Light *light = (*lights)[i];
            Point3F col(light->fLight.fRed, light->fLight.fGreen, light->fLight.fBlue);
            saved.push_back(col);
            light->setIntensity(scale * col.x, scale * col.y, scale * col.z);
         }
      }
      if (esShape->getDetailLevel() != esShape->lastDetail)
         esShape->updateDetail();
      setNodeState(flag224, esShape->getDetailLevel());
      esShape->render(rc);
      if (ssAimMode)
      {
         esShape->popCollisionDetail();
         esShape->useCurrentMats();
      }
      if (skinned)
      {
         rc.getLights()->setAmbientIntensity(ambient);
         rc.getLights()->lightsOn();
         esShape->setAlphaAll(false, 0.5f);
      }
      else
      {
         TS::SceneLighting *lights = rc.getLights();
         lights->setAmbientIntensity(ambient);
         for (int i = 0; i < lights->size() && i < saved.size(); i++)
         {
            TS::Light *light = (*lights)[i];
            Point3F col = saved[i];
            light->setIntensity(col.x, col.y, col.z);
         }
      }
      rc.getCamera()->popTransform();
      if (!skinned && castShadow && SimPlanet::shadows && 0.0001f < vriShadowScale)
      {
         shape = esShape;
         shadowDetailScale = vriShadowScale;
         shadowSettings.shadowDetail = esShape->getDetailLevel();
         projectionMask = 0x2002;
         drawShadow(rc);
      }
   }
   else
      rc.getCamera()->popTransform();
   if (ssAimMode)
   {
      rc.getSurface()->setFillColor(244, (DWORD)-1);
      vriDrawBox(&box, &rc, 244);
      Point3F half(boxScale, boxScale, boxScale);
      Point3F ctr;
      m_mul(boxCenter, transform, &ctr);
      Box3F b2;
      b2.fMin = ctr - half;
      b2.fMax = ctr + half;
      vriDrawBox(&b2, &rc, 246);
   }
}
