// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/fearGuiIRCJoinControl.cpp (SimGui::GuiIRCJoinControl,
// the IRC "join channel" dialog's control; Tribes FearGui::FGIRCJoinControl, tribes/program/code/fearGuiIRCJoinControl.cpp, is its later form).
// RTTI 688 B (0x2b0): base SimGui::Control (0x1ac), vtable 0x6ce0e8 (52 slots; slot 7 dtor 0x4c24f0, slot 8 processEvent 0x4c285c, slot 44
// onWake 0x4c2524, slot 51 = the Responder::onMessage override 0x4c260c through the thunk 0x4c28d8). Layout from onWake / onMessage:
//   +0x1ac IRCClient *objIRCClient (onWake: manager->findObject(0x2e), as GuiIRCView), +0x1b0 char szChannel[256] (onMessage 0x1adb2 clears
//   its first byte; 0x2b0 - 0x1b0 = 256 as in Tribes).
// Control tags (retail numbers; Tribes names IDCTG_IRCDLG_JOIN_*): 0x233cc EDT_CHANNEL, 0x233cd LBX_CHANNELS, 0x233ce a scrolling control
// beside the list (no Tribes counterpart: 0x4fa2b0 switches it), 0x233cf CHK_LISTALL, 0x233d0 EDT_PASSWORD.
// Stand-ins (GUESS names 0.4; the classes live in the previous file, retail 0x4c03b4-0x4c0690, not yet reconstructed): the channel list
// control (Tribes FGIRCChannelList; retail RTTI SimGui::GuiIRCChannelFancyList), the edit that gets the list (Tribes FGIRCActiveTextEdit)
// and the scroll control. Only the functions this file calls are declared; their addresses are in the comments.
#ifndef _IRCJOIN_P_H_
#define _IRCJOIN_P_H_

#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simGuiCtrl.h"
#include "simGuiActiveCtrl.h"
#include "tVector.h"
#include "ircClient.h"
#include "ircConnect_p.h"
#include "ircChannelList_p.h"
#include <string.h>
#include <stdio.h>

namespace SimGui
{
// W-040 resolved for the list: the real class is in ircChannelList_p.h (recon/program/code/fearGuiIRCChannelList.cpp, 0x4bff24-0x4c0c7c);
// the stand-in name stays as a typedef (tables/placeholder_names.csv).
typedef GuiIRCChannelFancyList GuiIRCChannelList;

// Stand-in, renamed (144th, run activetextedit): the real class is SimGui::GuiActiveTextEdit (retail RTTI; fearGuiIRCActiveTextEdit.h, base
// GuiTextEdit). That header cannot be included here: it pulls simGuiTextEdit.h / guiTextEdit_p.h, which clash with ircConnect_p.h's stand-ins
// TextEdit and GuiTextList (workarounds.csv). The class keeps the real NAME so the call links to associateList 0x4bdbe8; was GuiIRCActiveTextEdit.
class GuiActiveTextEdit : public TextEdit
{
public:
   void associateList(GuiIRCChannelList *list);                        // 0x4bdbe8 (stores list at +0x45c)
};
typedef GuiActiveTextEdit GuiIRCActiveTextEdit;

class GuiFancyScrollList_g : public Control    // GUESS: stand-in for GuiFancyScrollList
{
public:
   void setEnabled(bool on);                                           // 0x4fa2b0 (GUESS name 0.3: +0x1b0 child +0x250 = !on, +0x1ac +0x1b4 = on)
};

// One entry of the default-channel vector at 0x74c0ec (name at +0xc, topic at +0x10). GUESS names 0.3.
struct DefaultChannel { char pad[0xc]; const char *name; const char *topic; };
struct DefaultChannelSlot { int key; DefaultChannel *entry; };
extern Vector<DefaultChannelSlot> defaultChannels;                     // 0x74c0ec (size +0, array +0xc)

class GuiIRCJoinControl : public Control
{
private:
   typedef Control Parent;
public:
   IRCClient *objIRCClient;                                      // +0x1ac
   char szChannel[256];                                          // +0x1b0

   GuiIRCJoinControl();                                          // 0x4c24d4
   virtual ~GuiIRCJoinControl();                                 // 0x4c24f0 (slot 7)
   virtual bool processEvent(const SimEvent *event);             // 0x4c285c (slot 8)
   virtual void onWake();                                        // 0x4c2524 (slot 44)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);        // 0x4c260c (Responder::onMessage, thunk 0x4c28d8)
   void getDefaultChannelList();                                 // 0x4c2580
   bool onSimMessageEvent(const SimMessageEvent *event);         // 0x4c2784
   DECLARE_PERSISTENT(GuiIRCJoinControl);
};

};
#endif
