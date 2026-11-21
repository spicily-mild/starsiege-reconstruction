// Reconstruction (part e of the Vehicle file B, Starsiege-only; retail 1.000 0x47efd4-0x47f0c4: the retreat net evaluation and the out-of-ammo test; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include "BayesNet.h"

// 0x47efd4 (GUESS name Vehicle::aiEvaluateRetreat): evaluates the retreat net
void Vehicle::aiEvaluateRetreat()
{
   if (netRetreat)
      netRetreat->evaluateNetwork();
}

// 0x47efe8 (GUESS name Vehicle::aiOutOfAmmo): true when every weapon that uses ammunition has none left (flags750 bit 0x2000000 follows it); the first
// time it is true a sound is played and flags5d8 bit 0x1000 is set
bool Vehicle::aiOutOfAmmo()
{
   if (weapons == 0)
      return true;
   bool empty = true;
   for (int i = 0; empty && i < weapons->mounts.size(); i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w)
      {
         if (w->data->useAmmo)
            empty = (w->ammo == 0);
         else
            empty = false;
      }
   }
   flags750.set(0x2000000, empty);
   if (empty && !flags5d8.test(0x1000))
   {
      flags5d8.set(0x1000);
      playOrderSound(0x29, 2, 1.0f, 0, 0);
   }
   return empty;
}
