// Reconstruction (part m5e of the Vehicle file A head, Starsiege-only; retail 1.000 0x468690-0x4688fc: setCloaked 0x468690 and setPowered 0x46881c; lead 2026-11-30). A copy of the functions of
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

void sub_489610(SimManager *m, NavMarker *n, PlayerManager::PlayerRep *client, int a);   // 0x489610 (veh10 GUESS 0.2: sends the marker to a client: an ESNavMarkerEvent)

inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}


// 0x468690 (GUESS 0.2): switches the shield-like system at +0x3ac on or off (client: its sounds; server: its own state and a net update), mirrors the choice in flag 0x20 of flags5d4
void Vehicle::setCloaked(bool on)
{
   if (manager == SimGame::get()->getManager(SimGame::SERVER))
   {
      bool cur = isFlag5d4_20();
      if (cur == on)
         return;
      if (!on)
         obj3ac.sub_40f8d4(manager->getCurrentTime());
      else if (!obj3ac.sub_40f734(manager->getCurrentTime()))
         return;
      setMaskBits(0x8000000);
   }
   else
   {
      if (!on && flags5d4.test(0x20) && flags5d0.test(0x40))
         flags5d0.clear(0x40);
      if (isFlagged() && manager)
      {
         if (on && !flags5d4.test(0x20))
            Sfx::Manager::Play(manager, (DWORD) 0x706da);
         else if (!on && flags5d4.test(0x20))
            Sfx::Manager::Play(manager, (DWORD) 0x706da);
      }
      if (image)
         image->flag238 = on;
   }
   flags5d4.set(0x20, on);
   obj3ac.sub_40f814(on, &obj9c8);
}

// 0x46881c (retail name Vehicle::setPowered, slot 57): on a client of a remote vehicle the power sounds, then the flag and the +0x9d0 byte
void Vehicle::setPowered(bool on)
{
   SimManager *m = manager;
   if (m)
   {
      if (m != SimGame::get()->getManager(SimGame::SERVER) && isFlagged() && unk9b8 == 0)
      {
         if (on && !flags5d4.test(0x40))
            Sfx::Manager::Play(manager, (DWORD) 0x706db);
         else if (!on && flags5d4.test(0x40))
            Sfx::Manager::Play(manager, (DWORD) 0x706dc);
      }
   }
   flags5d4.set(0x40, on);
   powered = on;
}
