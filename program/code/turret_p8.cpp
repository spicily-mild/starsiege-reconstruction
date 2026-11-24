// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x446690-0x446814: reloadStep, allWeaponsIdle, fireMarked).
// All names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x446690 (GUESS name): one step of the reload cycle; true when the caller may go on to pick a new target
bool Turret::reloadStep()
{
   if (orderFlags.test(0x200))
   {
      if (!(bool)timers[4])
         return false;
      orderFlags.clear(0x200);
      weapons->clearAll();
      for (int i = 0; i < def->mountCount; i++)
         sendMount(i, slots[i].id);
      setMaskBits(0x1000000);
      return true;
   }
   if (flagFE0 && allWeaponsIdle())
   {
      timers[4].reset();
      setTarget(0);
      if (flagFE1)
         orderFlags.set(0x200);
      else
         orderFlags.set(0x800);
      return false;
   }
   return true;
}

// 0x446764: true when no mounted weapon is still busy (one that uses ammo and has some, or has a cooldown)
bool Turret::allWeaponsIdle()
{
   for (int i = 0; i < def->mountCount; i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w != 0 && (!w->data->useAmmo || w->ammo != 0))
         return false;
   }
   return true;
}

// 0x4467c4: pull the trigger of every mount marked in firedMask, then update the array
void Turret::fireMarked()
{
   for (int i = 0; i < def->mountCount; i++)
      if ((1 << i) & firedMask)
         weapons->forceTrigger(i);
   firedMask = 0;
   weapons->updateAll();
}

