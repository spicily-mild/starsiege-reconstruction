// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x439438: the aim step). Names are GUESSES (see flyer_ub.h).
#include "code/flyer_ub.h"

extern void vehicleAimStep(Vehicle *v);                    // 0x470894 (GUESS 0.2; as herc_p1a.cpp)

// 0x439438 (GUESS 0.2: runs the vehicle aim step with v450 cleared when there is no target object or no aim flag, then puts v450 back; called by tick)
void Flyer::sub_439438()
{
   Point3F saved = v450;
   if (!unk604 || !aimBlock.d6a)
   {
      v450.set(0.0f, 0.0f, 0.0f);
   }
   vehicleAimStep(this);
   v450 = saved;
}
