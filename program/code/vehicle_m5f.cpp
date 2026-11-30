// Reconstruction (part m5f of the Vehicle file A head, Starsiege-only; retail 1.000 0x4693b8-0x469530: sub_4693b8 (the order marker); lead 2026-11-30). A copy of the functions of
// vehicle_m5.cpp (draft, which holds the bounds, the evidence and the literal table). No literals of its own: code-only part.
// 2026-11-30 (lead): exact through the spellings retail's register use asks for (the PPSC lesson of 2026-11-30 applied to blocker row 15):
// the Tribes inline Sfx::Manager::Play(manager, id) (soundFX.h), `manager == SimGame::get()->getManager(...)` with the manager on the left,
// the file-static inline findPM(SimManager *) of actionCoordinator.cpp/chatScheduler_p*.cpp, and SimObjectTransformEvent ev; ev.tmat = getTransform().
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_m5.h"
#include "soundFX.h"   // Sfx::Manager (was the stand-in EffectManager of the headers)
#include "BayesNet.h"
#include "PlayerManager.h"
#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>
#include "persist.h"
#include "resManager.h"
#include "esNavMarker_p.h"   // ESNavMarker::setEnabled 0x488e48, ESNavMarkerEvent::post 0x489610 (2026-11-30)

void sub_489610(SimManager *m, NavMarker *n, PlayerManager::PlayerRep *client, int a);   // 0x489610 (veh10 GUESS 0.2: sends the marker to a client: an ESNavMarkerEvent)

inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}


// 0x4693b8 (GUESS 0.2): makes the marker object at +0xb1c when there is none (added to the manager), gives it its label and moves it to this vehicle's transform; the position is the given point on the terrain unless `exact`
// is set; `announce` also sends the marker to this vehicle's client
static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // as in actionCoordinator.cpp, chatScheduler_p*.cpp (GUESS: an inline helper)

void Vehicle::sub_4693b8(bool announce, bool exact, Point2F where)
{
   if (!markerB1c)
   {
      markerB1c = new NavMarker;
      manager->addObject((SimObject *)markerB1c);
      deleteNotify((SimObject *)markerB1c);
   }
   sub_4692dc();
   ((ESNavMarker *)markerB1c)->setEnabled(true);   // 0x488e48 (esNavMarker_p3.cpp; was the free stand-in sub_488e48, blocker row 22)
   SimObjectTransformEvent ev;
   ev.tmat = getTransform();
   if (!exact)
   {
      ev.tmat.p.x = where.x;
      ev.tmat.p.y = where.y;
      ev.tmat.p.z = 0;
      SimTerrain *ter = dynamic_cast<SimTerrain *>(manager->findObject(8));
      CollisionSurface info;
      if (ter->getSurfaceInfo(where, &info))
         ev.tmat.p.z = info.position.z;
   }
   ((SimObject *)markerB1c)->processEvent(&ev);
   if (announce)
   {
      ESNavMarkerEvent::post(manager, (ESNavMarker *)markerB1c, &findPM(manager)->findClient(this)->id, true);   // 0x489610 (esNavMarker_p3.cpp; was the free stand-in sub_489610)
   }
}
