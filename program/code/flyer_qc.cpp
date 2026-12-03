// Reconstruction (partial file of the Flyer head; retail 1.000 0x43777c: tick). Twin of Tank::tick 0x42ef94 / Herc::tick 0x49afbc
// (tank_p1a.cpp); names are GUESSES (see flyer_q.h).
#include "flyer_p.h"   // was code/flyer_q.h (merged into flyer_p.h, 154th R10)

extern bool hercSimpleMode;                      // 0x6c9a1c (GUESS 0.2; the same flag Herc::tick reads)
extern bool timerStep(void *timer, float dt);    // 0x54cbf0 (GUESS 0.2)
extern void sub_468e78(Vehicle *v);              // 0x468e78 (GUESS 0.2)
extern void vehicleFinishStep(Vehicle *v, float dt);   // 0x469938 (GUESS 0.2)

// 0x43777c (GUESS name 0.3): the per-step update of the vehicle
void Flyer::tick()
{
   if (isRemoved())
      return;
   if (disabled)
      return;
   if (hercSimpleMode)
   {
      if (isGhost())
      {
         if (flagC41)
            sub_43d068();
         else
            sub_43cce8();
      }
      else
         sub_4404ac();
   }
   else
   {
      if (watchB.getElapsed() > 7.0f)
      {
         watchB.reset();
         setMaskBits(0x1bdec);
      }
      type.set(0x40000, weapons && weapons->getCount());
      type.set(0x30000, isMode0());
      if (SimGame::get()->getManager(SimGame::SERVER) == manager || isFlagged())
         if (timerStep(&obj9c8, stepDelta))
            setMaskBits(0x40);
      if (isPlayable())
         sub_43bd18();
      if (isGhost())
         sub_468e78(this);
      if (isGhost() || (weapons && weapons->firedMask))
      {
         if (isFlagged())
            if (!flags5d8.test(0x10) && !flag2fd)
               sub_439438();
         updateAimVector();
         weapons->aimAll((float *)&aimBlock, &xform, false);
      }
      vehicleFinishStep(this, stepDelta);
   }
}
