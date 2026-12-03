// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x438dc8: processQuery case 0x400, SimCameraQuery). Names are GUESSES (see flyer_rb.h).
#include "code/flyer_rb.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade
#include "simTerrain.h"          // SimTerrain::CurrentScopeDistance

// 0x438dc8 (twin of Tank::onSimCameraQuery 0x430730): the eye of the vehicle while it is the controlled one
bool Flyer::sub_438dc8(SimCameraQuery *q)
{
   if (!controlled)
      return false;
   stepIfDue();
   sub_4394a8();
   q->cameraInfo.fov = sub_471734();
   q->cameraInfo.nearPlane = controlled ? 0.4f : 1.0f;
   q->cameraInfo.farPlane = SimTerrain::CurrentScopeDistance > 0.0f ? SimTerrain::CurrentScopeDistance : 1e7f;
   q->cameraInfo.tmat = xform2;
   ActionCoordinator::find(manager)->getFade(&q->cameraInfo);
   Sfx::Manager *sfx = Sfx::Manager::find(manager);
   if (sfx)
      sfx->setListenerTransform(q->cameraInfo.tmat, Point3F(0, 0, 0));
   return true;
}
