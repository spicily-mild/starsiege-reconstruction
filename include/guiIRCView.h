// Reconstruction (retail 1.000), Starsiege-only guess name: private header of recon/program/code/guiIRCView.cpp
// (SimGui::GuiIRCView, the IRC chat window's scrolling message view). Nothing else includes it. This is the retail 1.000
// form of Tribes' FearGui::FGIRCView (tribes/program/code/FearGuiIRCView.cpp; the Tribes header fearguiircview.h is not in the
// source tree, the layout below is from retail evidence). Class names are the retail RTTI names (verified); member and helper
// names are the Tribes names where the retail code agrees (the .cpp files tell where it does not), otherwise GUESSES (0.3).
//
// SimGui::GuiIRCView: RTTI 468 B (0x1d4), base SimGui::ActiveCtrl (0x1bc), vtable 0x6cea8c (62 slots), Responder vtable +0x6c.
//   constructor 0x4c4034: ActiveCtrl::ActiveCtrl, the two vtable stores, then +0x1c0 = 0, +0x1c4 = 1 (byte), +0x1c8/+0x1cc/+0x1d0 = 0
//   (the FIFO list), +0x1b4 (ActiveCtrl::active) = 1. Layout:
//   +0x1bc IRCClient *objIRCClient   (written by onWake 0x4c484c from manager->findObject(0x2e); read: getHistorySize at +0x6c)
//   +0x1c0 Int32 iMouseTag           (the cursor tag; 0x224d6 = the hand cursor; returned by slot 40 0x4c40ac)
//   +0x1c4 bool fEnabled             (set by the constructor and by enable() 0x4c4294; nothing in this file reads it)
//   +0x1c8 FIFO<Message> messages    (head +0x1c8, tail +0x1cc, size +0x1d0; Message = { Message *next; GuiIRCActiveTextFormat *msg; })
// Tribes members that retail 1.000 does not have (and the functions that used them): lpmLastRead, dwLastChannelID, fGhosted,
// onPreRender (retail 1.000 keeps Control::onPreRender, slot 43), the "$ConnectedToServer" tests, the
// scroll-to-bottom of addMessage.
#ifndef _GUIIRCVIEW_H_
#define _GUIIRCVIEW_H_

#include <g_surfac.h>
#include <tFifo.h>
#include "simGuiActiveCtrl.h"
#include "simGuiTextFormat.h"
#include "ircClient.h"

namespace SimGui
{

// RTTI SimGui::GuiTextFormat 764 B (0x2fc), base TextFormat (also 0x2fc: compiled sizeof): the retail constructor of the IRC format control runs
// TextFormat::TextFormat and then stores the vtables twice (this class's, then the derived one's), i.e. GuiTextFormat's constructor is
// inline there. Only its size matters here (its virtuals live in another file).
class GuiTextFormat : public TextFormat
{
};

// RTTI SimGui::GuiIRCActiveTextFormat 1020 B (0x3fc), base GuiTextFormat; vtable 0x6ce210, constructor 0x4c28e0 (ctor: +0x2fc = 0, +0x1b4 active = 1),
// setClickAction 0x4c294c, isClickable 0x4c2980 (+0x2fc != 0), setStateOver 0x4c2994 (+0x1ad = flag). Another file's class
// (0x4c28e0-0x4c3e40); declared here only as far as GuiIRCView uses it. Names from Tribes FGIRCActiveTextFormat (verified by the calls).
class GuiIRCActiveTextFormat : public GuiTextFormat
{
public:
   char szAction[256];                       // +0x2fc
   GuiIRCActiveTextFormat();                 // 0x4c28e0
   void setClickAction(const char *lpszAction);   // 0x4c294c
   bool isClickable();                       // 0x4c2980
   void setStateOver(bool fStateOver);       // 0x4c2994
   void onMouseDown(const Event &event);
};

class GuiIRCView : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   // one message line: retail 0x4c4948 (constructor: next = msg = 0), 0x4c4954 (destructor: delete msg), 8 B
   struct Message
   {
      Message *next;
      GuiIRCActiveTextFormat *msg;
      Message();
      ~Message();
   };

   IRCClient *objIRCClient;     // +0x1bc
   Int32 iMouseTag;             // +0x1c0
   bool fEnabled;               // +0x1c4
   FIFO<Message> messages;      // +0x1c8

   GuiIRCView();                // 0x4c4034
   ~GuiIRCView();               // 0x4c4078 (slot 7)

   Int32 getMouseCursorTag();                              // 0x4c40ac (slot 40)
   void onMouseMove(const Event &event);                   // 0x4c40b4 (slot 53)
   void onMouseDown(const Event &event);                   // 0x4c41b4 (slot 54)
   void onMouseLeave(const Event &event);                  // 0x4c4274 (slot 57)
   void enable(bool fEnable);                              // 0x4c4294 (the 6-byte `mov [this+0x1c4],dl`)
   void parseEmbeddedCmds(GuiIRCActiveTextFormat *msg, const char *lpszMsg);   // 0x4c429c
   void addMessage(const char *lpszMsg);                   // 0x4c4668 (GUESS: Tribes name; called from the IRC dialog)
   void clear();                                           // 0x4c47d8
   void onWake();                                          // 0x4c484c (slot 44)
   void onRemove();                                        // 0x4c4890 (slot 14)
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x4c48a4 (slot 30)

   DECLARE_PERSISTENT(GuiIRCView);
};

};

#endif
