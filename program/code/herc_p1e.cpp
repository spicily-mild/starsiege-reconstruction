// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49c148-0x49c3ce: processQuery, onSimCameraQuery since 2026-11-30; loadSoundAnimEvents and its "Herc.sae" literal since 2026-12-05, 185th, with the pin @Herc@3 in tools/communal_pins.txt). A contiguous run of the exact functions of
// herc_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade
#include "simTerrain.h"          // SimTerrain::CurrentScopeDistance (was the stand-in worldFarPlane)

// 0x49c148 (vtable slot 9, retail name Herc::processQuery); the case bodies follow the retail order
bool Herc::processQuery(SimQuery *q)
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
      return sub_4a2c70(q);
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
   return false;
}

// 0x49c204 (processQuery case 0x400, SimCameraQuery): the eye of the vehicle while it is the controlled one
bool Herc::onSimCameraQuery(SimCameraQuery *q)
{
   if (controlled == 0)
      return false;
   stepIfDue();
   sub_4a2f4c();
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

// 0x49c2e0 (vtable slot 66, retail name Vehicle::loadSoundAnimEvents): load the Herc.sae events and register them
void Herc::loadSoundAnimEvents()
{
   if (flag2fd)
      return;
   if (!bool(sae))
      sae = SimResource::get(manager)->load("Herc.sae", true);
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae)   /* was soundAnimRegister */;
   }
   if (manager != SimGame::get()->getManager(SimGame::SERVER))
      ActionCoordinator::find(manager)->cameraState = 0;
}
