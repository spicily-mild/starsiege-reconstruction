// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 4 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x466168-0x466178.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x466168
void ShieldState::onAction(const SimActionEvent *ev, bool server)
{
   if (server)
      applyAction(ev);
   else
      predictAction(ev);
}
