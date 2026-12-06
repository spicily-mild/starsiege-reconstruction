// SUPERSEDED 2026-12-05 (189th): merged into hudDlgPref_p2m.cpp (one part 0x528fd0-0x529625; the literals of 0x52958c start inside this part's last dword). Kept as history.
// Reconstruction (retail 1.000, Starsiege-only; class run `dlgchat` 2026-11-28). Partial file p2 of hudDlgPref.cpp (bounds there): HudDlgPrefPopUp::onRemove 0x528fd0 (68 B).
// Light declarations, not the real headers (2026-11-28, as hostDelegate_t.h): actionCoordinator.h and the simGui headers pull in
// simAction.h, whose default-argument literals ".sae" ".dtb" ".dtf" (with grdBlock.h/grdFile.h) would open this part's _DATA, but in retail
// they open the Pref file (bounds in hudDlgPref.cpp) and this part's data is only its own two strings 0x6dfaa3- (BORLAND_QUIRKS O3/C38).
// Names as in actionCoordinator.h (find 0x45920c, mapActions 0x45a5e8, GUESS 0.3) and simGuiHud.h (HudBaseCtrl::onRemove).
#include "simBase.h"
#include "console.h"

class ActionCoordinator : public SimObject
{
public:
   static ActionCoordinator *find(SimManager *manager);   // 0x45920c
   void mapActions();                                     // 0x45a5e8 (GUESS name 0.3)
};

namespace SimGui
{
class HudBaseCtrl : public SimObject
{
public:
   virtual void onRemove();
};
class HudDlgPrefPopUp : public HudBaseCtrl
{
public:
   void onRemove();
};
};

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
