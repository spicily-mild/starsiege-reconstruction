// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 9 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x466800-0x466950.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x466800 (the server applies a received record)
void ShieldState::applyRecord(ShieldUpdate *rec, int focusBits, int levelBits, int rotationBits)
{
   setActive(rec->wantActive);
   if (mod.def)
   {
      if (mod.power() >= 0.5f)
      {
         if (active)
         {
            bool t = rec->wantTracking;
            if (target)
               tracking = t;
            else
               tracking = false;
         }
         else
         {
            if (target)
               tracking = false;
            else
               tracking = false;
         }
         if (focusBits && rec->hasFocus && active)
         {
            if (rec->focusSigned)
               adjustFocusStep(rec->focus - (1 << (focusBits - 1)), 1 << focusBits);
            else
               setFocusStep(rec->focus, 1 << focusBits);
         }
         if (rotationBits && rec->hasRotation && active)
         {
            if (rec->rotationSigned)
               adjustRotation((rec->rotation * M_2PI) / (1 << rotationBits));
            else
               setRotation((rec->rotation * M_2PI) / (1 << rotationBits));
         }
      }
   }
}
