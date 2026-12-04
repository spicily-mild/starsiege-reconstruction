// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x43b204-0x43b290: two thread-advance helpers). Names are GUESSES (see flyer_ub.h).
#include "code/flyer_ub.h"

// 0x43b204 (GUESS 0.2: runs the vehicle's own thread forwards or backwards by the step time, by the sign of +0xc90)
void Flyer::sub_43b204()
{
   if (spinC90 < 15.0f)
      thread->setTimeScale(2.0f);
   else
      thread->setTimeScale(-2.0f);
   thread->AdvanceTime(stepDelta);
}

// 0x43b24c (GUESS 0.2: advances the pod threads by the step time; the first numPods words at +0xee8 hold them)
void Flyer::sub_43b24c()
{
   if (flagD68)
      for (int i = 0; i < ((FlyerDef *)def)->numPods; i++)
         if (((TS::ShapeInstance::Thread **)podZero)[i])
            ((TS::ShapeInstance::Thread **)podZero)[i]->AdvanceTime(stepDelta);
}
