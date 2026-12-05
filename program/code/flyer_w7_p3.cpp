// Reconstruction (flyerw7 run, part 3; Flyer, Starsiege-only; retail 1.000 0x43bfec). Names are GUESSES (see flyer_w7_p.h).
// File bounds of the 1999 Flyer file (evidence, flyerw7): it starts at 0x43b080 (a helper set 0x43b0a0 then the thread helpers), and holds the
// motion helpers up to the Flyer vtable users; the neighbours 0x43b204/0x43b24c, 0x43b4f4, 0x43c3cc, 0x43d630 are swapped.
#include "code/flyer_w7_p.h"
#include "simGame.h"

extern void vehicleServerInit(Vehicle *v);                  // 0x46cdc0 (as flyer_rb4.cpp)


// 0x43bfec (GUESS 0.2: the server's motion step: gravity unless a force of kind 1 holds the vehicle, integrate, put the vehicle there by stepPosition,
// clear the velocity when it came to rest, and send it back to its drop point when it left the +-22000 m world)
void Flyer::sub_43bfec()
{
   setTimeSlice(stepDelta);
   updateLinearVelocity();
   if (!isForceActive(1))
      lVelocity.z = lVelocity.z - 9.8f * stepDelta;
   updatePosition(lVelocity, &xform);
   updateRotation(&xform);
   flagD5c = 0;
   stepPosition(xform, 0.1f, 5.0f);
   xform = getTransform();
   flagC8c = isAtRest();
   if (flagC8c) {
      lVelocity.set(0, 0, 0);
      flagD68 = 0;
   }
   if (xform.p.x < -22000.0f || xform.p.x > 22000.0f || xform.p.y < -22000.0f || xform.p.y > 22000.0f) {
      unk42c = -2;
      vehicleServerInit(this);
   }
}
