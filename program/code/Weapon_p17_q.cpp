// Reconstruction (part Weapon_p17_q, 152nd we_weapon). Retail 1.000 0x4973fc: WeaponArray::setMultiplier (name GUESS 0.4; switches the ammunition multiplier between 1 and another value).
#include "Weapon.h"
// 0x4973fc: switches the ammunition multiplier between 1 and another value (only from or to 1)
bool WeaponArray::setMultiplier(int m)
{
   if (multiplier == 1 && m != 1)
   {
      for (int i = 0; i < mounts.size(); i++)
         applyMultiplier(m, getWeapon(i));
      multiplier = m;
      return true;
   }
   if (multiplier != 1 && m == 1)
   {
      for (int i = 0; i < mounts.size(); i++)
         removeMultiplier(getWeapon(i));
      multiplier = m;
      return true;
   }
   return false;
}

