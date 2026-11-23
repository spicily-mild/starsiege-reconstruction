// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 5 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x4662f8-0x466438.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x4662f8 (net state out: GUESS 0.4)
void ShieldState::pack(BitStream *s, int focusBits, int levelBits, int rotationBits)
{
   if (s->writeFlag(active && def) && (focusBits || rotationBits))
   {
      s->writeFlag(tracking);
      if (focusBits)
         if (s->writeFlag(dirtyFocus))
            s->writeInt(focusStep(1 << focusBits), focusBits);
      if (rotationBits)
         if (s->writeFlag(dirtyRotation))
            s->writeInt((int)(getRotation() * (1.0L / M_2PI) * (1 << rotationBits) + 0.01f), rotationBits);
   }
   if (levelBits)
   {
      if (s->writeFlag(dirtyLevel && def))
         s->writeInt((int)(level / def->f0b4 * ((1 << levelBits) - 1)), levelBits);
   }
   dirtyLevel = false;
   dirtyFocus = false;
   dirtyRotation = false;
}
