// Reconstruction (partial file x3, Starsiege-only). Retail 1.000 from 0x497230: WeaponArray::updateEffects (224 B)
// Exact function of Weapon_p1.cpp: the test against 1.0 is Tribes' inline IsEqual(arg, 1.0f) (types.h: a*a < equal*equal with the default
// EQUAL_F); the hand-written `d * d < 1e-12f` gave the bool in al instead of dl (91%). Evidence and bounds: Weapon_p1.cpp. Names are GUESSES.
#include "Weapon.h"

// 0x497230: switch the muzzle-flash/effect list of the array (arg near 1.0: drop it; else create it on demand and pass the value on)
void WeaponArray::updateEffects(float arg)   // (was (int, int, float), W-060: the callers load no edx/ecx)
{
   if (IsEqual(arg, 1.0f))
   {
      delete effects;
      effects = 0;
   }
   else
   {
      if (effects == 0)
      {
         effects = new WeaponEffectList;
         for (int i = 0; i < mounts.size(); i++)
         {
            Weapon *w = getWeapon(i);
            if (w)
               w->setEffectList(effects);
         }
      }
      effects->init(manager, arg);
   }
}
