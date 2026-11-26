// Reconstruction (retail 1.000, Starsiege-only; work draft). SimGui::HudDlgScoreBoard (the in-game score board dialog), retail 0x528640-0x528888:
// constructor 0x528640 (not written: base HudTitleWin constructor 0x50ad94, vtable 0x6df878 of 67 slots, 9 Responder thunks 0x528840-0x528880),
// onAdd 0x5286a8 (partial file simGuiHudScoreBoard_p1.cpp), slot 65 0x528748 (written here; the literal "simCanvas" sits in the file's shared
// _DATA, so it cannot be a partial file). Constructor values: title tag 0x1fc72, sets[0] 0x118 x 0xb4 font 0x24a46, sets[1] 300 x 0x26c font
// 0x24a47, scoreList = 0. Names are GUESSES, see simGuiHud2.h.
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "simGuiHud2.h"
#include "simTagDictionary.h"
#include "grdBlock.h"   // ".dtb": retail 0x6df855, the second literal of this file's _DATA (default argument, as FearDynamicDataPlugin_p.h)
#include "grdFile.h"    // ".dtf": 0x6df85a

namespace SimGui
{

// 0x528640
HudDlgScoreBoard::HudDlgScoreBoard()
{
   titleTag = 0x1fc72;
   sets[0].size.set(0x118, 0xb4);
   sets[0].fontTag = 0x24a46;
   sets[1].size.set(300, 0x26c);
   sets[1].fontTag = 0x24a47;
   scoreList = 0;
}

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

// 0x528748 (slot 65)
void HudDlgScoreBoard::hudSlot65(int p)
{
   HudTitleWin::hudSlot65(p);
   Canvas *cv = (Canvas *) manager->findObject("simCanvas");
   Point2I sz = cv->getClientSize();
   extent.y = sz.y - 20;
   extent.x = sz.x - 20;
   if (extent.x > 400)
      extent.x = 400;
   if (extent.y > 0x1c2)
      extent.y -= 0x96;
   if (scoreList)
   {
      scoreList->setHudSize(p == 0 ? 2 : 1);
      scoreList->position.set(5, titleHeight(p) + 5);
      scoreList->extent.x = extent.x - 10;
      scoreList->extent.y = extent.y - titleHeight(p) - 10;
      scoreList->rebuild();
   }
}

};
