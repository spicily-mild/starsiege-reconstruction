// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x446814: balanceShots, 352 B). Names are GUESSES (turret_p.h; here wa_turret_p.h, a copy with the float at +0xf8c named).
// Mount i: when several mounts hold the same weapon type, and the reload time shared out between them is under the window at +0xf8c, the other
// mounts of that type get their next-fire stamps staggered by that share.
#include "wa_turret_p.h"

void Turret::balanceShots(int i)
{
   Weapon *w = weapons->getWeapon(i);
   int same = 0;
   for (int j = 0; j < def->mountCount; j++)
   {
      Weapon *o = weapons->getWeapon(j);
      if (o != 0 && o->typeId == w->typeId)
         same++;
   }
   if (same > 1)
   {
      float step = w->getReloadTime() / same;
      if (step < shotWindow)
      {
         int j = nextSameWeapon(i);
         float t = manager->getCurrentTime() + step;
         while (j != i)
         {
            w = weapons->getWeapon(j);
            if (w != 0 && w->getReloadTime() != 0.0f)
            {
               ((WeaponPeek *)w)->stampCooldown();
               float stamp = t;
               w->nextFireTime = stamp;
               t += step;
            }
            j = nextSameWeapon(j);
         }
      }
   }
}
