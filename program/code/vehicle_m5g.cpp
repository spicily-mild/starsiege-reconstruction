// Reconstruction (part m5g of the Vehicle file A head, Starsiege-only; retail 1.000 0x46a4fc-0x46a71c: onRemove, onGroupAdd; lead 2026-11-29). A copy of the functions of
// vehicle_m5.cpp (draft, which holds the bounds, the evidence and the literal table). Own literals 0x6c5c77-0x6c5cb8 ("GhostGroup" ... focusCamera("player");, all onGroupAdd's by xref.py;
// onRemove has none): the run starts mid-dword (0x6c5c77, after 0x469fa0's "orbitCamera") and ends on a dword (0x6c5cb8 "Camera" is 0x46a88c's): the mid-dword device (HARNESS.md).
// Spellings (quirk C98): Sfx::Manager::find(manager) without a local manager (onRemove), `manager != SimGame::get()->getManager(...)` with the manager on the left (onGroupAdd).
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_m5.h"
#include "soundFX.h"   // Sfx::Manager (was the stand-in EffectManager of the headers)
#include "BayesNet.h"
#include "PlayerManager.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c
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

// 0x46a4fc (retail name Vehicle::onRemove, slot 4): lets go of the weapons (a server removes them through an empty list), the child part, the name, the team marker, the effect handle and the marker object
void Vehicle::onRemove()
{
   sub_46fe20();
   if (weapons)
   {
      clearNotify(weapons);
      if (weapons->getManager())
      {
         WeaponList wl;
         memset(&wl, 0, 13);
         wl.count = (char)weapons->mounts.size();
         weapons->applyList(&wl);
         weapons->deleteObject();
      }
      else
         delete weapons;
      weapons = 0;
   }
   if (part69c)
      clearNotify((SimObject *)part69c);
   part69c = 0;
   delete [] (char *)name59c;   // retail 0x46a59a calls operator delete[] 0x44854c (multi_resolve.py, 2026-11-29)
   name59c = 0;
   if (flag20b)
      removeFromSet(0xe);
   delete marker218;
   marker218 = 0;
   if (markerB1c)
      manager->deleteObject((SimObject *)markerB1c);
   if (effectHandle5c0)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);
      if (fx)
      {
         fx->selectHandle((SFX_HANDLE) effectHandle5c0);
         fx->stop();
         fx->release();
      }
      effectHandle5c0 = 0;
   }
   if (gSaveGame.flag16f0 && controlType == 0x801)   // 0x74d85c (was the stand-in hudExtra)
      sub_42d8b8();
   SimContainer::onRemove();
}

// 0x46a654 (retail name Vehicle::onGroupAdd, slot 6): on a client, a remote-controlled vehicle that is a ghost becomes "player" (the former one "oldPlayer") and the camera is focused on it
void Vehicle::onGroupAdd()
{
   if (isFlagged())
   {
      if (manager != SimGame::get()->getManager(SimGame::SERVER) && isGhost())
      {
         SimGroup *ghosts = (SimGroup *)manager->findObject("GhostGroup");
         SimObject *old = manager->findObject("player");
         if (!old && ghosts)
            old = ghosts->findObject("player");
         if (old)
            old->assignName("oldPlayer");
         assignName("player");
         ((ActionCoordinator *)manager->findObject(ActionCoordinatorId))->onGameStart();
         Console->evaluate("focusCamera(\"player\");", false, 0, 0);
      }
   }
}

