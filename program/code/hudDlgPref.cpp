// Reconstruction (retail 1.000, Starsiege-only; class run `dlgchat` 2026-11-28). The 1999 file of SimGui::HudDlgPrefPopUp (the key-map preferences
// pop-up the HUD opens: a title, a scrolling list of rows, buttons), retail 0x528890-0x529684.
// BOUNDS (evidence): the file starts at 0x528890, right after the nine Responder thunks of HudDlgScoreBoard (0x528840-0x528888): the compiler's inline
// helper block 0x528890-0x528984 (the Axis/Timer helper set, float getters and Timer::reset/getElapsed callers; NOT written, the delinker keeps it, as the
// vehicle files B/C open), then the constructor 0x528984 (vtable 0x6dfb20; its vector constructor call gets the empty HudPrefSet constructor 0x529628),
// onAdd 0x528acc, onWake 0x528e78, slot 67 0x528e8c, onRemove 0x528fd0, slot 65 0x529014, the list filler 0x52958c, the empty inline constructor
// 0x529628 and the eleven Responder thunks 0x52962c-0x52967c (Responder vtable 0x6dfc38 holds exactly them). The next function 0x529684 (304 B) is
// another class (not written here; the lead's note that HudDlgObjectives starts at 0x52962c was too early: those thunks are this class's).
// Data: ".sae .dtb .dtf" (C38) and the literals from about 0x6df9d0, the RTTI/vtable 0x6dfb20.
// Names are GUESSES (0.2-0.3); see hudDlgPref.h. Not in Tribes/forks/June 1999 build. Code pattern from optionsDelegate.cpp (same key-map code).
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "hudDlgPref.h"
#include "simTagDictionary.h"
#include "actionCoordinator.h"
#include "console.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

extern bool gFlag_74d85c;      // 0x74d85c (the campaign flag)
extern void execKeyMapActions();   // 0x53a35c (optionsDelegate.cpp)

namespace SimGui
{

// 0x528984
HudDlgPrefPopUp::HudDlgPrefPopUp()
{
   tag = 0x223b1;
   hudInt1e4 = 8;
   hudFlag1c8 = true;
   titleTag = 0x1fc16;
   scroll = 0;
   content = 0;
   sets[0].size.set(0xa0, 0x8c);
   sets[0].fontTag = 0x24a46;
   prefSets[0].margin = 1;
   prefSets[0].frameTag = 0x2981d;
   prefSets[0].f20 = 0x1e;
   prefSets[0].f1c = 0x18;
   prefSets[0].f18 = 8;
   prefSets[0].f2c = 0x15;
   prefSets[0].f24 = 5;
   prefSets[0].f28 = -1;
   sets[1].size.set(0x118, 0xfa);
   sets[1].fontTag = 0x24a47;
   prefSets[1].margin = 2;
   prefSets[1].frameTag = 0x2981c;
   prefSets[1].f20 = 0x50;
   prefSets[1].f1c = 0x18;
   prefSets[1].f18 = 0xb;
   prefSets[1].f2c = 0x15;
   prefSets[1].f24 = 3;
   prefSets[1].f28 = -2;
}

// 0x528e78 (slot 44)
void HudDlgPrefPopUp::onWake()
{
   HudTitleWin::onWake();
   fillKeyMapList();
}

// 0x528e8c (slot 67)
DWORD HudDlgPrefPopUp::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x1fc71:
   {
      execKeyMapActions();
      GuiComboTextList *list = ((GuiComboBox *) findControlWithTag(0x1fc71))->getArrayCtrl();
      const char *name = list->getSelectedText();
      if (name && *name)
      {
         Console->setVariable("$client::InputConfig", list->getSelectedText());
         Console->evaluate("exec(strcat(\"keymaps\\\\\", $client::InputConfig));", true);
      }
      ActionCoordinator::find(manager)->mapActions();
      return msg;
   }
   case 0x1fc63:
   {
      StreamClientView *sc = (StreamClientView *) manager->findObject(0x27c);
      if (!sc->isPlaybackW())
      {
         Console->setBoolVariable("$Gui::InputConfigFromSim", true);
         Console->evaluate("GoToShellRes();", false);
         if (gFlag_74d85c)
            Console->setBoolVariable("$Gui::DoNotLosePause", true);
         Console->setVariable("$Gui::ModifyInputConfig", Console->getVariable("$client::InputConfig"));
         root->onMessage(0, 0x186c0);
      }
      return msg;
   }
   default:
      msg = Responder::onMessage(sender, msg);
   }
   return msg;
}

// 0x528fd0 (slot 14)
void HudDlgPrefPopUp::onRemove()
{
   ActionCoordinator::find(manager)->mapActions();
   Console->evaluate("saveDefaultPrefs();", false);
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false);
   HudBaseCtrl::onRemove();
}

};
