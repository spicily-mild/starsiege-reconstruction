// Reconstruction (partial file of simGuiShapeView.cpp, retail 1.000 0x4ebd6c-0x4ed093: GuiShapeView::onRender, slot 30; run shapevieww14).
// Bounds: 0x4ebd6c follows setMarker (the end of simGuiShapeView_p2.cpp, 0x4ebd6b) and 0x4ed094 is drawBox (first function of simGuiShapeView_p3.cpp); the
// range holds only this function (vtable slot 30), no literal of its own is emitted except "GuiShapeView::DrawBBox" (0x6d8a90, after the p2 literal).
// Back-port of tribes/program/code/fearGuiShapeView.cpp ShapeView::onRender (line 267), with the retail form of the lab view: the camera set-up is the one
// of HudMtrDamage::onPreRender (simGuiHudDamage.cpp: postRotateX/Z, setTWC, light), plus a pad shape, an optional bounding-box debug draw and the marker bitmap.
// All names are GUESSES (0.3) from Tribes / the sibling code; the unidentified inline at instance+0x54 (bounding box) is a guess (0.2).
#include <string.h>
#include <math.h>
#include <dinput.h>
#include "simTagDictionary.h"
#include "guiShapeView_w14_p.h"

namespace SimGui
{

// file-level point array of the box drawing (retail 0x720d08, defined in simGuiShapeView_p3.cpp)
extern TS::PointArray boxPoints;

// 0x4ebd6c (slot 30)
void GuiShapeView::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   if (root->getTopDialog())
      root->getContentControl()->setUpdate();
   if (instance)
   {
      TMat3F mat;
      mat.identity();
      mat.p = center;
      mat.p.y = -camDist * dist + mat.p.y;
      mat.postRotateX(-pitch);
      mat.postRotateZ(-yaw);
      mat.flags |= TMat3F::Matrix_HasTranslation;
      Point3F lightpos = mat.p;
      mat.inverse();
      camera->setTWC(mat);
      camera->setScreenViewport(RectI(offset.x, offset.y, offset.x + extent.x, offset.y + extent.y));
      light->setPosition(lightpos);
      Point3F lightaim = center;
      lightaim -= lightpos;
      lightaim.normalize();
      light->setAim(lightaim);
      context.setCamera(camera);
      boxPoints.reset();
      context.setPointArray(&boxPoints);
      context.setSurface(sfc);
      context.setLights(scene);
      context.lock(0);
      sfc->draw3DBegin();
      Point3F screen[4];
      screen[0].set(offset.x, offset.y, 3.76598177e-6f);
      screen[1].set(offset.x + extent.x, offset.y, 3.76598177e-6f);
      screen[2].set(offset.x + extent.x, offset.y + extent.y, 3.76598177e-6f);
      screen[3].set(offset.x, offset.y + extent.y, 3.76598177e-6f);
      sfc->setHazeSource(GFX_HAZE_NONE);
      sfc->setShadeSource(GFX_SHADE_NONE);
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      sfc->setFillMode(GFX_FILL_CONSTANT);
      sfc->setFillColor(0, 0xFFFFFFFF);
      sfc->setZTest(GFX_ZWRITE);
      sfc->addVertex(&screen[0]);
      sfc->addVertex(&screen[1]);
      sfc->addVertex(&screen[2]);
      sfc->addVertex(&screen[3]);
      sfc->emitPoly();
      sfc->setZTest(GFX_ZTEST_AND_WRITE);
      if (padInstance && pad250)
         padInstance->render(context);
      if (instance)
         instance->render(context);
      if (Console->getBoolVariable("GuiShapeView::DrawBBox", false))
      {
         Box3F box;
         TS::ObjectInstance *obj = instance->getNode(0)->fObjectList[0];
         obj->getBox(instance, box);
         drawBox(&box, 0xea);
         float r = instance->getShape().fRadius;
         box.fMin = center;
         box.fMin -= r;
         box.fMax = center;
         box.fMax += r;
         drawBox(&box, 0xec);
      }
      sfc->draw3DEnd();
      context.unlock();
      if (hasMarker)
      {
         camera->lock();
         TMat3F ident;
         ident.identity();
         camera->pushTransform(ident);
         TS::TransformedVertex vert;
         camera->transformProject(markerPos, &vert);
         if (vert.fStatus & TS::TransformedVertex::Projected)
         {
            GFXBitmap *bmp = markerBma->getBitmap(markerFrame);
            if (bmp)
            {
               Point2I at(int(vert.fPoint.x - (bmp->width >> 1)), int(vert.fPoint.y - (bmp->height >> 1)));
               sfc->drawBitmap2d(bmp, &at);
            }
         }
         camera->popTransform();
         camera->unlock();
      }
   }
   RectI rect;
   rect.upperL = offset;
   rect.lowerR = offset;
   rect.lowerR += extent;
   rect.upperL -= 1;
   rect.lowerR += 1;
   sfc->setClipRect(&rect);
   Box2I box;
   box.fMin = rect.upperL;
   box.fMax = rect.lowerR;
   sfc->setHazeSource(GFX_HAZE_NONE);
   sfc->setShadeSource(GFX_SHADE_NONE);
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   renderChildControls(sfc, offset, box);
}

};
