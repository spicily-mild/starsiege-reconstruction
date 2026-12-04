// DRAFT (not a part; strict 99.4% by try_func.py, -S REGISTERS-ONLY): HudMtrDamage::renderShape 0x521794, 5000 B. Variant of the renderShape in
// simGuiHudDamage.cpp with the forms that closed the size gap (4-float RectF ctor, RectI(0,0,64,64), the projectionDistance call not stored
// in a local, `Point3F lightpos; lightpos = mat.p;`). What differs: retail's getStatus argument pushes start in eax, ours in edx (register order only).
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

extern TS::SceneLighting *hudLights;   // 0x6de864
extern TS::Light *hudLight;            // 0x6de868
extern TS::PointArray hudPoints;           // 0x72b408 (static ctor/dtor 0x5232dc/0x5232e8; the points of renderShape's region)

namespace SimGui
{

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
      damageCam->setWorldViewport(RectF(-s, s, s, -s));
      damageCam->setNearDist(dmgFloat2a4);
      damageCam->setFarDist(dmgFloat2a8);
      TMat3F mat;
      mat.identity();
      mat.p = shape->getShape().fCenter;
      damageCam->lock();
      mat.p.y = mat.p.y - (damageCam->projectionDistance(64.0f, shape->getShape().fRadius) + shape->getShape().fRadius * 1.3f);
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
      Point3F lightpos;
      lightpos = mat.p;
      mat.inverse();
      damageCam->setTWC(mat);
      damageCam->setScreenViewport(RectI(0, 0, 64, 64));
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
};
