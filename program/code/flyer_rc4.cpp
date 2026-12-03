// Reconstruction (partial file of the Flyer; retail 1.000 0x43ceb4). Names are GUESSES (see flyer_rc.h).
#include "code/flyer_rc.h"

// DIFF 92.2% (try_func), not swapped: retail's `b` of the tail test sits in ecx with a `jne T / mov ecx,1` shape (tried: b=true/else b=false 87.9%, if/else on !a && !c 86.4%, ternary 92.2%).
// 0x43ceb4 (GUESS 0.1: restart the vehicle from its recorded state: remember the time, put it at the recorded position/heading with no velocity)
void Flyer::sub_43ceb4()
{
   fC4c = fB3c;
   fC48 = manager->getCurrentTime();
   lastStep = fC48;
   prevStep = fC48;
   if (isFlagged() && !flagD5c)
   {
      xform.p = recB58;
      setPosition(xform, true);
      lVelocity.set(0, 0, 0);
   }
   else if (isGhost())
   {
      setPosition(TMat3F(rec.e, recB58), true);
      lVelocity.set(0, 0, 0);
      aVelocity.set(0, 0, 0);
   }
   if (isFlagged())
   {
      bool b = (flags5d8.test(0x10) || flag2fd) ? true : false;
      if (!b)
         return;
   }
   aimVec.x = recB70;
   aimVec.z = recB74;
   v74.set(0, 0);
}
