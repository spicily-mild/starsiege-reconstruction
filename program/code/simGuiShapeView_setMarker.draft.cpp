// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiShapeView, the shape preview of the vehicle lab (work draft of the whole file; the swapped parts
// simGuiShapeView_p1..p4.cpp are cut from it by recon/program/tools_shapeview/mkparts.py). Layout and names: guiShapeView_p.h (all names GUESSES 0.3-0.4).
// Bounds of the 1999 file (evidence, run shapeview 2026-11-27): it starts at 0x4eab3c: the ten 8-byte Responder thunks 0x4eaadc-0x4eab2c and the eleventh at
// 0x4eab34 (add eax,-0x6c; jmp 0x4e71bc) end the previous GUI file; 0x4eab3c-0x4eac2f is a helper set of small inline functions (TS Light/Camera setters and
// getters with float literals in the code; the same set is copied at 0x4edc10 for the next file). The first vtable user is the constructor 0x4eac30
// (vtable 0x6d8b08, Responder vtable 0x6d8c0c). The file ends with the ten Responder thunks 0x4edbc0-0x4edc0f (GUI file-end marker; slot 61 0x4edbb8 and the
// 0x4ed8c4-0x4edb00 static-init stubs and template instances of TS::PointArray / TransformStack precede them). 0x4edc10 starts the GuiVehicleView file
// (the helper set again, then its constructor 0x4eddb0, vtable 0x6d8c5c). Data: ".dtb" ".dtf" ".sae" (headers, C38) at 0x6d8a60, "herc_pad.dts",
// "GuiShapeView::shape", "GuiShapeView::DrawBBox", then the TS vtables 0x6d8ab4-0x6d8b08 and the two GuiShapeView vtables up to 0x6d8c5c.
// NOT written: onRender 0x4ebd6c (4904 B; see the report), the helper set, the static-init stubs/templates 0x4ed8c4-0x4edb00 (p3 holds the two PointArray stubs).
// DIFF: loadMarkerBitmaps 0x4eb570 (register spill of this/tag), loadShape 0x4eb630 (name in edi, 78.7%).
#include <string.h>
#include "simAction.h"          // for their literals only (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiShapeView_p.h"
#include <dinput.h>
#include <math.h>
#include "simTagDictionary.h"

static inline bool nearEq(float a, float b) { float d = a - b; return d * d < 1.0e-12f; }   // 1e-12 constant at 0x4ebd68; the nearZero/nearEq helper of the 1999 sources (simCameraFly.cpp)
static inline int differs3(const Point3F &a, const Point3F &b) { return !(nearEq(a.x, b.x) && nearEq(a.y, b.y) && nearEq(a.z, b.z)); }   // GUESS (0.2): an inline Point3F compare

namespace SimGui
{

// 0x4eac30 (the vtable 0x6d8b08 and the Responder vtable 0x6d8c0c at +0x6c are emitted here)
GuiShapeView::GuiShapeView()
{
   camera = 0;
   scene = 0;
   light = 0;
   instance = 0;
   fov = 0.3f;
   nearPlane = 1.0f;
   farPlane = 1.0E7f;
   camDist = 0.0f;
   pitch = 0.0f;
   yaw = 3.1415927f;
   shapeName[0] = 0;
   active = true;
   wantsFirstResponder = false;
   minPitch = 0.0f;
   maxPitch = 0.5f;
   dist = 1.0f;
   padInstance = 0;
   autoRun = true;
   autoWait = false;
   rotateDelay = 5.0f;
   rotatePeriod = 0.7f;
   onSelectedCursorTag = 0x224dd;
   ownsInstance = false;
   autoRotate = true;
   hasMarker = false;
   markerPos.set(0.0f, 0.0f, 0.0f);
   markerTicksMax = 1;
   markerPeriod = 0.1f;
   markerTime = 0.0f;
   markerFrame = 0;
   markerTicks = 0;
   interactive = true;
   pad250 = true;
}

// 0x4ead94 (slot 13). The camera, scene light and light are set up as in Tribes FearGui::SkinView::onAdd (and HudMtrDamage::onAdd, same inlined camera
// constructor); then the herc pad shape (a floor under the vehicle) is loaded and the marker bitmaps (tag 0x29826).
bool GuiShapeView::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadMarkerBitmaps(0x29826);
   camera = new TS::PerspectiveCamera(
      RectI(Point2I(0, 0), Point2I(640 - 1, 480 - 1)),
      RectF(Point2F(-320.0f, 240.0f), Point2F(320.0f, -240.0f)),
      256.0f, 1.0E8f);
   scene = new TS::SceneLighting;
   scene->setAmbientIntensity(ColorF(0.7f, 0.7f, 0.7f));
   light = new TS::Light;
   light->setType(TS::Light::LightDirectional);
   light->setIntensity(1.0f, 1.0f, 1.0f);
   scene->installLight(light);
   ResourceManager *rm = SimResource::get(manager);
   rsPad = rm->load("herc_pad.dts", true);
   if (bool(rsPad))
   {
      padInstance = new ESShapeInstance(rsPad, *rm);
      padInstance->updateDetail();
      padInstance->setPerspectiveScale(1.0f);
      padInstance->setDetailLevel(0);
   }
   lastTime = manager->getCurrentTime();
   if (shapeName[0])
      loadShape(shapeName);
   return true;
}

// 0x4eb4ac (slot 14)
void GuiShapeView::onRemove()
{
   delete camera;
   camera = 0;
   if (ownsInstance && instance)
      delete instance;
   instance = 0;
   if (padInstance)
      delete padInstance;
   padInstance = 0;
   delete scene;
   scene = 0;
   delete light;
   light = 0;
   Parent::onRemove();
}

// 0x4eb570 (GUESS 0.3): the five marker bitmaps (tag 0x29826); bit 1 of every attribute word is set.
// DIFF (stop rule, three spellings tried: plain, explicit manager local + do/while, inlined load helper): retail spills this and the tag to the
// frame at entry (mov [esp+4],edx; mov [esp],eax) and keeps the manager in edi; the candidate keeps this in esi (first difference at +7).
void GuiShapeView::loadMarkerBitmaps(Int32 tag)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         markerBma = rm->load(name, true);
         for (int i = 0; i < 5; i++)
            markerBma->getBitmap(i)->attribute |= 1;
      }
   }
}

// 0x4eb630 (GUESS 0.4; Tribes SkinView::setShape is the relative): loads the shape file and makes an instance for it
void GuiShapeView::loadShape(const char *name)
{
   if (ownsInstance && instance)
      delete instance;
   instance = 0;
   ownsInstance = false;
   shapeName[0] = 0;
   if (name && *name)
   {
      strcpy(shapeName, name);
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         rsShape = rm->load(name, true);
         if (bool(rsShape))
         {
            instance = new ESShapeInstance(rsShape, *rm);
            ownsInstance = true;
            instance->updateDetail();
            pitch = 0.15f;
            yaw = 2.3597f;
            center = instance->getShape().fCenter;
            autoRun = true;
            lastTime = manager->getCurrentTime();
         }
      }
   }
}

// 0x4eb7b0 (slot 39)
void GuiShapeView::setVisible(bool v)
{
   Parent::setVisible(v);
   if (isVisible())
      onPreRender();
}

// 0x4eb7e0 (slot 43; GUESS 0.4): steps the marker animation, picks up the shape named by $GuiShapeView::shape, sets the camera up for the
// control's size and advances the auto rotation. The viewport set-up is the one of Tribes FearGui::SkinView::setupViewport.
void GuiShapeView::onPreRender()
{
   if (flags.test(Visible))
   {
      if (hasMarker)
      {
         float dt = manager->getCurrentTime();
         dt -= markerTime;
         markerTicks++;
         if (markerTicks >= markerTicksMax && dt >= markerPeriod)
         {
            markerFrame = (markerFrame + 1) % 5;
            markerTicks = 0;
            markerTime = manager->getCurrentTime();
            setUpdate();
         }
      }
      const char *var = Console->getVariable("GuiShapeView::shape");
      if (*var)
      {
         if (stricmp(shapeName, var))
            loadShape(var);
         setUpdate();
      }
      if (instance)
      {
         float width = nearPlane * tan(fov);
         float height = float(extent.y) / float(extent.x) * width;
         RectF wvp;
         wvp.upperL.set(-width, height);
         wvp.lowerR.set(width, -height);
         camera->setWorldViewport(wvp);
         camera->setNearDist(nearPlane);
         camera->setFarDist(farPlane);
         camera->setScreenViewport(RectI(0, 0, extent.x, extent.y));
         camera->lock();
         int iMin = extent.x < extent.y ? extent.x : extent.y;
         camDist = camera->projectionDistance(iMin, instance->getShape().fRadius) + instance->getShape().fRadius * 2.0f;
         camera->unlock();
         float dt = manager->getCurrentTime();
         dt -= lastTime;
         if (root->getFirstResponder() == this && interactive)
            setUpdate();
         if (autoRotate)
         {
            if (autoRun)
            {
               yaw -= dt / rotatePeriod;
               lastTime = manager->getCurrentTime();
               setUpdate();
            }
            else if (autoWait && dt > rotateDelay)
            {
               autoRun = true;
               lastTime = manager->getCurrentTime();
               autoWait = false;
               setUpdate();
            }
         }
      }
   }
}

// 0x4ebc54 (GUESS 0.2): marks the position of a weapon mount; 0 = none
void GuiShapeView::setMarker(Point3F *pos)
{
   hasMarker = pos != 0;
   if (pos)
   {
      if (differs3(markerPos, *pos))
      {
         markerPos = *pos;
         markerFrame = 0;
         markerTime = manager->getCurrentTime();
         markerTicks = 0;
      }
   }
   setUpdate();
}

// file-level point array of the box drawing (retail 0x720d08; its constructor / destructor stubs are 0x4ed8c4 / 0x4ed8d0)
static TS::PointArray boxPoints;

// 0x4ed094 (GUESS 0.3): draws the 12 edges of a box with the given colour
void GuiShapeView::drawBox(Box3F *box, int color)
{
   Point3F p[8];
   p[0].set(box->fMin.x, box->fMin.y, box->fMin.z);
   p[1].set(box->fMin.x, box->fMax.y, box->fMin.z);
   p[2].set(box->fMin.x, box->fMax.y, box->fMax.z);
   p[3].set(box->fMin.x, box->fMin.y, box->fMax.z);
   p[4].set(box->fMax.x, box->fMin.y, box->fMin.z);
   p[5].set(box->fMax.x, box->fMax.y, box->fMin.z);
   p[6].set(box->fMax.x, box->fMax.y, box->fMax.z);
   p[7].set(box->fMax.x, box->fMin.y, box->fMax.z);
   int i = boxPoints.addPoints(8, p);
   boxPoints.drawLine(i, i + 1, color);
   boxPoints.drawLine(i + 1, i + 2, color);
   boxPoints.drawLine(i + 2, i + 3, color);
   boxPoints.drawLine(i + 3, i, color);
   boxPoints.drawLine(i + 4, i + 5, color);
   boxPoints.drawLine(i + 5, i + 6, color);
   boxPoints.drawLine(i + 6, i + 7, color);
   boxPoints.drawLine(i + 7, i + 4, color);
   boxPoints.drawLine(i, i + 4, color);
   boxPoints.drawLine(i + 1, i + 5, color);
   boxPoints.drawLine(i + 2, i + 6, color);
   boxPoints.drawLine(i + 3, i + 7, color);
}

// 0x4ed344 (slot 54)
void GuiShapeView::onMouseDown(const Event &event)
{
   if (interactive)
   {
      lastPt.x = event.ptMouse.x;
      lastPt.y = event.ptMouse.y;
      savePitch = pitch;
      saveYaw = yaw;
      autoRun = false;
      autoWait = false;
   }
   Parent::onMouseDown(event);
}

// 0x4ed38c (slot 55)
void GuiShapeView::onMouseUp(const Event &event)
{
   if (interactive)
   {
      autoWait = true;
      lastTime = manager->getCurrentTime();
   }
   Parent::onMouseUp(event);
}

// 0x4ed3b4 (slot 56)
void GuiShapeView::onMouseDragged(const Event &event)
{
   if (interactive)
   {
      Point2F n;
      Point2F d;
      d.x = float(event.ptMouse.x - lastPt.x);
      d.y = float(event.ptMouse.y - lastPt.y);
      n.x = d.x;
      n.y = d.y;
      n.x = n.x / extent.x;
      n.y = n.y / extent.y;
      n.x *= 6.2831853f;
      n.y *= 6.2831853f;
      setAngles(saveYaw + n.x, savePitch + n.y);
   }
   Parent::onMouseDragged(event);
}

// 0x4ed474 (slot 62; twin recon/twins/int/code/GuiShapeView_g_4ed474.cpp, same shape as Tribes ArrayCtrl::onKeyRepeat)
void GuiShapeView::onKeyRepeat(const Event &event)
{
   if (root->getFirstResponder() == this)
      onKeyDown(event);
}

// 0x4ed494 (slot 59)
void GuiShapeView::onKeyDown(const Event &event)
{
   if (wantsFirstResponder)
   {
      switch (event.diKeyCode)
      {
         case DIK_RIGHT:
            setAngles(yaw + 0.1f, pitch);
            return;
         case DIK_LEFT:
            setAngles(yaw - 0.1f, pitch);
            return;
         case DIK_DOWN:
            setAngles(yaw, pitch + 0.1f);
            return;
         case DIK_UP:
            setAngles(yaw, pitch + -0.1f);
            return;
      }
   }
   Parent::onKeyDown(event);
}

// 0x4ed540
void GuiShapeView::setAngles(float y, float p)
{
   while (y > 6.283185307179586)
      y -= 6.2831853f;
   while (y < 0.0f)
      y += 6.2831853f;
   if (p > maxPitch)
      p = maxPitch;
   if (p < minPitch)
      p = minPitch;
   yaw = y;
   pitch = p;
   setUpdate();
}

// 0x4ed5d8 (slot 11)
void GuiShapeView::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8f2, shapeName);
   insp->read(0x10c8f2, dist);
   insp->read(0x10c8f2, autoRotate);
   insp->read(0x10c8f2, yaw);
   insp->read(0x10c8f2, pitch);
   loadShape(shapeName);
}

// 0x4ed67c (slot 12)
void GuiShapeView::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8f2, shapeName);
   insp->write(0x10c8f2, dist);
   insp->write(0x10c8f2, autoRotate);
   insp->write(0x10c8f2, yaw);
   insp->write(0x10c8f2, pitch);
}

// 0x4ed76c (slot 1)
Persistent::Base::Error GuiShapeView::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(0x51, shapeName);
   sio.write(autoRotate);
   return Parent::write(sio, version, user);
}

// 0x4ed814 (slot 0)
Persistent::Base::Error GuiShapeView::read( StreamIO &sio, int version, int user )
{
   Int32 dummy;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(0x51, shapeName);
   sio.read(&autoRotate);
   return Parent::read(sio, version, user);
}

// 0x4edbb8 (slot 61)
bool GuiShapeView::becomeFirstResponder()
{
   return wantsFirstResponder;
}

};
