// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x44347c onAdd (148 B), 0x443510 onRemove (204 B)). All names are GUESSES (turret_q.h).
// Model: Vehicle::onRemove (vehicle_m5.cpp) lets go of the weapons the same way (an empty WeaponList for a server-held array).
#include "code/turret_q.h"

// 0x44347c (slot 7): joins the cleanup group on a server, makes the WeaponArray (effects at the +0x1024 value), registers it and restores the definition
bool Turret::onAdd()
{
   if (!StaticShape::onAdd())
      return false;
   if (manager->isServer())
      addToSet("MissionCleanupGroup");
   weapons = new WeaponArray;
   weapons->updateEffects(fld_1024);
   manager->addObject(weapons);
   deleteNotify(weapons);
   if (defId > 0)
      setDef(defId);
   return true;
}

// 0x443510 (slot 8): drops the Bayes networks and the weapon array, the definition string
void Turret::onRemove()
{
   if (weapons)
   {
      for (int i = 0; i < def->mountCount; i++)
      {
         delete slots[i].net;
         slots[i].net = 0;
      }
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
   delete [] defString;
   defString = 0;
   StaticShape::onRemove();
}
