// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/fearGuiIRCAwayControl.cpp (the IRC "away" dialog
// control). Nothing else includes it. The file name is a GUESS (0.5, the form of its swapped neighbour fearGuiIRCBanControl.cpp; Tribes
// has no away control: its away dialog gui\ircaway.gui is driven from FGIRCChatDlg, tribes/program/code/dlgIRCChat.cpp IDDLG_IRC_AWAY).
// Class name: the retail RTTI name SimGui::GuiIRCAwayControl (verified), 432 B (0x1b0), base SimGui::Control (0x1ac), vtable 0x6cd648 (52
// slots: slot 7 the destructor 0x4bf6b4, slot 44 onWake 0x4bf6e8), Responder vtable 0x6cd720 at +0x6c (slot 0 the onMessage override
// 0x4bf828 through the thunk 0x4bf950). sources.py GuiIRCAwayControl (2026-11-27): no Tribes, fork or June 1999 name; the member name
// objIRCClient is the one of the Ban control (ircBan_p.h, Tribes FGIRCBanControl), GUESS 0.6.
// Control tags (retail): 0x1adb1 / 0x1adb2 the two buttons (YES/NO or OK/CANCEL), 0x233c8 the prompt (a TextWrap), 0x233c7 the away
// message edit (a TextEdit), 0x1adb4 the error pop-up.
#ifndef _IRCAWAY_P_H_
#define _IRCAWAY_P_H_

#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simGuiCtrl.h"
#include "simGuiActiveCtrl.h"
#include "simGuiTextWrap.h"
#include "ircClient.h"
#include "guiTextEdit_p.h"      // SimpleText / TextEdit as in ircBan_p.h
#include <string.h>

namespace SimGui
{

// 0x4bf698 ctor / 0x4bf6b4 dtor / 0x4bf6e8 onWake / 0x4bf828 onMessage (thunk 0x4bf950)
class GuiIRCAwayControl : public Control
{
private:
   typedef Control Parent;
public:
   IRCClient *objIRCClient;                 // +0x1ac (onWake: manager->findObject(0x2e))

   GuiIRCAwayControl();
   virtual ~GuiIRCAwayControl();
   virtual void onWake();                                        // slot 44
   virtual DWORD onMessage(SimObject *sender, DWORD msg);        // Responder::onMessage
   DECLARE_PERSISTENT(GuiIRCAwayControl);
};

};
#endif
