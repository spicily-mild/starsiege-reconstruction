// Reconstruction (retail 1.000), Starsiege-only form of Tribes FearGui::FGIRCBanControl / FGIRCChannelPropertiesControl
// (tribes/program/code/fearGuiIRCBanControl.cpp, fearGuiIRCChannelPropsCtrl.cpp; the Tribes headers are not in the tree): private header of
// recon/program/code/fearGuiIRCBanControl.cpp and fearGuiIRCChannelPropsCtrl.cpp (and their parts). Nothing else includes it.
// Class names are the retail RTTI names (verified, tables/rtti_classes_retail.csv): SimGui::GuiIRCBanControl 452 B (0x1c4), vtable 0x6cd7e0, Responder
// vtable 0x6cd8b8 at +0x6c; SimGui::GuiIRCChannelPropsControl, vtable 0x6cdbcc, Responder vtable 0x6cdca4. Both have base SimGui::Control (0x1ac).
// Member names are the Tribes names (the Tribes members, in Tribes order, are all there; retail has no banner format control: the Tribes
// onWake's FGTextFormat is gone) with GUESS confidence 0.5 for the order, which is fixed by the retail offsets (see the comments).
// Retail control tags (Tribes IDCTG_IRCDLG_BAN_* / IDCTG_IRCDLG_PROPS_*): ban dialog 0x233f3 edit, 0x233f4 list, 0x233f5 ban button, 0x233f6
// unban button; properties dialog 0x233fd topic edit, 0x233fe moderated, 0x233ff set-topic-by-anyone, 0x23400 invite only, 0x23401 hidden,
// 0x23402 private, 0x23403 user-limit check, 0x23404 user-limit edit, 0x23405 password check, 0x23406 password edit, 0x1adb1 OK, 0x1adb4 the error pop-up.
#ifndef _IRCBAN_P_H_
#define _IRCBAN_P_H_

#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simGuiCtrl.h"
#include "simGuiActiveCtrl.h"
#include "simGuiTextWrap.h"
#include "tVector.h"
#include "ircClient.h"
#include "guiTextEdit_p.h"      // SimGui::GuiTextList (every member function of 0x4e2cac-0x4e3b94) and the Tribes TextEdit, as they are
#include <string.h>
#include <stdio.h>

namespace SimGui
{

// RTTI SimGui::GuiButton, 1052 B: a toggle button whose state is the byte at +0x3d8 (read and written by the retail properties dialog 0x4c0ce4 / 0x4c1100).
// Declared only as far as the dialog uses it (the same form as recruitDelegate_p.h / hostDelegate_t.h); the Tribes name is FGUniversalButton.
class GuiButton : public SimpleText
{
public:
   char padButton[0x3d8 - sizeof(SimpleText)];
   bool checked;                            // +0x3d8
};

// 0x4bf958 ctor / 0x4bf974 dtor / 0x4bf9a8 onWake / 0x4bfad0 onSimMessageEvent / 0x4bfc44 processEvent / 0x4bfc5c onMessage (thunk 0x4bff1c)
class GuiIRCBanControl : public Control
{
private:
   typedef Control Parent;
public:
   IRCClient *objIRCClient;                 // +0x1ac (onWake: manager->findObject(0x2e))
   ActiveCtrl *ban;                         // +0x1b0 (tag 0x233f5)
   ActiveCtrl *unban;                       // +0x1b4 (tag 0x233f6)
   GuiTextList *list;                       // +0x1b8 (tag 0x233f4)
   TextEdit *edit;                          // +0x1bc (tag 0x233f3)
   bool fGotBanList;                        // +0x1c0 (set by the ban-list message)
   bool fGotUserInfo;                       // +0x1c1 (set by the end-of-WHO message)

   GuiIRCBanControl();
   virtual ~GuiIRCBanControl();
   virtual bool processEvent(const SimEvent *event);             // slot 8
   virtual void onWake();                                        // slot 44
   virtual DWORD onMessage(SimObject *sender, DWORD msg);        // Responder::onMessage
   bool onSimMessageEvent(const SimMessageEvent *event);
   DECLARE_PERSISTENT(GuiIRCBanControl);
};

// 0x4c0c7c ctor / 0x4c0cb0 dtor / 0x4c0ce4 onWake / 0x4c1100 onMessage (thunk 0x4c17e4)
class GuiIRCChannelPropsControl : public Control
{
private:
   typedef Control Parent;
public:
   IRCClient *objIRCClient;                 // +0x1ac (ctor stores 0, onWake: manager->findObject(0x2e))
   bool fCanSetTopic;                       // +0x1b0
   bool fCanSetProps;                       // +0x1b1

   GuiIRCChannelPropsControl();
   virtual ~GuiIRCChannelPropsControl();
   virtual void onWake();                                        // slot 44
   virtual DWORD onMessage(SimObject *sender, DWORD msg);        // Responder::onMessage
   DECLARE_PERSISTENT(GuiIRCChannelPropsControl);
};

};
#endif
