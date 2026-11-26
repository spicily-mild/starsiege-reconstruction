// Reconstruction (partial file p6e of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50cb70-0x50cbe4: HudSimpleText::setTitle, onMouseEnter). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50cb70 (GUESS 0.3): the text from a string tag
void HudSimpleText::setTitle(Int32 tag)
{
   titleTag = tag;
   text[0] = 0;
   if (titleTag)
   {
      const char *s = SimTagDictionary::getString(manager, titleTag);
      if (s)
         strncpy(text, s, 0x4f);
   }
}

// 0x50cbac (Responder override, slot 66): a click sound when the control is active
void HudSimpleText::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}

}
