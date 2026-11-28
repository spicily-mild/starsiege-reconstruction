// Reconstruction (retail 1.000), Starsiege-only: SimGui::OmniwebDelegate, retail part 1: 0x54155c-0x541710 (ctor .. onMessage).
// Bounds, layout, names: omniwebDelegate_p.h. All names are GUESSES (0.2).
#include "simAction.h"          // literals only: retail _DATA starts 0x6e61c0 with ".sae" ".dtb" ".dtf" (C38), then "simCanvas"
#include "grdBlock.h"
#include "grdFile.h"
#include "omniwebDelegate_p.h"

namespace SimGui
{

// 0x54155c
OmniwebDelegate::OmniwebDelegate()
{
   canvas = 0;
}

// 0x541594 (slot 25)
void OmniwebDelegate::onGainDelegation()
{
}

// 0x541598 (slot 29)
void OmniwebDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   setMode(true);
   updateVideo();
}

// 0x5415b0 (slot 13)
bool OmniwebDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x5415ec (slot 14)
void OmniwebDelegate::onRemove()
{
   Parent::onRemove();
}

// 0x5415f4: two of the four controls are shown/enabled when on is false, the other two when it is true
void OmniwebDelegate::setMode(bool on)
{
   Control *content = canvas->getContentControl();
   content->findControlWithTag(0x1fe29)->setVisible(!on);
   content->findControlWithTag(0x23540)->setVisible(!on);
   content->findControlWithTag(0x1fe28)->setVisible(on);
   content->findControlWithTag(0x2353f)->setVisible(on);
}

// 0x541678 (slot 32; thunk 0x541854 for the Responder)
DWORD OmniwebDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fe29:
         setMode(false);
         updateText();
         break;
      case 0x1fe28:
         setMode(true);
         updateVideo();
         break;
      case 0x2353d:
         updateVideo();
         break;
      case 0x2353e:
         updateText();
         break;
      case 0x1fe2a:
         canvas->onMessage(this, gSaveGame.campaign->flag30 ? 0x186c3 : 0x186b6);
         return 0;
   }
   return Parent::onMessage(sender, msg);
}

};
