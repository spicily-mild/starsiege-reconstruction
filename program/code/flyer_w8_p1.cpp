// Reconstruction (flyerw8 run, part 1; Flyer, Starsiege-only; retail 1.000 0x43cce8). Names are GUESSES (see flyer_w8_p.h).
// File bounds (evidence, flyerw8): the 1999 Flyer file starts at 0x43b080 (a helper set 0x43b0a0, the thread helpers 0x43b204/0x43b24c) and holds the
// motion functions up to the Flyer vtable users; swapped neighbours 0x43b4f4, 0x43c3cc, 0x43d630 sit inside, so the file runs past the brief's range.
#include "code/flyer_w8_p.h"

// 0x43cce8 (GUESS 0.2: the ghost step when flagC41 is clear: blend the velocities towards the recorded targets between prevStep and lastStep)
void Flyer::sub_43cce8()
{
   if (lastStep > fC48) {
      if (prevStep < fC48) {
         float f = 1.0f / stepDelta;
         float a = (fC48 - prevStep) * f;
         float b = (lastStep - fC48) * f;
         lVelocity.x = lVelocity.x * a + lvTgtC50.x * b;
         lVelocity.y = lVelocity.y * a + lvTgtC50.y * b;
         lVelocity.z = lVelocity.z * a + lvTgtC50.z * b;
         if (!isFlagged() || (flagC68 | flag2fd) || flagD5c) {
            aVelocity.x = aVelocity.x * a + avTgtC5c.x * b;
            aVelocity.y = aVelocity.y * a + avTgtC5c.y * b;
            aVelocity.z = aVelocity.z * a + avTgtC5c.z * b;
         }
      } else {
         lVelocity = lvTgtC50;
         if (!isFlagged() || (flagC68 | flag2fd) || flagD5c)
            aVelocity = avTgtC5c;
      }
   }
}
