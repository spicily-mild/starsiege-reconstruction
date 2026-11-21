// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49aefc-0x49b26c: stepGate, onSimTimerEvent, stepIfDue, tick). A contiguous run of the exact functions of
// herc_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>

// 0x49aefc: true when `interval` seconds have passed since the last step; remembers the step times
bool Herc::stepGate(float interval)
{
   float now = manager->getCurrentTime();
   float d = now - lastStep;
   if (d >= interval)
   {
      prevStep = lastStep;
      stepDelta = now - lastStep;
      lastStep = now;
      return true;
   }
   return false;
}

// 0x49af58 (retail name Herc::onSimTimerEvent): one step at a fixed 1/30 s
void Herc::onSimTimerEvent()
{
   if (stepGate(0.033333335f))
      tick();
}

// 0x49af74: the same with a 0.01 s interval, 1e-6 s when the flag at +0x2fd is set (GUESS: no wait)
void Herc::stepIfDue()
{
   float dt = flag2fd ? 0.000001 : 0.01;
   if (stepGate(dt))
      tick();
}

extern bool hercSimpleMode;                      // 0x6c9a1c (GUESS 0.2)
extern bool timerStep(void *timer, float dt);    // 0x54cbf0 (GUESS 0.2)
extern void vehicleClientStep(Vehicle *v, float dt);       // 0x47b56c (GUESS 0.2)
extern void sub_468e78(Vehicle *v);                  // 0x468e78 (GUESS 0.2; the one name of vehicle_m5b.cpp and the Tank files since 2026-11-21, was vehicleGhostStep)
extern void vehicleAimStep(Vehicle *v);                    // 0x470894 (GUESS 0.2)
extern void vehicleFinishStep(Vehicle *v, float dt);       // 0x469938 (GUESS 0.2)

// 0x49afbc: the per-step update of the vehicle (GUESS name)
void Herc::tick()
{
   if (isRemoved())
      return;
   if (disabled)
      return;
   if (hercSimpleMode)
   {
      if (isGhost())
      {
         if (flagBf1)
            sub_49eb08();
         else
            sub_49e6b4();
      }
      else
         sub_4a3534();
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
         if (timerStep(timer9c8, stepDelta) && controlType != 0x800)
            setMaskBits(0x40);
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         vehicleClientStep(this, stepDelta);
      if (isPlayable())
         sub_49c5b0();
      if (isGhost())
         sub_468e78(this);
      if (isGhost() || (weapons && weapons->firedMask))
      {
         if (isFlagged())
            if (!isFlag10() && !flag2fd)                     // nested form found by cpp_permuter (join_if), 2026-11-21: exact
                  vehicleAimStep(this);
         updateAimVector();
         weapons->aimAll((float *)&aimBlock, &xform, SimGame::get()->getManager(SimGame::SERVER) == manager && !isFlagged());
      }
      vehicleFinishStep(this, stepDelta);
   }
}

