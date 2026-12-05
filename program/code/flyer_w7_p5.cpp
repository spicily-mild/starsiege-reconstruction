// Reconstruction (flyerw7 run, part 5, DRAFT not swapped; Flyer, Starsiege-only; retail 1.000 0x43c148). Names are GUESSES (see flyer_w7_p.h).
// File bounds of the 1999 Flyer file (evidence, flyerw7): it starts at 0x43b080 (a helper set 0x43b0a0 then the thread helpers), and holds the
// motion helpers up to the Flyer vtable users; the neighbours 0x43b204/0x43b24c, 0x43b4f4, 0x43c3cc, 0x43d630 are swapped.
#include "code/flyer_w7_p.h"
#include "simGame.h"

// the clamp as an inline function of the file (retail copies both arguments into temporaries)
static inline float clampSym(float v, float lim)
{
   if (v < lim) {
      return (-lim >= v) ? -lim : v;
   }
   return lim;
}

// 0x43c148 (GUESS 0.2: the ghost's motion step: integrate, put the vehicle there (or post message event 1 while inStepC88), then ease the two aim angles
// aimVec.x and aimVec.z towards the targets tgtC6c / tgtC70 at the rates v74 and clamp them to the limits v450)
void Flyer::sub_43c148()
{
   setTimeSlice(stepDelta);
   updateMovement(&xform);
   if (inStepC88) {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->message = 1;
      postCurrentEvent(ev);
   } else
      setPosition(xform, true);
   if (flags5d8.test(1)) {
      bool b = isFlag10() || flag2fd;
      if (!b)
         return;
   }
   aimVec.x = stepDelta * v74.x + aimVec.x;
   if ((v74.x > 0.0f && aimVec.x >= tgtC6c) || (v74.x < 0.0f && aimVec.x <= tgtC6c)) {
      aimVec.x = tgtC6c;
      v74.x = 0;
   }
   aimVec.x = clampSym(aimVec.x, v450.x);
   aimVec.z = stepDelta * v74.y + aimVec.z;
   if ((v74.y > 0.0f && aimVec.z >= tgtC70) || (v74.y < 0.0f && aimVec.z <= tgtC70)) {
      aimVec.z = tgtC70;
      v74.y = 0;
   }
   aimVec.z = clampSym(aimVec.z, v450.z);
}
