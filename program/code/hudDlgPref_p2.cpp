// Reconstruction (retail 1.000, Starsiege-only; class run `dlgchat` 2026-11-28). Partial file p2 of hudDlgPref.cpp (bounds there): HudDlgPrefPopUp::onRemove 0x528fd0 (68 B).
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "hudDlgPref.h"
#include "simTagDictionary.h"
#include "actionCoordinator.h"
#include "console.h"

extern bool gFlag_74d85c;      // 0x74d85c (the campaign flag)
extern void execKeyMapActions();   // 0x53a35c (optionsDelegate.cpp)

namespace SimGui
{

// 0x528fd0 (slot 14)
void HudDlgPrefPopUp::onRemove()
{
   ActionCoordinator::find(manager)->mapActions();
   Console->evaluate("saveDefaultPrefs();", false);
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false);
   HudBaseCtrl::onRemove();
}

};
