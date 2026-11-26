// Reconstruction (partial file p5 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x496e58: WeaponGroup::next, prev
// (work copies of Weapon_p1.cpp's; bounds evidence there). The result is kept in a local before it is stored (retail: mov esi,edx; mov [ecx+0xc],esi).
#include "Weapon.h"

// 0x496e58
int WeaponGroup::next()
{
   int n;
   if (current < 0)
      current = 0;
   for (int k = 1; k <= count; k++)
   {
      if (mask[(current + k) % count])
      {
         n = (current + k) % count;
         current = n;
         return n;
      }
   }
   return current = -1;
}

// 0x496ea4
int WeaponGroup::prev()
{
   if (current < 0)
      current = 0;
   for (int k = 1; k <= count; k++)
   {
      if (mask[(count + current - k) % count])
      {
         int n = (count + current - k) % count;
         current = n;
         return n;
      }
   }
   return current = -1;
}
