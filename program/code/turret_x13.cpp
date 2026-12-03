// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x445960 averageAim, 248 B; GUESS name 0.3). Names are GUESSES (wa_turret_p.h).
// Every mount holding a weapon asks Weapon::sub_499204 for an aim point on the target (into the slot's aim); the points are summed into aimAvg,
// divided by their count, and the mean is handed to 0x445a58 (by value).
#include "wa_turret_p.h"

void Turret::averageAim()
{
   aimAvg.set(0.0f, 0.0f, 0.0f);
   int n = 0;
   for (int i = 0; i < def->mountCount; i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w != 0)
      {
         w->sub_499204((Vehicle *)this, (Obj604 *)target, &slots[i].aim, 0, 2);
         n++;
         aimAvg += slots[i].aim;
      }
   }
   if (n != 0)
   {
      aimAvg /= (float)n;
      sub_445a58(aimAvg);
   }
}
