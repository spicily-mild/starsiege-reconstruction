// Reconstruction (part m3d of the Vehicle file A between 0x46d6c4 and 0x4701c4, Starsiege-only; retail 1.000 0x46fe20-0x4701c4: sub_46fe20, sub_46fe98, sub_46ff84; literals start mid-dword at 0x6c5e9b (harness: mid-dword _DATA, docs/HARNESS.md); matcher veh8). A copy of the functions of vehicle_m3.cpp (draft, which holds the
// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h, vehicle_m2.h and vehicle_m3.h.
#include "vehicle_m3.h"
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
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (was the stand-in hudExtra)
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>

// 0x46fe20 (GUESS 0.3): on a machine other than the server's, for the vehicle of the local client without AI pilot (flag +0x9b8 clear): writes the sensor settings to the console variables $hudPref::sensorActive and ::sensorRange, then the weapon groups
void Vehicle::sub_46fe20()
{
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && !gSaveGame.flag16f0)
   {
      if (manager->getId() == controlType && !unk9b8)
      {
         Console->setIntVariable("$hudPref::sensorActive", sensor.sub_54d5d0());
         Console->setFloatVariable("$hudPref::sensorRange", sensor.sensorRange);
         sub_46fe98();
      }
   }
}

// 0x46fe98 (GUESS 0.3): for each of the 4 weapon groups writes $hudPref::weaponGroup%dSelected (the current mount), ...%dMode and, except for the 4th group, one ...%dWeapon%d flag per mount; finally $hudPref::weaponGroup (the current group)
void Vehicle::sub_46fe98()
{
   if (weapons)
   {
      int g;
      for (g = 0; g <= 3; g++)
      {
         WeaponGroup *grp = weapons->getGroup(g);
         if (grp)
         {
            char name[80];
            sprintf(name, "$hudPref::weaponGroup%dSelected", g);
            Console->setIntVariable(name, grp->getCurrent());
            sprintf(name, "$hudPref::weaponGroup%dMode", g);
            Console->setIntVariable(name, grp->mode);
            if (g != 3)
            {
               for (int i = 0; i < weapons->mounts.size(); i++)
               {
                  sprintf(name, "$hudPref::weaponGroup%dWeapon%d", g, i);
                  Console->setBoolVariable(name, grp->isMember(i));
               }
            }
         }
      }
      Console->setIntVariable("$hudPref::weaponGroup", weapons->curGroup);
   }
}

// 0x46ff84 (GUESS 0.3): the reverse of sub_46fe20: on a machine other than the server's, for the vehicle of the local client without AI pilot, reads the $hudPref:: variables back into the sensor and the weapon groups (the sensor range is clamped to 0.01..1); then a ghost that is flagged (isFlagged) and has exactly two mounts is sent the weapon command 0x7a126 once
void Vehicle::sub_46ff84()
{
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && !gSaveGame.flag16f0)
   {
      if (manager->getId() == controlType && !unk9b8)
      {
         sensor.sub_54d5bc(Console->getIntVariable("$hudPref::sensorActive", 0));
         float range = Console->getFloatVariable("$hudPref::sensorRange", 1.0f);
         sensor.sensorRange = max(0.01f, min(range, 1.0f));
         if (weapons)
         {
            int g;
            for (g = 0; g <= 3; g++)
            {
               WeaponGroup *grp = weapons->getGroup(g);
               if (grp)
               {
                  char name[80];
                  sprintf(name, "$hudPref::weaponGroup%dSelected", g);
                  grp->setCurrent(Console->getIntVariable(name, 0));
                  sprintf(name, "$hudPref::weaponGroup%dMode", g);
                  grp->mode = Console->getIntVariable(name, 0);
                  if (g != 3)
                  {
                     for (int i = 0; i < weapons->mounts.size(); i++)
                     {
                        sprintf(name, "$hudPref::weaponGroup%dWeapon%d", g, i);
                        grp->setMember(i, Console->getBoolVariable(name, true));
                     }
                  }
               }
            }
            weapons->curGroup = Console->getIntVariable("$hudPref::weaponGroup", 0);
         }
      }
   }
   if (isGhost() && (gSaveGame.flag16f0 || !unk6c5b1c) && isFlagged())
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager && weapons && weapons->mounts.size() == 2)
      {
         weapons->command(0x7a126, 1.0f);
         unk6c5b1c = true;
      }
   }
}
