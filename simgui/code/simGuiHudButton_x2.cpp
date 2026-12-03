// Reconstruction (retail 1.000), Starsiege-only: part x2 of simGuiHudButton.cpp (file name a GUESS): HudForceExitButton::onAction 0x50abe0
// (name GUESS 0.4: a click on the button calls exitToShell(flag at +0x2e4); the flag is the second persisted bool, see read/write 0x50ac94/0x50ac50).
// Written as a minimal non-virtual view so no vtable is emitted (the constructor 0x50abbc emits it, C30). exitToShell is 0x53b7ec (playDelegate.new.cpp).
#include "simGuiActiveCtrl.h"

extern void exitToShell(bool abortCampaign);   // 0x53b7ec

namespace SimGui
{
struct HudForceExitButton : public ActiveCtrl
{
   char _pad[0x2e4 - sizeof(ActiveCtrl)];
   bool abortCampaign;   // +0x2e4 (GUESS name)
   void onAction();      // 0x50abe0
};

// 0x50abe0
void HudForceExitButton::onAction()
{
   exitToShell(abortCampaign);
}
}
