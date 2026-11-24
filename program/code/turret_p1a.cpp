// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x446414-0x4465e4: fireStep, updateReadiness). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x446414 (GUESS name): when the turret is firing (flag 0x80) and sees its target, every mounted weapon whose Bayes network says so is fired
void Turret::fireStep()
{
   if (orderFlags.test(0x80))
   {
      if (targetVisible())
      {
         updateReadiness();
         updateCooldownOk();
         for (int i = 0; i < def->mountCount; i++)
         {
            Weapon *w = weapons->getWeapon(i);
            if (w != 0 && slots[i].net != 0)
            {
               loadFireAI(w, i);
               slots[i].net->evaluateNetwork();
               if (slots[i].fireProb > 0.5f)
               {
                  weapons->fire(i, (int)this, (int)&slots[i].aim, (int)target, (Point3F *)2);   // Weapon.h declares the parameters in another order: the real one is (i, owner, aim point, target, mode)
                  w->stampCooldown();
                  firedMask |= 1 << i;
                  balanceShots(i);
                  setMaskBits(0x200000);
               }
            }
         }
      }
   }
}

// the Tribes min template shape (reference arguments, the smaller one returned by address; retail picks it through lea of the two stack slots)
inline const float &minF(const float &a, const float &b) { return a < b ? a : b; }

// 0x446524 (GUESS name; the function after fireStep, retail 192 B): per mount, the readiness 0.5 + projectile range / distance to the target, at most 1.0
void Turret::updateReadiness()
{
   float dist = distanceTo(target);
   float range;
   float ratio;
   float one;
   float v;
   float *out;
   int i = 0;
   out = &slots[0].readiness;
   for (; i < def->mountCount; i++, out += 10)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w != 0)
      {
         range = w->projData->range;
         ratio = range / dist;
         one = 1.0f;
         v = ratio + 0.5f;
         *out = minF(one, v);
      }
   }
}
