// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 2 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x465630-0x4656d4.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x465630 (GUESS 0.3: the unit vector of the current heading, x negated)
void ShieldState::getAimVector(Point2F *out)
{
   m_sincos(rotation, &out->x, &out->y);
   out->x = -1.0f * out->x;
}

// 0x46565c (GUESS 0.3: the charge as a fraction 0..1 (+0.4 of a unit), 0 when disabled)
float ShieldState::getLevelFraction()
{
   if (!def || (part && part->disabled))
      return 0.0f;
   if (level == 0.0f)
      return 0.0f;
   float one = 1.0f;
   float v = (level + 0.4f) / def->chargeLimit;
   return min(one, v);
}
