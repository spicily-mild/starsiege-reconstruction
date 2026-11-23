// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 4 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x465738-0x4658a4.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x465738
void ShieldState::setFocusParams(float b, float a)
{
   dirtyFocus = true;
   focusB = b;
   focusA = a;
   focusScale = 4.0f / ((1.0f - focusA) * (1.0f + focusB));
}

// 0x465774 (a start the function list misses)
void ShieldState::getFocusParams(float *b, float *a)
{
   *b = focusB;
   *a = focusA;
}

// 0x465784
void ShieldState::setFocusStep(int step, int steps)
{
   if (step >= steps)
      step = steps - 1;
   if (step < 0)
      step = 0;
   setFocus((float)step / (float)(steps - 1));
}

// 0x4657bc
int ShieldState::focusStep(int steps)
{
   float k = 1.0f - focusB;
   return (int)((steps - 1) * k + 0.05f);
}

// 0x4657f4
void ShieldState::adjustFocusStep(int delta, int steps)
{
   setFocusStep(focusStep(steps) + delta, steps);
}

// 0x465818
void ShieldState::setFocus(float t)
{
   float b = 1.0f - t;
   setFocusParams(b, -1.0f);
}

// 0x465840
float ShieldState::getFocus()
{
   return 1.0f - focusB;
}

// 0x465850
void ShieldState::adjustFocus(float delta)
{
   delta += getFocus();
   if (delta < 0.0f)
      delta = 0;
   else if (delta > 1.0f)
      delta = 1.0f;
   setFocus(delta);
}
