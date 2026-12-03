// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiChatRecieve and SimGui::GuiChatController, the chat panel of the wait room
// (the log of the received chat lines and the row of "send to" check buttons). Private header of recon/program/code/simGuiChatRecieve*.cpp
// (nothing else includes it). Class names are from the retail RTTI (verified; "Recieve" is the retail spelling); every member and function
// name except the vtable overrides is a GUESS (confidence 0.3 unless noted).
//
// RTTI (verified, tables/class_diff_retail_1004.csv): SimGui::GuiChatRecieve 748 B (0x2ec), base SimGui::SimpleText@0 (0x2e0), vtable 0x6d9a5c
// (66 slots), Responder vtable 0x6d9b6c at +0x6c. SimGui::GuiChatController 432 B (0x1b0), base SimGui::Control@0 (0x1ac), vtable 0x6d9bfc (53
// slots: Control's 51 plus onMessage 51 and onKeyDown 52, both Responder overrides), Responder vtable 0x6d9cd8.
//
// GuiChatRecieve layout (constructor 0x4f519c, onAdd 0x4f51d0, resize 0x4f5320, layout 0x4f53ec, addMessage 0x4f5584):
//   +0x2e0 GuiScrollCtrl *scroll   created by onAdd (operator new 0x264 = RTTI 612 B of GuiScrollCtrl, constructor 0x4deb00, vertical bar always
//                                  on, no horizontal bar, bitmap array tag 0x29811), a child of this control
//   +0x2e4 Control *list           the content of the scroll control (a plain Control, stable set), the lines are its children: at most 30
//                                  GuiTextFormat lines (addMessage recycles the oldest one when it is full)
//   +0x2e8 bool followBottom       true: the view stays at the newest line (set by onPreRender, 0x4f539c: the last line is inside the view)
// GuiChatController layout (constructor 0x4f597c, onWake 0x4f5c28): +0x1ac GuiActiveArray *array: the control with tag 0x22922 found by
//   onWake; its children are GuiButton check buttons, one per "send to" target: value 4 = "all" (tag string 0x1fcf0), values 0..3 the four teams
//   (strings 0x1fcf1..0x1fcf4, only when the team flag 0x6b76b8 is set and the team is allowed by the mask 0x6b76bb), values >= 5 one per
//   connected client (the client's manager id, text = its name).
//
// Sources checked (scripts/sources.py, 2026-11-26): GuiChatRecieve / GuiChatController are in no Tribes tree and no fork; the nearest relatives are
// HudMtrChatRecieve::addLine (simGuiHudChat.cpp, 0x524ef8: the same line-building code) and dlgIRCChat.cpp ($Dlg::Error + root->onMessage(0, 0x1adb4)).
// Classes used as they are: GuiActiveArray (guiActiveList.h), ActionCoordinator / ChatDispatcher (actionCoordinator.h), PlayerManager (PlayerManager.h),
// GuiTextFormat and HudChatMsg (simGuiHud2.h, reached through actionCoordinator.h), Sfx::Manager (soundFX.h), TextEdit (Tribes simGuiTextEdit.h),
// GuiTextEdit (guiTextEdit_p.h: only the member lastKey +0x458 is read, so a small view class below instead of that heavy header).
#ifndef _GUICHATRECIEVE_P_H_
#define _GUICHATRECIEVE_P_H_

#include <g_surfac.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simGuiScrollCtrl.h"
#include "simGuiTextEdit.h"
#include "guiActiveList.h"
#include "PlayerManager.h"
#include "actionCoordinator.h"
#include "soundFX.h"
#include "console.h"
#include "simTagDictionary.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>

namespace SimGui
{

// retail 1.000: GuiScrollCtrl (612 B, ctor 0x4deb00) is a Starsiege-only ScrollCtrl subclass with no members of its own (simGuiFancyList.h
// declares the same class; the constructor is in another file)
class GuiScrollCtrl : public ScrollCtrl
{
   typedef ScrollCtrl Parent;
public:
   GuiScrollCtrl();                                    // 0x4deb00
};

// GuiButton (RTTI 0x4c834c, 1052 B = 0x41c, base SimpleText): the check-box style toggle button (recruitDelegate_p.h declares the same stand-in)
class GuiButton : public SimpleText
{
public:
   char pad2e0[0x3d8 - sizeof(SimpleText)];
   bool checked;                           // +0x3d8
   char pad3d9[0x410 - 0x3d9];
   int value;                              // +0x410 the target id this button stands for
   char pad414[0x41c - 0x414];
   GuiButton();                            // 0x4d6fb8
   void setStyle(Int32 style);             // 0x4d8878 (GUESS 0.2; Int32 as guiButton_p.h: simGuiButton_x2 defines @setStyle$qqrl)
};

// the chat edit field: SimGui::GuiTextEdit (RTTI 1116 B, base TextEdit 0x43c); only lastKey (+0x458, the DirectInput code of the last key down) is read
class GuiTextEdit : public TextEdit
{
public:
   char pad43c[0x458 - sizeof(TextEdit)];
   BYTE lastKey;                           // +0x458
};

// setFontSet (0x4c4624, guiIRCView.cpp)
extern void setFontSet(TextFormat *msg, Int32 fontSet);

class GuiChatRecieve : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   GuiScrollCtrl *scroll;                  // +0x2e0
   Control *list;                          // +0x2e4
   bool followBottom;                      // +0x2e8 (GUESS name)

   GuiChatRecieve();                       // 0x4f519c
   virtual ~GuiChatRecieve();              // slot 7 (0x4cc6b4, another file)
   virtual bool onAdd();                   // slot 13, 0x4f51d0
   virtual void onRemove();                // slot 14, 0x4f5318
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4f52f4
   virtual void resize(const Point2I &newPosition, const Point2I &newExtent);          // slot 32, 0x4f5320
   virtual void onPreRender();             // slot 43, 0x4f539c
   virtual void onWake();                  // slot 44, 0x4f52b4
   void layout();                          // 0x4f53ec (GUESS name 0.3)
   void addMessage(HudChatMsg *msg, bool sound);   // 0x4f5584 (GUESS name 0.4: the HUD chat meter's addLine does the same)
   DECLARE_PERSISTENT(GuiChatRecieve);     // slot 5 (0x4c5acc, another file)
};

class GuiChatController : public Control
{
private:
   typedef Control Parent;

public:
   GuiActiveArray *array;                  // +0x1ac

   GuiChatController();                    // 0x4f597c
   virtual ~GuiChatController();           // another file
   virtual bool onAdd();                   // slot 13, 0x4f59a0
   virtual void onRemove();                // slot 14, 0x4f59b8
   virtual void onDeleteNotify(SimObject *obj);   // slot 18, 0x4f59d8
   virtual void removeObject(SimObject *obj);     // slot 24, 0x4f59c0
   void onClientAdded(int id);             // 0x4f59f0 (GUESS 0.3; was PageA_g::m4f59f0 in waitRoomDelegate_p.h)
   void onClientRemoved(int id);           // 0x4f5b34 (GUESS 0.3; was PageA_g::m4f5b34)
   void onClientChanged(int id);           // 0x4f5b7c (GUESS 0.3; was PageA_g::m4f5b7c)
   virtual void onWake();                  // slot 44, 0x4f5c28
   bool sendChat(const char *text);        // 0x4f5fec (GUESS name 0.4)
   virtual void onKeyDown(const Event &event);          // slot 52, 0x4f5f2c
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 51, 0x4f623c
   virtual void onPreRender() {}           // slot 43, 0x4f62f8
   virtual void inspectRead(Inspect *insp) { Control::inspectRead(insp); }     // slot 11, 0x4f62fc
   virtual void inspectWrite(Inspect *insp) { Control::inspectWrite(insp); }   // slot 12, 0x4f6304
   DECLARE_PERSISTENT(GuiChatController);
};

};

#endif //_GUICHATRECIEVE_P_H_
