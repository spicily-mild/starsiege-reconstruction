// Reconstruction (partial file x1, Starsiege-only). Retail 1.000 from 0x496ce4: WeaponArray::anyCooldownReady (126 B)
// Exact function of Weapon_p1.cpp (a for loop with the bound tested at the bottom; the earlier do/while spelling gave 78%).
// Evidence and file bounds: Weapon_p1.cpp. Names are GUESSES.
#include "Weapon.h"

// 0x496ce4
bool WeaponArray::anyCooldownReady()
{
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = getWeapon(i);
      if (w && w->data->hasCooldown)
      {
         if (w->cooldownReady())
            return true;
      }
   }
   return false;
}
