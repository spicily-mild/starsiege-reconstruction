// LEAD 2026-12-03 (150th): NOT swappable as written. The relink showed retail 0x4052e5 references 0x40764c = the type descriptor of
// Vehicle (tables/rtti_classes_retail.csv), not SimMovement 0x4075e8: the cast below IS to Vehicle, as the parked p9 has it; the strict
// compare masks fixup targets and could not see it. The part still waits on the communal pins of the Vehicle cast (trap 18).
// Reconstruction (Starsiege-only; partial file p9 of the SimCameraOrbit source, retail 1.000 0x404fd0-0x4053d4: onAdd, onRemove, onDeleteNotify,
// onSimActionEvent, all exact; lead 2026-11-30). It replaces p2 (0x405090-0x405174, kept as a file, its swaps line removed): the run owns the pooled
// literals "SimCameraOrbit::maxDist" 0x6b508d, "%s", "" that start mid-dword (the mid-dword _DATA device, docs/HARNESS.md).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>
#include <simMovement.h>   // b_camorbit 2026-12-03: the cast below is to SimMovement (retail descriptor 0x4075e8, as p8), not Vehicle
// the real classes the camera uses (W-049, 2026-11-28: were stand-ins in simCameraOrbit.h)
#include "vehicle_p.h"
#include "hudManager_p.h"
#include "PlayerManager.h"
#include "playerPacketStream_p.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)

// 0x404fd0 (slot 13)
bool SimCameraOrbit::onAdd()
{
   if (!Parent::onAdd())
      return false;
   addToSet(0x17);
   if (!id)
      manager->assignId(this, 0);
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   root->addObject(this);
   lastTime = manager->getCurrentTime();
   maxDist = Console->getFloatVariable("SimCameraOrbit::maxDist", 200.0f);
   minDist = 0;
   pm = manager->findObject(0x27c);
   if (pm)
      observer = ((PlayerPacketStreamClient *)pm)->isPlayback();
   return true;
}


// 0x405090 (slot 14)
void SimCameraOrbit::onRemove()
{
   if (target)
      clearNotify(target);
   if (target2)
      clearNotify(target2);
   Parent::onRemove();
}

// 0x4050c4 (slot 18)
void SimCameraOrbit::onDeleteNotify(SimObject *object)
{
   if (object == target)
   {
      target = 0;
      if (!isRemoved())
      {
         if (hasSaved)
         {
            clearNotify(savedTarget);
            restoreTarget(savedTarget, savedAngles.x, savedAngles.y, savedAngles.z);
            hasSaved = false;
            savedTarget = 0;
         }
         else
            nextTarget(1);
      }
   }
   if (object == target2)
      target2 = 0;
   if (hasSaved && object == savedTarget)
   {
      hasSaved = false;
      savedTarget = 0;
   }
}

// 0x405174 (GUESS name): the action events (input bindings) of the orbit camera: the axes, the target cycling, zoom
bool SimCameraOrbit::onSimActionEvent(const SimActionEvent *event)
{
   if (hasSaved)
      return false;
   switch (event->action)
   {
      case 0x7a12e:
      case 0x7a134:
         if (!rightHeld)
            axisSet(&axisA, event->device, event->fValue);
         break;
      case 0x7a131:
         if (event->fValue > 0.05f || event->fValue < -0.05f)
            zoomOn = false;
         if (!zoomOn)
            axisSet(&axisB, event->device, event->fValue);
         break;
      case 0x7a132:
         if (event->fValue > 0.05f || event->fValue < -0.05f)
            zoomOn = true;
         if (zoomOn)
            axisSet(&axisB, event->device, event->fValue);
         break;
      case 0x7a130:
         if (rightHeld)
            axisSet(&axisA, event->device, -event->fValue);
         else
            axisSet(&axisC, event->device, event->fValue);
         break;
      case 0x7a12a:
      case 0x7a12b:
      {
         PlayerManager *pmgr = (PlayerManager *)manager->findObject(0x273);
         SimMovement *v = dynamic_cast<SimMovement *>(target);   // was Vehicle: pulled @$xt$7Vehicle etc. (456 B of communals, trap 18); retail SimMovement as restoreTarget
         if (pmgr && v)
         {
            PlayerManager::PlayerRep *rep = pmgr->findClient(*(int *)((char *)v + 0x314));
            if (rep)
               Console->printf("%s", rep->name);
            else
               Console->printf("");
         }
         break;
      }
      case 0x7a169:
         nextTarget(-1);
         break;
      case 0x7a168:
         nextTarget(1);
         break;
      case 0x7a1a4:
         if (event->fValue == 0.0f)
         {
            rightHeld = false;
            axisA.sub_4843b0(0, 0.25f);
         }
         else
         {
            rightHeld = true;
            axisC.sub_4843b0(0, 0.25f);
         }
         break;
      default:
         return false;
   }
   return true;
}
