// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 3 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x4656d4-0x465738.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x4656d4 (GUESS 0.3: the capacity the part currently allows)
float ShieldState::getCapacity()
{
   if (!def)
      return 0.0f;
   if (!part)
      return 1.0f;
   return part->current * partScale * def->chargeLimit;
}

// 0x465704
void ShieldState::setLevel(float v)
{
   dirtyLevel = true;
   float cap = getCapacity();
   level = min(v, cap);
}
