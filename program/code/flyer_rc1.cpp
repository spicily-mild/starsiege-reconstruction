// Reconstruction (partial file of the Flyer; retail 1.000 0x43f948). Names are GUESSES (see flyer_rc.h).
#include "code/flyer_rc.h"

// 0x43f948 (GUESS 0.2: sets the throttle from a speed: scaled by the definition's forward/backward limit, clamped to -1..1)
void Flyer::sub_43f948(float v)
{
   if (v > 0)
   {
      fD4c = v / ((FlyerDef *)def)->f210;
      if (fD4c > 1)
         fD4c = 1;
   }
   else
   {
      fD4c = -v / ((FlyerDef *)def)->f214;
      if (fD4c < -1)
         fD4c = -1;
   }
}
