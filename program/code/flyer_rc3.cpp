// Reconstruction (partial file of the Flyer; retail 1.000 0x43fa3c). Names are GUESSES (see flyer_rc.h).
#include "code/flyer_rc.h"

// clamp as an inline function of the file (retail: the argument is copied into a temporary, compares with 1, then with -1)
static inline float clampOne(float x)
{
   return x >= 1.0f ? 1.0f : (x <= -1.0f ? -1.0f : x);
}

// 0x43fa3c (GUESS 0.2: runs the flight model of the current mode, then limits the three inputs to -1..1 and adds a random jitter)
void Flyer::sub_43fa3c()
{
   if (notifyCE4.mode30 == 0)
      sub_43d904();
   else if (notifyCE4.mode30 == 1)
   {
      notifyCE4.pos14 = getTransform().p;
      sub_43d904();
   }
   else if (notifyCE4.mode30 == 2)
      sub_43f9d0();
   vD40.x = clampOne(vD40.x);
   vD40.y = clampOne(vD40.y);
   vD40.z = clampOne(vD40.z);
   vD40.x = vD40.x - (globalRandom.getFloat(0, vCA0.x) + 0.5f * vCA0.x);
   vD40.y = vD40.y - (globalRandom.getFloat(0, vCA0.y) + 0.5f * vCA0.y);
   vD40.z = vD40.z - (globalRandom.getFloat(0, vCA0.z) + 0.5f * vCA0.z);
}
