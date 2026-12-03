// Reconstruction (wb_droppod 2026-12-03): retail 1.000 0x4add4c DropPod::onAdd and 0x4adf54 DropPod::onRemove (from draft wa_droppod_x4.cpp), from draft wa_droppod_x5.cpp. Spellings that moved it to exact: dir.normalize() (Point3F), BitSet32::set(0x10, true),
// lastTime = lastAnimTime = t, and `manager == getManager(SERVER)` for the second test.
#include "code/dropPod_p.h"
#include "fxRenderImage.h"
#include "simGame.h"
#include "forceScopeHandler_p.h"
#include <simMovement.h>

extern Point3F dropPodDefaultDir;   // 0x6c9400 (GUESS name 0.2)

bool DropPod::onAdd()
{
   if (!SimNetObject::onAdd())
      return false;
   netFlags.clear(ScopeAlways);
   netFlags.set(Ghostable);
   flag125 = arrived = flagA = flagB = false;
   if (hasEndPos)
   {
      dir = startPos - endPos;
      dir.normalize();
   }
   else
      dir = dropPodDefaultDir;
   if (id == 0)
      manager->assignId(this, 0);
   addToSet(0xc);
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      addToSet(0xd);
   if (manager == SimGame::get()->getManager(SimGame::SERVER))
   {
      ForceScopeHandler::find(manager)->addSquadMember((Vehicle *) this, 600.0f);
      if (carriedName)
      {
         polledSet = (DropPodPolled *) dynamic_cast<SimMovement *>(manager->findObject(carriedName));
         if (polledSet)
         {
            deleteNotify(polledSet);
            BitSet32 t = polledSet->getType();
            if (t & 0x8000)
            {
               BitSet32 &st = polledSet->state;
               st.set(0x10, true);
            }
         }
      }
      else
         polledSet = 0;
   }
   lastTime = lastAnimTime = manager->getCurrentTime();
   return true;
}

void DropPod::onRemove()
{
   delete image.translucentShape;
   image.translucentShape = 0;
   image.translucentThread = 0;
   delete image.nonTranslucentShape;
   image.nonTranslucentShape = 0;
   image.nonTranslucentThread = 0;
   delete [] carriedName;   // retail 0x4adfa4 calls operator delete[] 0x44854c (was `delete`, which linked to 0x448508; 2026-12-03)
   carriedName = 0;
   SimNetObject::onRemove();
}
