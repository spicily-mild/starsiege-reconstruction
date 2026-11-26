// Reconstruction (partial file; retail 1.000 0x440008-0x44006c: FlyerTrack::onDeleteNotify; the swapped twin SelectionSet_43760c calls this address as ObjectList::removeStable (renamed there to Flyer::onDeleteNotify -> notifyCE4.onDeleteNotify, 2026-11-26)). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// 0x440008
void FlyerTrack::onDeleteNotify(SimObject *o)
{
   if (o == refA)
   {
      mode30 = 1;
      state2c = 0;
      refA = 0;
   }
   else if (o == refC)
   {
      mode30 = 1;
      state2c = 0;
      refC = 0;
      setRefA(0);
   }
   else if (o == refB)
   {
      setRefC(0);
      mode30 = 1;
      state2c = 0;
      refB = 0;
   }
}

