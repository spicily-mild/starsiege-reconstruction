// Reconstruction (partial file of the Herc float file 2, animation; retail 1.000 0x4a02c4, 1,072 B). Names GUESSES (0.3).
// Sets up the animation thread of a freshly created shape instance: saves the instance's root delta transform, creates the thread, fills the
// ten rates (rates[]: 0.3, 1.0, 1.0; sequences 0, 1 and 7 are played over their duration and the root translation's y gives the rate;
// rates[4] and [5] = 8/pi and 4/pi times the duration of sequence 4) and the speed limits (lim[]) from the definition, restores the
// root transform and sets the three animation states to 2 (then restores a received state block when there is one). Herc::sub_4a02c4 (herc_p.h:416).
#include "hercf_w10_p.h"

void Herc::sub_4a02c4()
{
   TMat3F saved = obj594->fRootDeltaTransform;
   ((HercA *)this)->thread = obj594->CreateThread();
   ((HercA *)this)->rates[2] = 0.3f;
   ((HercA *)this)->rates[3] = 1.0f;
   ((HercA *)this)->rates[8] = 1.0f;
   stepDelta = 1.0f;
   ((HercA *)this)->timeScale = 1.0f;
   ((HercV *)this)->inStepCc8 = 0;
   float d0 = obj594->getShape().getSequence(0).fDuration;
   ((HercA *)this)->thread->setTimeScale(1.0f);
   ((HercA *)this)->thread->SetSequence(0, 0.0f, true);
   obj594->fRootDeltaTransform.identity();
   ((HercA *)this)->thread->AdvanceTime(d0);
   ((HercA *)this)->thread->UpdateSubscriberList();
   obj594->animateRoot();
   obj594->updateDetail();
   ((HercA *)this)->rates[0] = d0 / obj594->fRootDeltaTransform.p.y;
   ((HercA *)this)->thread->SetTime(0.0f);

   float d1 = obj594->getShape().getSequence(1).fDuration;
   ((HercA *)this)->thread->setTimeScale(1.0f);
   ((HercA *)this)->thread->SetSequence(1, 0.0f, true);
   obj594->fRootDeltaTransform.identity();
   ((HercA *)this)->thread->AdvanceTime(d1);
   ((HercA *)this)->thread->UpdateSubscriberList();
   obj594->animateRoot();
   obj594->updateDetail();
   ((HercA *)this)->rates[1] = d1 / obj594->fRootDeltaTransform.p.y;
   ((HercA *)this)->thread->SetTime(0.0f);

   float d7 = obj594->getShape().getSequence(7).fDuration;
   ((HercA *)this)->thread->setTimeScale(1.0f);
   ((HercA *)this)->thread->SetSequence(7, 0.0f, true);
   obj594->fRootDeltaTransform.identity();
   ((HercA *)this)->thread->AdvanceTime(d7);
   ((HercA *)this)->thread->UpdateSubscriberList();
   obj594->animateRoot();
   obj594->updateDetail();
   ((HercA *)this)->rates[7] = d7 / obj594->fRootDeltaTransform.p.y;
   ((HercA *)this)->thread->SetTime(0.0f);

   float s4a = obj594->getShape().getSequence(4).fDuration;
   ((HercA *)this)->rates[4] = (8.0L / 3.1415927f) * s4a;
   float s4b = obj594->getShape().getSequence(4).fDuration;
   ((HercA *)this)->rates[5] = (4.0L / 3.1415927f) * s4b;
   obj594->fRootDeltaTransform = saved;
   ((HercA *)this)->thread->SetSequence(2, 0.0f, true);
   ((HercA *)this)->thread->SetPosition(0.0f);
   ((HercA *)this)->thread->UpdateSubscriberList();
   ((HercA *)this)->lim[2] = 0.0f;
   ((HercA *)this)->lim[0] = ((DefV *)def)->f18c;
   ((HercA *)this)->lim[1] = ((DefV *)def)->f190;
   ((HercA *)this)->lim[7] = ((DefV *)def)->f7c;
   obj594->animateRoot();
   obj594->updateDetail();
   unkC50 = unkC54 = unkC58 = 2;
   if (((HercA *)this)->isBit2() && ((HercA *)this)->fC30)
      ((HercF10 *)this)->sub_49f3c8((const AnimBlock *)blockC34);
}
