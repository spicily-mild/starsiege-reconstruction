// Reconstruction (partial file x2, Starsiege-only). Retail 1.000 from 0x4967e0: WeaponArray::selectInitial (141 B)
// Exact function of Weapon_p1.cpp (for loop over the mounts, then the fall-out getCurrent; `int t = g; curGroup = t;` gives the
// retail mov eax,ebx before the store). Evidence and file bounds: Weapon_p1.cpp. Names are GUESSES.
#include "Weapon.h"

// 0x4967e0: the first mount that has a weapon becomes the current one of the first group it belongs to
void WeaponArray::selectInitial()
{
   for (int i = 0; i < mounts.size(); i++)
   {
      if (getWeapon(i) != 0)
      {
         for (int g = 0; g < 3; g++)
         {
            if (getGroup(g)->isMember(i))
            {
               int t = g;
               curGroup = t;
               getGroup(g)->setCurrent(i);
               getGroup(g)->getCurrent();
               return;
            }
         }
      }
   }
   getGroup(curGroup)->getCurrent();
}
