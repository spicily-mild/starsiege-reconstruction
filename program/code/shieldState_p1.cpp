// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 1 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x465474-0x465564.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x465474
ShieldState::ShieldState()
{
   def = 0;
   active = true;
   wantActive = true;
   full = false;
   dirtyLevel = dirtyFocus = dirtyRotation = false;
   wantTracking = pendingFocus = pendingRotation = false;
   predFocusSet = predRotSet = -1.0f;   // the constants at 0x4654f8 / 0x4654fc
   predFocusAdj = predRotAdj = 0.0f;
   target = 0;
   effect = 0;
   rotation = 0;
   level = 0;
   part = 0;
   lastPartValue = 0;
   setFocus(0);
}

// 0x465500 (GUESS 0.4: stores the heading and wraps it into 0..2pi)
void ShieldState::setRotation(float angle)
{
   dirtyRotation = true;
   rotation = angle;
   rotation -= (int)(rotation * (1.0 / M_2PI)) * M_2PI;
}

// 0x465548
void ShieldState::adjustRotation(float delta)
{
   setRotation(rotation + delta);
}

// 0x465560
float ShieldState::getRotation()
{
   return rotation;
}
