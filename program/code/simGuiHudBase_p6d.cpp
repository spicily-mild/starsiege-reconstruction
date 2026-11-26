// Reconstruction (partial file p6d of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50cb48-0x50cb70: HudSimpleText::setText). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50cb48 (GUESS 0.3): a literal text
void HudSimpleText::setText(const char *s)
{
   titleTag = 0;
   text[0] = 0;
   if (s)
      strncpy(text, s, 0x4f);
}

}
