// Reconstruction (Starsiege-only; partial file p3b of the SimCameraOrbit source, retail 1.000 0x405518-0x4055c8). Its one function is exact (try_func SAME-SHAPE,
// 2026-11-30: the listener call is Sfx::Manager::setListenerTransform (Tribes main.cpp spells it `sfx->setListenerTransform(...)`), was the stand-in listenerSet;
// the far plane is SimTerrain::CurrentScopeDistance, was the stand-in worldFarPlane). Bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade

// 0x405518
bool SimCameraOrbit::onSimCameraQuery(SimCameraQuery *query)
{
   drawHud();
   update();
   query->cameraInfo.fov = 0.8f;
   query->cameraInfo.nearPlane = 0.4f;
   query->cameraInfo.farPlane = SimTerrain::CurrentScopeDistance > 0.0f ? SimTerrain::CurrentScopeDistance : 1e7f;
   query->cameraInfo.tmat = transform;
   ActionCoordinator::find(manager)->getFade(&query->cameraInfo);
   Sfx::Manager *sfx = Sfx::Manager::find(manager);
   if (sfx)
      sfx->setListenerTransform(query->cameraInfo.tmat, Point3F(0, 0, 0));
   return true;
}
