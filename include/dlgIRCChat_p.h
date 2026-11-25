// Private header of recon/program/code/dlgIRCChat.cpp and its parts (reconstruction, retail 1.000, Starsiege-only; nothing else includes it).
// The Tribes file program/code/dlgIRCChat.cpp (class IRCChatDelegate, gui classes FGIRCNicknames, FGIRCTextEdit, FGUniversalButton from Fear*
// headers that are not in the Tribes tree) is NOT the retail form: retail 1.000 has SimGui::IRCDelegate (RTTI 180 B = 0xb4, base Delegate,
// vtable 0x6e0250, 34 slots, Responder vtable 0x6e02e0), a chat window that caches ten controls by tag in the class (the Tribes file looks them up
// on every message), runs a refresh timer in preRender and handles the IRC dialogs of Starsiege (IRCOptions, IRCJoin, IRCAway, ... .dlg).
// Layout evidence (retail 0x52ab74-0x52c498, Ghidra export, retdis):
//   Delegate (SimObject 0x4c, Responder at +0x4c, mbDeleteOnLoseContent +0x54, 0x58 B)
//   +0x58 Timer (0x18 B; ctor 0x55dcb8 inline, reset 0x55dcf4, getElapsed 0x55dd14: the list refresh runs every 0.1 s, preRender 0x52b1a4)
//   +0x70 Canvas*   (found as "simCanvas", onAdd)            +0x74 Int32 shownChannelId (id of the channel the view shows; ctor -1)
//   +0x78 IRCClient* (manager->findObject(IRCClientObjectId), onAdd)
//   +0x7c char dialogDepth (counts the IRC dialogs pushed above the chat: 0x52bdb4 +1, 0x52bebc -1; ctor 0)
//   +0x80 DWORD pendingMsg (the button message to repeat after the away dialog; ctor 0)
//   +0x84 scroll control (retail 0x5c9d98 sets its scroll position)   +0x88 GuiIRCView*   +0x8c SimpleText* (the status line, tag 0x233c1)
//   +0x90 GuiIRCChannelListBox* (tag 0x233b3)   +0x94 GuiIRCPeopleListBox* (tag 0x233b4)   +0x98 / +0x9c / +0xa0 buttons (tags 0x233c0, 0x233bc, 0x233bd)
//   +0xa4 (0x233b8, join button) +0xa8 (0x233b7, options button)   +0xac the command line text edit (tag 0x233b6)
//   +0xb0 Message* (the last message of the shown channel that is in the view; ctor 0)   = 0xb4.
// All member and function names below are GUESSES (0.3-0.5) except the class names (RTTI) and the IRCClient / Control / Canvas names.
#ifndef _DLGIRCCHAT_P_H_
#define _DLGIRCCHAT_P_H_
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "simBase.h"
#include "simEv.h"
#include "console.h"
#include "tVector.h"
#include "base.h"
#include "timer.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiSimpleText.h"
#include "simGuiActiveCtrl.h"
#include "simGuiTextEdit.h"
#include "simGuiTextWrap.h"
#include "simGuiScrollCtrl.h"
#include "simTagDictionary.h"
#include "ircClient.h"
#include "guiIRCListBox.h"
#include "guiIRCView.h"
#include "simGuiHelpCtrl.h"

struct TextList_g                                                // the text list's real (twin) name: findEntry 0x4e3280 is swapped elsewhere
{
   int findEntry(const char *text);                              // 0x4e3280
};

namespace SimGui
{

// placeholders for classes whose retail code lies in other files (names GUESSES)
// HelpCtrl is the real SimGui::HelpCtrl (simGuiHelpCtrl.h, Tribes header; class_layout.py: 436 B = retail RTTI; its file
// SimGuiHelpCtrl.cpp is swapped); was a pad stand-in until 2026-11-25 (W-017)
class GuiIRCHelpCtrl : public HelpCtrl                           // RTTI 1208 B = 0x4b8; constructor 0x4c1d3c (file fearGuiIRCHelpCtrl, not written)
{
public:
   char pad[1208 - 436];
   GuiIRCHelpCtrl();                                             // 0x4c1d3c
};

class IRCList_dc : public GuiIRCListBox                          // the two list boxes: retail 0x4c4fb0 / 0x4c4f28 (GUESS names, members of GuiIRCListBox)
{
public:
   void clearRows();                                             // 0x4c4fb0 (clears the text list and the three icon vectors)
   void addRow(const char *text, Int32 icon1, Int32 icon2, UInt32 flags);   // 0x4c4f28
   void setSelected(int row);                                    // 0x4e3838
   const char *getSelectedText();                                // 0x4e388c
   void setIconColumns(int n);                                   // 0x4c4b6c (8 B: iconColumns = n)
};

class IRCTextEdit_dc : public TextEdit                           // RTTI SimGui::GuiIRCTextEdit 1136 B (retail 0x4c3f24..); only the members this file calls
{
public:
   void addHistory(const char *line);                            // 0x4c3c2c (GUESS 0.3: pushes the entered line onto the command history, 248 B)
};

class StatusText_dc : public SimpleText                          // SimpleText with its font handle made reachable
{
public:
   Resource<GFXFont> &getFont() { return hFont; }                // +0x1cc
};

class UnivButton_dc : public ActiveCtrl                          // a toggle button of the invited dialog (tag 0x233ea; +0x3d8 = its state; GUESS)
{
public:
   char pad[0x3d8 - sizeof(ActiveCtrl)];
   bool set;                                                     // +0x3d8
};

// the scroll control around the chat view is the real SimGui::ScrollCtrl (simGuiScrollCtrl.h; scrollTo 0x5c9d98); was the stand-in ScrollCtrl_dc until 2026-11-25 (W-017)

class IRCDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Timer timer;                         // +0x58
   Canvas *canvas;                      // +0x70
   Int32 shownChannelId;                // +0x74
   IRCClient *ircClient;                // +0x78
   char dialogDepth;                    // +0x7c
   DWORD pendingMsg;                    // +0x80
   ScrollCtrl *scroll;                  // +0x84 (was ScrollCtrl_dc)
   GuiIRCView *view;                    // +0x88
   StatusText_dc *status;                  // +0x8c
   IRCList_dc *channelList;             // +0x90
   IRCList_dc *peopleList;              // +0x94
   ActiveCtrl *btn98;                   // +0x98
   ActiveCtrl *btn9c;                   // +0x9c
   ActiveCtrl *btna0;                   // +0xa0
   ActiveCtrl *btnJoin;                 // +0xa4
   ActiveCtrl *btnOptions;              // +0xa8
   IRCTextEdit_dc *commandLine;         // +0xac
   IRCClient::Message *lastMessage;     // +0xb0

   IRCDelegate();                       // 0x52ab74
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ceb8 (other file)
   virtual ~IRCDelegate();              // slot 7, 0x52abc8
   bool processEvent(const SimEvent *event);   // slot 8, 0x52b18c
   bool onAdd();                        // slot 13, 0x52abfc
   void preRender();                    // slot 23, 0x52b1a4
   void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);   // slot 27, 0x52bdb4
   Int32 onDialogPop(Control *dialogGui, Int32 message);                       // slot 28, 0x52bebc
   void onNewContentControl(Control *oldGui, Control *newGui);                 // slot 29, 0x52adb4
   void onKeyDown(const Event &event);  // slot 32, 0x52b6a0
   DWORD onMessage(SimObject *sender, DWORD msg);                              // slot 33, 0x52b71c

   void pushDialog(const char *dialog);            // 0x52ac5c (GUESS 0.4)
   void findControls(Control *content);            // 0x52ac74 (GUESS 0.4)
   void setActive(bool on);                        // 0x52ad44 (GUESS 0.4)
   bool onSimMessageEvent(const SimMessageEvent *event);   // 0x52aee4 (name from Tribes)
};
};
#endif
