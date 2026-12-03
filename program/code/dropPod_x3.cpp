// Reconstruction (wb_droppod 2026-12-03): retail 1.000 0x4ae1b4 DropPod::onTrigger (GUESS name), from draft wa_droppod_x3.cpp.
#include "code/dropPod_p.h"
#include "simGame.h"
#include "simExplosion.h"
#include "simEv.h"

bool DropPod::onTrigger()
{
   advance(false);
   if (flagA && !flagB)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      {
         SimExplosion *ex = new SimExplosion(0x55c79, -1);
         ex->setPosition(startPos);
         manager->addObject(ex);
      }
      if (polledSet)
      {
         SimObjectTransformEvent ev;
         ev.tmat = polledSet->transform;
         ev.tmat.p = startPos;
         polledSet->processEvent(&ev);
         BitSet32 t = polledSet->getType();
         if (t & 0x8000)
         {
            BitSet32 &st = polledSet->state;
            st &= ~0x10u;
         }
      }
      flagB = true;
   }
   if (arrived)
      deleteObject();
   return true;
}
