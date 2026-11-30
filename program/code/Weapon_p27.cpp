// Reconstruction (partial file p27, Starsiege-only; NOT swapped). Retail 1.000 0x49a310-0x49a5f0: WeaponEffectList::update (Weapon file B).
// Functional: funcdiff -S says identical after normalisation; strict it differs in 9 bytes: retail keeps the bool of the length test in dl
// (setb dl) and the final lastTime copy goes through ecx, ours uses al / edx. Rounds: try_variants x5 (if/ternary/inline bool, root
// before/after lenSq, Point3F::len/lenSq inline, m_sqrtf, literal spellings of 4/3: (4.0L/3.0L) gives the right mantissa, 1.333...L does
// not) and one cpp_permuter run (killed after 10+ minutes with no result). Names are GUESSES (0.3); see Weapon_p25.cpp.
#include "Weapon.h"
#include <m_random.h>
#include <m_base.h>

extern Random weaponEffectRng;   // 0x7204c4 (GUESS name 0.3)

// 0x49a310
void WeaponEffectList::update()
{
   float now = manager->getCurrentTime();
   float dt;
   if (now > nextTime)
      dt = nextTime - lastTime;
   else
      dt = manager->getCurrentTime() - lastTime;
   jitter[0] += drift[0] * dt;
   jitter[1] += drift[1] * dt;
   jitter[2] += drift[2] * dt;
   jitter[3] += drift[3] * dt;
   if (now > nextTime)
   {
      drift[0] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
      drift[1] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
      drift[2] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
      drift[3] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
      switch (weaponEffectRng.getInt(0, 5))
      {
      case 0: drift[1] = -1.0f; break;
      case 1: drift[1] = 1.0f; break;
      case 2: drift[2] = -1.0f; break;
      case 3: drift[2] = 1.0f; break;
      case 4: drift[3] = -1.0f; break;
      case 5: drift[3] = 1.0f; break;
      }
      drift[0] -= jitter[0];
      drift[1] -= jitter[1];
      drift[2] -= jitter[2];
      drift[3] -= jitter[3];
      float lenSq = drift[1] * drift[1] + drift[2] * drift[2] + drift[3] * drift[3];
      float root = m_sqrt(lenSq);
      float len = (4.0L / 3.0L) * root;
      bool tiny = len * len < 1.0e-12f;
      float scale = tiny ? 0.0f : 1.0f / len;
      drift[0] *= scale;
      drift[1] *= scale;
      drift[2] *= scale;
      drift[3] *= scale;
      nextTime = now + len;
   }
   lastTime = now;
}
