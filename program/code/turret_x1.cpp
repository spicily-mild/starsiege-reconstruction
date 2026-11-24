// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x4465e4: updateCooldownOk, NOT exact (not in the swaps): 91.7% under -S, retail keeps the loop counter in ecx and the weapon in edx where we use ebx/edi; one variant round).
// All names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x4465e4: per mount, 1.0 when the weapon has no cooldown to wait for, else whether the cooldown is over
void Turret::updateCooldownOk()
{
   for (int i = 0; i < def->mountCount; i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w != 0 && w->data->hasCooldown)
      {
         bool done;
         if (!w->data->hasCooldown)
            done = false;
         else
            done = w->data->cooldownTime <= ((WeaponPeek *)w)->sinceCooldown();
         slots[i].cooldownOk = (float)(int)done;
      }
      else if (w != 0)
         slots[i].cooldownOk = 1.0f;
   }
}

