// Reconstruction (Starsiege-only; part x1 of the SimCameraFly source, retail 1.000 0x48be4c-0x48c0dc; every name is a GUESS, see simCameraFly_p.h).
// File bounds and evidence: simCameraFly.cpp (camfly, 2026-11-26). This part holds the destructor, processEvent, onAdd and processQuery (all exact; wb_camfly 2026-12-03).
#include "simCameraFly_p.h"
#include "playerPacketStream_p.h"      // PlayerPacketStreamClient
#include <string.h>
#include "simAction.h"
#include "actionCoordinator.h"
#include <math.h>

// 0x48be4c (slot 7)
SimCameraFly::~SimCameraFly()
{
}

static inline void quatFromMat(const RMat3F &m, QuatF &q) { q.set(m); }

// 0x48bea4 (slot 8)
bool SimCameraFly::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x40b:
         return onSimActionEvent(static_cast<const SimActionEvent *>(event));
      case 0x405:
      {
         const SimObjectTransformEvent *e = static_cast<const SimObjectTransformEvent *>(event);
         quatFromMat(e->tmat, ang.q);
         const Point3F &p = e->tmat.p;
         lin.pos = p;
         lin.vel.set(0, 0, 0);
         ang.vel.set(0, 0, 0);
         break;
      }
      case 0x414:
         if (!active)
         {
            loadSae();
            lin.vel.set(0, 0, 0);
            ang.vel.set(0, 0, 0);
            attach((SimObject *)*(const int *)((const char *)event + 0x20));
            active = true;
         }
         Console->setVariable("Camera", getName());
         break;
      case 0x415:
         if (active)
         {
            if (bool(sae))
            {
               SimManager *m = manager;
               ((SimActionHandler *)m->findObject(1))->pop(this, (SimActionMap *)sae);
            }
            active = false;
         }
         break;
      default:
         return false;
   }
   return true;
}

// 0x48c000 (slot 13)
bool SimCameraFly::onAdd()
{
   if (!Parent::onAdd())
      return false;
   addToSet(0x17);
   if (!id)
      manager->assignId(this, 0);
   lastTime = manager->getCurrentTime();
   SimContainer *root = 0;
   root = findObject(manager, 7, root);
   root->addObject(this);
   pm = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   return true;
}

// 0x48c070 (slot 9)
bool SimCameraFly::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x400:
         return onSimCameraQuery(static_cast<SimCameraQuery *>(query));
      case 0x401:
         return onSimObjectTransformQuery(static_cast<SimObjectTransformQuery *>(query));
      case 0x407:
         static_cast<SimCollisionImageQuery *>(query)->count = 1;
         static_cast<SimCollisionImageQuery *>(query)->image[0] = &image;
         image.transform = transform;
         return true;
      case 0x406:
      {
         SimImageTransformQuery *iq = static_cast<SimImageTransformQuery *>(query);
         iq->transform = transform;
         return true;
      }
   }
   return false;
}

