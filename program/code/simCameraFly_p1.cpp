// Reconstruction (Starsiege-only; part 1 of the SimCameraFly source, retail 1.000 0x48c0dc-0x48c330; every name is a GUESS, see simCameraFly_p.h).
// File bounds and evidence: simCameraFly.cpp (camfly, 2026-11-26). This part holds SimCameraFly::onSimCameraQuery (exact since 2026-11-30: the listener call is
// Sfx::Manager::setListenerTransform, was the stand-in listenerSet) and onSimObjectTransformQuery (exact).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraFly_p.h"
#include <string.h>
#include "simAction.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade
#include <math.h>

// 0x48c0dc (GUESS name): the camera query: steps the flight by the time since the last query, then answers with the transform (re-orthonormalised) and the projection
bool SimCameraFly::onSimCameraQuery(SimCameraQuery *query)
{
   float now = manager->getCurrentTime();
   float dt = now - lastTime;
   lastTime = now;
   update(dt);
   query->cameraInfo.fov = 0.6f;
   query->cameraInfo.nearPlane = 0.4f;
   query->cameraInfo.farPlane = SimTerrain::CurrentScopeDistance > 0.0f ? SimTerrain::CurrentScopeDistance : 1e7f;
   query->cameraInfo.tmat = transform;
   query->cameraInfo.tmat.normalize();
   ActionCoordinator::find(manager)->getFade(&query->cameraInfo);
   Sfx::Manager *sfx = Sfx::Manager::find(manager);
   if (sfx)
      sfx->setListenerTransform(query->cameraInfo.tmat, lin.vel);
   return true;
}

// 0x48c300 (GUESS name)
bool SimCameraFly::onSimObjectTransformQuery(SimObjectTransformQuery *query)
{
   TMat3F &tm = query->tmat;
   QuatF *qp = &ang.q;
   const Point3F *pp = &lin.pos;
   tm.p = *pp;
   qp->makeMatrix(&tm);
   tm.flags |= 2;
   return true;
}
