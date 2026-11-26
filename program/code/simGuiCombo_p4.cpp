// Reconstruction (retail 1.000), Starsiege-only: part p4 of simGuiCombo.cpp, retail 0x4dcae4-0x4dcb1b (GuiComboBox::onMouseEnter).
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dcae4 (slot 67; the Responder onMouseEnter): a click sound when the box is active
void GuiComboBox::onMouseEnter(const Event &event)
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

};
