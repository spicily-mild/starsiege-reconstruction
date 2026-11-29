// Reconstruction (partial file of the Flyer head, Starsiege-only; retail 1.000 0x4376bc-0x43777c: stepGate, onSimTimerEvent, stepIfDue and
// the two doubles of stepIfDue). Twin of herc_p1a.cpp (retail 0x49aefc..., BSim similarity 1.000 for all three, file_twins.py
// 2026-11-28): the bodies are copied from it with Flyer's offsets (+0xc7c..+0xc84). All names are GUESSES (see flyer_p.h and herc_p.h).
#include "flyer_p.h"

// 0x4376bc: true when `interval` seconds have passed since the last step; remembers the step times
bool Flyer::stepGate(float interval)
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

// 0x437718: one step at a fixed 1/30 s
void Flyer::onSimTimerEvent()
{
   if (stepGate(0.033333335f))
      tick();
}

// 0x437734: the same with a 0.01 s interval, 1e-6 s when the flag at +0x2fd is set
void Flyer::stepIfDue()
{
   float dt = flag2fd ? 0.000001 : 0.01;
   if (stepGate(dt))
      tick();
}
