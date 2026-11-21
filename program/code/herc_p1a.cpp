// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49aefc-0x49afbc: stepGate, onSimTimerEvent, stepIfDue). A contiguous run of the exact functions of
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
