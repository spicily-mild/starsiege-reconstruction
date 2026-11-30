// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x430674-0x43080c: processQuery, onSimCameraQuery since 2026-11-30). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade
#include "simTerrain.h"          // SimTerrain::CurrentScopeDistance (was the stand-in worldFarPlane)

// 0x430674 (vtable slot 9): the case bodies follow the retail order (0x402, 0x401, 0x495, 0x400, 0x492, 0x406)
bool Tank::processQuery(SimQuery *q)
{
   if (isRemoved())
      return false;
   switch (q->type)
   {
   case SimRenderQueryImageType:
      return onSimRenderQueryImage((SimRenderQueryImage *)q);
   case SimObjectTransformQueryType:
      return onSimObjectTransformQuery(q);
   case 0x495:
      return sub_432a80(q);
   case SimCameraQueryType:
      return onSimCameraQuery((SimCameraQuery *)q);
   case 0x492:
      setMaskBits(0x80);
      return weapons->processQuery(q);
   case SimImageTransformQueryType:
      {
         SimImageTransformQuery *iq = (SimImageTransformQuery *)q;
         iq->transform = getTransform();
      }
      break;
   default:
      return Vehicle::processQuery(q);
   }
   return true;
}

// 0x430730 (processQuery case 0x400, SimCameraQuery): the eye of the vehicle while it is the controlled one
bool Tank::onSimCameraQuery(SimCameraQuery *q)
{
   if (!controlled)
      return false;
   stepIfDue();
   sub_431064();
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
