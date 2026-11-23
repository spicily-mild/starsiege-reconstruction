// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 8 of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is
// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range 0x466680-0x466800.
#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>

// 0x466680 (GUESS 0.3: fills the 16-byte record of the requested changes; the client sends it)
void ShieldState::packRecord(ShieldUpdate *out, int focusBits, int levelBits, int rotationBits)
{
   out->wantActive = wantActive;
   out->wantTracking = wantTracking;
   out->hasFocus = pendingFocus && focusBits;
   out->hasRotation = pendingRotation && rotationBits;
   if (focusBits && out->hasFocus)
   {
      out->focusSigned = predFocusSet < 0.0f;
      if (out->focusSigned)
      {
         out->focus = (int)((1 << focusBits) * predFocusAdj);
         out->focus += 1 << (focusBits - 1);
      }
      else
         out->focus = (int)((predFocusSet + predFocusAdj) * (1 << focusBits));
      if (out->focus < 0)
         out->focus = 0;
      else
      {
         int top = (1 << focusBits) - 1;
         if (top < out->focus)
            out->focus = top;
      }
      pendingFocus = false;
      predFocusSet = -1.0f;
      predFocusAdj = 0.0f;
   }
   if (rotationBits && out->hasRotation)
   {
      out->rotationSigned = predRotSet < 0.0f;
      if (out->rotationSigned)
         out->rotation = (int)((1 << rotationBits) * predRotAdj + 0.01f);
      else
         out->rotation = (int)((predRotSet + predRotAdj) * (1 << rotationBits) + 0.01f);
      pendingRotation = false;
      predRotSet = -1.0f;
      predRotAdj = 0.0f;
   }
}
