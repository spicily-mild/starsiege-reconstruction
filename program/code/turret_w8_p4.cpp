// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x445fc8 loadFireAI (536 B), turretw8 2026-12-05; the Turret twin of Vehicle::aiSetMountInputs 0x47d2c8, vehicle_p2i.cpp).
// Writes the "Weapon Ready" input (slot +0x18) of mount i: 0 unless the weapon is ready; then the mean of up to five weights (ammo ratio, charge less |range factor|,
// cooldown or projectile-speed term, the cooldown flag). 0x6adbfc is the RTL fabs (progress log); the double constants/literals 1.0f and 0.0f are at 0x4461d8/0x4461dc.
// Names are GUESSES (turret_w8_p.h).
#include "turret_w8_p.h"
#include <math.h>

// 0x445fc8
void Turret::loadFireAI(Weapon *w, int i)
{
   slots[i].ready = 0;
   if (w)
   {
      if (w->isReady())
      {
         int n = 0;
         float sum = 0;
         float range = distanceTo(target);
         float f = 1.0f - range / w->projData->range;
         if (!(range > w->projData->minRange && range <= w->projData->range))
            slots[i].ready = sum;
         else
         {
            if (w->data->useAmmo)
            {
               if (w->ammo == 0)
               {
                  slots[i].ready = sum;
                  return;
               }
               n++;
               sum = (float)w->ammo / w->maxAmmo + sum;
            }
            int reactor = w->data->useAmmo == 0;
            if (reactor)
            {
               if (w->getChargeFraction() == 0.0f)
               {
                  slots[i].ready = sum;
                  return;
               }
               sum = w->getChargeFraction() - fabs(f) + sum;
               n++;
            }
            if (w->data->hasCooldown)
               sum = 1.0f + f + sum;
            else
               sum = w->projSpeed / range + sum;
            n++;
            if (w->data->hasCooldown)
            {
               sum = (1.0f - fabs(f)) * (int)(w->data->hasCooldown ? (w->data->cooldownTime <= w->getManager()->getCurrentTime() - w->cooldownTime) : false) + sum;
               n++;
            }
            sum = sum / n;
            slots[i].ready = sum;
         }
      }
   }
}
