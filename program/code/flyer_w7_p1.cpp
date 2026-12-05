// Reconstruction (flyerw7 run, part 1; Flyer, Starsiege-only; retail 1.000 0x43b290). Names are GUESSES (see flyer_w7_p.h).
// File bounds of the 1999 Flyer file (evidence, flyerw7): it starts at 0x43b080 (a helper set 0x43b0a0 then the thread helpers), and holds the
// motion helpers up to the Flyer vtable users; the neighbours 0x43b204/0x43b24c, 0x43b4f4, 0x43c3cc, 0x43d630 are swapped.
#include "code/flyer_w7_p.h"
#include "simGame.h"
#include "PlayerManager_p.h"
#include "vehicle_m5.h"

// 0x43b290 (GUESS 0.2: the health of the four pod parts sets the noise amounts vCA0 of the controls (0x43fa3c adds them) and the factor thrustCac)
void Flyer::sub_43b290()
{
   float a, b, c, d;
   if (podPart[0])
      a = podPart[0]->health / podPart[0]->maxHealth;
   else
      a = 1.0f;
   if (podPart[1])
      b = podPart[1]->health / podPart[1]->maxHealth;
   else
      b = 1.0f;
   if (podPart[2])
      c = podPart[2]->health / podPart[2]->maxHealth;
   else
      c = 1.0f;
   if (podPart[3])
      d = podPart[3]->health / podPart[3]->maxHealth;
   else
      d = 1.0f;
   vCA0.x = c * d - a * b;
   if ((c < 0.1f && d < 0.1f) || (a < 0.1f && b < 0.1f))
      vCA0.x = 5.0f * vCA0.x;
   vCA0.y = a * c - b * d;
   if ((a < 0.1f && c < 0.1f) || (b < 0.1f && d < 0.1f))
      vCA0.y = 5.0f * vCA0.y;
   thrustCac = (a + c + b + d) * 0.25f;
   int n = 0;
   if (c < 0.1f)
      n++;
   if (d < 0.1f)
      n++;
   if (a < 0.1f)
      n++;
   if (b < 0.1f)
      n++;
   if (n >= 1)
      thrustCac = 0.5f * thrustCac;
   if (n > 1)
      thrustCac = thrustCac * 0.25f;
   if (partD84) {
      float f = partD84->health / partD84->maxHealth;
      vCA0.z = 0.75f * vCA0.z + shakeRandom.getFloat(-f, f) * 0.25f * 0.25f;
   }
}
