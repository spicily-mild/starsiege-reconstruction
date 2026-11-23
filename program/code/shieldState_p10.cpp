// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 1 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x466950-0x4669cc.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x466950
void ShieldUpdate::write(BitStream *stream, int focusBits, int levelBits, int rotationBits)
{
   stream->writeFlag(wantActive);
   stream->writeFlag(wantTracking);
   if (focusBits)
      if (stream->writeFlag(hasFocus))
      {
         stream->writeFlag(focusSigned);
         stream->writeInt(focus, focusBits);
      }
   if (rotationBits)
      if (stream->writeFlag(hasRotation))
      {
         stream->writeFlag(rotationSigned);
         stream->writeInt(rotation, rotationBits);
      }
}
