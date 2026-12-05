// Reconstruction (flyerw7 run, part 2; Flyer, Starsiege-only; retail 1.000 0x43bb64-0x43bc88). Names are GUESSES (see flyer_w7_p.h).
// File bounds of the 1999 Flyer file (evidence, flyerw7): it starts at 0x43b080 (a helper set 0x43b0a0 then the thread helpers), and holds the
// motion helpers up to the Flyer vtable users; the neighbours 0x43b204/0x43b24c, 0x43b4f4, 0x43c3cc, 0x43d630 are swapped.
#include "code/flyer_w7_p.h"
#include "simGame.h"
#include "PlayerManager_p.h"

// 0x43bb64 (GUESS 0.2: the ghost step of a controlled Flyer: pick the model by the control flag, run the thread helpers, then either reset the controls or
// pass the three axes on (0x43c410) and move (0x43c148))
void Flyer::sub_43bb64()
{
   float elapsed = watchA.getElapsed();
   if (flagC41)
      sub_43d068();
   else
      sub_43cce8();
   sub_43b204();
   sub_43b290();
   if (mode == 0 && elapsed < 2.0f) {
      if (!(flagC68 | flag2fd) && !flagD5c) {
         float a = -((hs43b0a0::HsAxis *)axisE)->get();
         float b = -((hs43b0a0::HsAxis *)axisF)->get();
         float c = ((hs43b0a0::HsAxis *)axisA)->get();
         sub_43c410(a, b, c);
      }
      sub_43c148();
   } else
      resetControls();
   if (isFlagged())
      unk504 = m_sqrtf(lVelocity.x * lVelocity.x + lVelocity.y * lVelocity.y);
   sub_43b24c();
   sub_437a50();
}

// 0x43bc88 (GUESS 0.2: the ghost step of an uncontrolled Flyer: move only while the mission runs, in the first two seconds, or when playing a recording)
void Flyer::sub_43bc88()
{
   bool late = watchA.getElapsed() > 2.0f;
   if (flagC41)
      sub_43d068();
   else
      sub_43cce8();
   sub_43b204();
   if ((mode == 0 && !late && missionStarted && !unk6c5b04) || SimGame::isPlayback)
      sub_43c148();
   else
      resetControls();
   sub_43b24c();
   sub_437a50();
}
