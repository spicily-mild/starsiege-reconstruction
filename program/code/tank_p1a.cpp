// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x42eed4-0x42f510: stepGate, onSimTimerEvent, stepIfDue, tick, aimStep). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x42eed4: true when `interval` seconds have passed since the last step; remembers the step times
bool Tank::stepGate(float interval)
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

// 0x42ef30: one step at a fixed 1/30 s
void Tank::onSimTimerEvent()
{
   if (stepGate(0.033333335f))
      tick();
}

// 0x42ef4c: the same with a 0.01 s interval, 1e-6 s when the flag at +0x2fd is set (GUESS: no wait)
void Tank::stepIfDue()
{
   float dt = flag2fd ? 0.000001 : 0.01;
   if (stepGate(dt))
      tick();
}

extern bool hercSimpleMode;                      // 0x6c9a1c (GUESS 0.2; the same flag Herc::tick reads)
extern bool timerStep(void *timer, float dt);    // 0x54cbf0 (GUESS 0.2)
extern void vehicleClientStep(Vehicle *v, float dt);       // 0x47b56c (GUESS 0.2)
extern void sub_468e78(Vehicle *v);                  // 0x468e78 (GUESS 0.2)
extern void vehicleFinishStep(Vehicle *v, float dt);       // 0x469938 (GUESS 0.2)

// 0x42ef94: the per-step update of the vehicle (GUESS name; the twin of Herc::tick 0x49afbc)
void Tank::tick()
{
   if (isRemoved())
      return;
   if (disabled)
      return;
   if (hercSimpleMode)
   {
      if (isGhost())
      {
         if (flagBed)
            sub_434bf0();
         else
            sub_434788();
      }
      else
         sub_43579c();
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
      if (SimGame::get()->getManager(SimGame::SERVER) == manager && !def->noSim)
         vehicleClientStep(this, stepDelta);
      if (isPlayable())
         sub_432cd8();
      if (isGhost() && !def->noSim)
         sub_468e78(this);
      if (!def->noSim && (isGhost() || flagCac || (weapons && weapons->firedMask)))
      {
         if (isFlagged())
            if (!flags5d8.test(0x10) && !flag2fd)
            sub_430f70();
         aimStep();
         weapons->aimAll((float *)&aimBlock, &xform, SimGame::get()->getManager(SimGame::SERVER) == manager && !isFlagged());
      }
      vehicleFinishStep(this, stepDelta);
   }
}


// 0x42f278 (GUESS name 0.3): ease the two aim angles towards their targets by at most aimRate per second, write the turn angle into the
// matrix at +0xc84, then let the virtual at slot 69 update the aim vector
void Tank::aimStep()
{
   flagCac = 0;
   bool r = isFlagged() || (weapons && weapons->firedMask);
   if (isFlagged())
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager || (!flags5d8.test(0x10) && !flag2fd))
      {
         if (def->smooth != 0)
         {
            float k = 1.0f / stepDelta;
            float rate = def->aimRate;
            flagCac = 1;
            float d = (unkCb0 - aimVec.x) * k;
            if (d > rate)
               aimVec.x = stepDelta * rate + aimVec.x;
            else if (-rate > d)
               aimVec.x = -stepDelta * rate + aimVec.x;
            else if (aimVec.x == unkCb0)
            {
               flagCac = 0;
               r = false;
            }
            else
               aimVec.x = unkCb0;
            float a = aimVec.x;
            float lim = v450.x;
            aimVec.x = a >= lim ? lim : (-lim >= a ? -lim : a);
            float d2 = (unkCb4 - unkC88) * k;
            if (d2 > rate)
               unkC88 = stepDelta * rate + unkC88;
            else if (-rate > d2)
               unkC88 = -stepDelta * rate + unkC88;
            else if (unkC88 == unkCb0)
            {
               flagCac = 0;
               r = false;
            }
            else
               unkC88 = unkCb4;
         }
         else
         {
            unkC88 = unkCb4;
            aimVec.x = unkCb0;
         }
      }
   }
   EulerF e(0, 0, unkC88);
   e.makeMatrix(turretMat);
   if (r)
   {
      obj594->clearThreadOptimizations();   // +0x44 fThreadList.forceListDirty = 1 (esShapeInstance.h)
      obj594->updateDetail();
   }
   updateAimVector();
}
