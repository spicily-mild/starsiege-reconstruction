// Reconstruction (partial file p1 of the HUD scoreboard dialog, HudDlgScoreBoard). Retail 1.000 0x5286a8-0x528748 (onAdd, slot 13).
// The constructor 0x528640 (stretches a part: vtable and thunks) and slot 65 0x528748 (literal "simCanvas" in the shared _DATA) are not in this part.
// Names are GUESSES, see simGuiHud2.h.
#include <g_surfac.h>
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x5286a8 (slot 13)
bool HudDlgScoreBoard::onAdd()
{
   hudInt1e4 = 0xb;
   if (!HudTitleWin::onAdd())
      return false;
   scoreList = new GuiScoreBoardController;
   scoreList->setHudSize(1);
   manager->addObject(scoreList);
   addObject(scoreList);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   return true;
}

};
