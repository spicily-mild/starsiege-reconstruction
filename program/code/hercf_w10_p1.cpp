// Reconstruction (partial file of the Herc float file 2, animation; retail 1.000 0x49f0b0-0x49f1b8 (sub_49f0b0 only)). Names GUESSES (0.3).
#include "hercf_w10_p.h"

float quatHeading(QuatF *q);   // 0x479450 (vehicle_p1.cpp)
extern AnimHandler animHandlers[20];   // retail data 0x6c79b4 (the delinker resolves the extern by address)

void HercF10::sub_49f0b0(int seq)
{
   if (mode == 0 && !disabled)
   {
      if (seq != -1)
         sub_49f208(seq);
      if (av()->timeScale == 0.0f)
         av()->thread->setTimeScale(1.0f);
      else
         av()->thread->setTimeScale(av()->timeScale);
      av()->thread->AdvanceTime(stepDelta);
      if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      {
         sub_4a06f4();
         obj594->animateRoot();
         obj594->updateDetail();
      }
      else
         obj594->animateRoot();
      obj594->fRootDeltaTransform.identity();
   }
}
