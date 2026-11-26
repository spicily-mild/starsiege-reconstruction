// Reconstruction (retail 1.000, Starsiege-only; the HudMtrDamage file, 0x520e40-0x523438; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHud.h and simGuiHudDamage.h. Class run `dmg1` of 2026-11-25 (run 1: small functions).
// Bounds (lead): starts with the constructor 0x520e40 (vtable 0x6de888, RTTI 780 B); ends with the static ctor/dtor of the global PointArray
// 0x72b408 (0x5232dc/0x5232e8), the empty HudDamageConsts element ctor 0x5232f8, nine Responder thunks 0x5232fc-0x523334 / 0x52333c and the
// inline-function block 0x523344-0x523438 (compiler output, comes with the constructor, C30). HudMtrTarget (0x523438) is the next file.
// Swapped: onAdd, onRemove, shutdownE as simGuiHudDamage_p1 (0x520ffc-0x521794), onRender as _p2; the ctor waits (C30), renderShape 0x521794 at its stop rule (99%). Already swapped elsewhere: simGuiHud_p3 (0x522b1c-0x522b68),
// simGuiHud_p4 (0x522eac-0x5232dc).
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <ts_camera.h>
#include <ts_light.h>
#include <ts_pointArray.h>
#include <simGame.h>
#include <simWorld.h>
#include <math.h>
#include <gwDeviceManager.h>
#include "simGuiHud.h"
#include "simGuiHudDamage.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

TS::SceneLighting *hudLights = 0;   // 0x6de864
TS::Light *hudLight = 0;            // 0x6de868
TS::PointArray hudPoints;           // 0x72b408 (static ctor/dtor 0x5232dc/0x5232e8; the points of renderShape's region)

namespace SimGui
{

// 0x520e40
HudMtrDamage::HudMtrDamage()
{
   damageSfc = 0;
   dmgFlag2da = false;
   damageSfcMem = 0;
   damageCam = 0;   // was damageInt2a0
   dmgFlag2d0 = true;
   dmgFlag2d8 = true;
   dmgDirty = true;
   dmgAngle = 0;
   dmgTag = 0x1fc06;
   dmgName = 0;
   dmgPending = false;
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[0].tag1 = 0x27116;
   resourceSets[0].size.set(100, 100);
   dc[0].a.set(5, 0); dc[0].b.set(2, 0xf); dc[0].c = 6;
   resourceSets[1].tag0 = 0x24a47;
   resourceSets[1].tag1 = 0x27111;
   resourceSets[1].size.set(100, 100);
   dc[1].a.set(10, 1); dc[1].b.set(2, 0x1e); dc[1].c = 0x19;
   setIds.push_back(2);
   setIds.push_back(3);
   setIds.push_back(4);
}

// 0x520ffc (slot 13). Evidence: sources.py PerspectiveCamera: the inlined constructor is the one of SimGui::TSControl (simGuiTSCtrl.cpp):
// viewport 0,0,639,479, world (-320,240)-(320,-240), near 256, far 1e8 (retail constants 0x43800000, 0x4cbebc20).
bool HudMtrDamage::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   damageSfc = GFXBitmap::create(0x40, 0x40, 8);
   damageSfc->attribute |= 1;
   damageSfcMem = deviceManager.getGFXDeviceManager()->createMemSurface(damageSfc);
   dmgFloat2ac = 0.3f;
   dmgFloat2a4 = 1.0f;
   dmgFloat2a8 = 1.0E7f;
   damageCam = new TS::PerspectiveCamera(
      RectI(Point2I(0, 0), Point2I(640 - 1, 480 - 1)),
      RectF(Point2F(-320.0f, 240.0f), Point2F(320.0f, -240.0f)),
      256.0f, 1.0E8f);
   resourceSets[0].size.set(resourceSets[0].res1->getWidth() + 2,
      resourceSets[0].res0->getHeight() + (resourceSets[0].res1->getHeight() + dc[0].b.y) + 2);
   resourceSets[1].size.set(resourceSets[1].res1->getWidth() + 2,
      resourceSets[1].res0->getHeight() + (resourceSets[1].res1->getHeight() + dc[1].b.y) + 2);
   dmgName = SimTagDictionary::getString(manager, dmgTag);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   return true;
}

// 0x521794 (GUESS 0.2: renders the target's shape into damageSfc: a ShapeView::onRender pattern, Tribes fearGuiShapeView.cpp, with the
// camera fitted to the shape's radius and turned round by dmgAngle)
void HudMtrDamage::renderShape(HudVehicle *veh, bool force)
{
   Resource<GFXPalette> &pal = SimGame::get()->getWorld(SimGame::WorldType(2))->getPalette();
   damageSfcMem->setPalette(pal, 0, 0x100, true);
   dmgFlag2da = false;
   DamageShapeQuery q;
   ESShapeInstance *shape;
   TSShapeInstance::Thread *thread;
   if (veh && veh->hasProperty(&q.type) && (shape = q.shape) != 0)
   {
      shape->pushCollisionDetail();
      if (dmgFlag2d8)
         shape->updateDetail();
      else if ((thread = q.thread) != 0)
      {
         int state, seq, trans, fwd, bwd;
         RealF scale, pos;
         thread->getStatus(state, scale, pos, seq, trans, fwd, bwd);
         thread->SetSequence(0, 0.0f, true);
         thread->SetPosition(0.0f);
         shape->updateDetail();
         thread->setStatus(state, scale, pos, seq, trans, fwd, bwd);
      }
      float s = (float)tan(dmgFloat2ac) * dmgFloat2a4;
      damageCam->setWorldViewport(RectF(Point2F(-s, s), Point2F(s, -s)));
      damageCam->setNearDist(dmgFloat2a4);
      damageCam->setFarDist(dmgFloat2a8);
      TMat3F mat;
      mat.identity();
      mat.p = shape->getShape().fCenter;
      damageCam->lock();
      float dist = damageCam->projectionDistance(64.0f, shape->getShape().fRadius);
      mat.p.y = mat.p.y - (dist + shape->getShape().fRadius * 1.3f);
      damageCam->unlock();
      if (dmgFlag2d0)
      {
         dmgAngle += 0.1f;
         if (dmgAngle > 6.283185307179586)
            dmgAngle -= 6.2831855f;
      }
      mat.postRotateX(-0.39f);
      mat.postRotateZ(dmgAngle);
      mat.flags |= TMat3F::Matrix_HasTranslation;
      Point3F lightpos = mat.p;
      mat.inverse();
      damageCam->setTWC(mat);
      damageCam->setScreenViewport(RectI(Point2I(0, 0), Point2I(64, 64)));
      if (!hudLights)
      {
         hudLights = new TS::SceneLighting;
         hudLights->setAmbientIntensity(ColorF(0.7f, 0.7f, 0.7f));
         hudLight = new TS::Light;
         hudLight->setType(TS::Light::LightDirectional);
         hudLight->setIntensity(1.0f, 1.0f, 1.0f);
         hudLights->installLight(hudLight);
      }
      hudLight->setPosition(lightpos);
      hudLight->setAim(Point3F(-(float)sin(dmgAngle + 0.7f), (float)cos(dmgAngle + 0.7f), 0.0f));
      region.setCamera(damageCam);
      hudPoints.reset();
      region.setPointArray(&hudPoints);
      region.setSurface(damageSfcMem);
      region.setLights(hudLights);
      region.lock(0);
      damageSfcMem->draw3DBegin();
      Point3F screen[4];
      screen[0].set(0.0f, 0.0f, 0.0f);
      screen[1].set(64.0f, 0.0f, 0.0f);
      screen[2].set(64.0f, 64.0f, 0.0f);
      screen[3].set(0.0f, 64.0f, 0.0f);
      damageSfcMem->setFillMode(GFX_FILL_CONSTANT);
      damageSfcMem->setHazeSource(GFX_HAZE_NONE);
      damageSfcMem->setShadeSource(GFX_SHADE_NONE);
      damageSfcMem->setAlphaSource(GFX_ALPHA_NONE);
      damageSfcMem->setFillColor(0, 0xFFFFFFFF);
      damageSfcMem->setZTest(GFX_ZWRITE);
      damageSfcMem->addVertex(&screen[0]);
      damageSfcMem->addVertex(&screen[1]);
      damageSfcMem->addVertex(&screen[2]);
      damageSfcMem->addVertex(&screen[3]);
      damageSfcMem->emitPoly();
      damageSfcMem->setZTest(GFX_ZTEST_AND_WRITE);
      shape->useAltMats(force);
      shape->render(region);
      shape->useCurrentMats();
      damageSfcMem->draw3DEnd();
      region.unlock();
      shape->popCollisionDetail();
      dmgFlag2da = true;
      dmgDirty = false;
   }
}

// 0x521678 (slot 14)
void HudMtrDamage::onRemove()
{
   deviceManager.getGFXDeviceManager()->freeMemSurface(damageSfcMem);
   delete damageSfc;
   damageSfc = 0;
   delete damageCam;
   damageCam = 0;
   HudMtrCtrl::onRemove();
}

// 0x522b68 (slot 30)
void HudMtrDamage::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   Point2I p(dc[hudMode].b.x + offset.x, dc[hudMode].b.y + offset.y);
   if (hudSlot77())
   {
      if (mtrInt204 == 1)
         drawFlashIn(sfc, p);
      else
         drawFlashOut(sfc, p);
   }
   else
   {
      HudMtrCtrl::onRender(sfc, offset, updateRect);
      if (mtrFlag1e8 && target)
      {
         hudSlot82();
         if (hudSlot75() && (dmgFlag2d8 || dmgFlag2d0 || dmgDirty))
         {
            dmgPending = true;
            onPreRender();
            sfc->setTextureMap(damageSfc);
            sfc->flushTexture(damageSfc, true);
            sfc->setTextureMap(damageSfc);
         }
         sfc->setFillMode(GFX_FILL_CONSTANT);
         sfc->setHazeSource(GFX_HAZE_NONE);
         sfc->setShadeSource(GFX_SHADE_NONE);
         sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
         sfc->setConstantAlpha(0.7f);
         sfc->drawBitmap2d(resourceSets[hudMode].res1, &p);
         sfc->setAlphaSource(GFX_ALPHA_NONE);
         if (dmgName)
         {
            Control *content = root->getContentControl();
            Point2I ce = content->extent;
            RectI clip(0, 0, ce.x - 1, ce.y - 1);
            sfc->setClipRect(&clip);
            p.set((extent.x >> 1) + offset.x, (offset.y + extent.y - resourceSets[hudMode].res0->getHeight()) - 2);
            int tw = resourceSets[hudMode].res0->getStrWidth(dmgName);
            p.x = p.x - (tw >> 1);
            if (p.x < 0)
               p.x = 0;
            if (ce.x < p.x + tw)
               p.x = ce.x - tw;
            sfc->drawText_p(resourceSets[hudMode].res0, &p, dmgName);
         }
         if (dmgFlag2da)
         {
            p.set(dc[hudMode].a.x + offset.x, dc[hudMode].a.y + offset.y);
            if (hudMode == 1)
               sfc->drawBitmap2d(damageSfc, &p);
            else
            {
               Point2I stretch;
               sfc->drawBitmap2d(damageSfc, &p, &stretch.set(0x20, 0x20));
            }
         }
      }
   }
}

};

// 0x521764 (called by ESMain::onExit 0x401f1a; GUESS name shutdownE is the esMain.cpp one)
void shutdownE()
{
   if (hudLights)
   {
      delete hudLights;
      delete hudLight;
      hudLights = 0;
      hudLight = 0;
   }
}
