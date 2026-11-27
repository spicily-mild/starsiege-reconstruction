// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiYNButton, a two-half "yes / no" toggle button of the game's dialogs. Private
// header of recon/program/code/simGuiYNButton*.cpp (nothing else includes it). Class name from the retail RTTI (verified); every member and
// function name except the vtable overrides is a GUESS (confidence 0.2-0.4). Sources (scripts/sources.py GuiYNButton, SimpleText; 2026-11-27):
// no line on GuiYNButton in recon, Tribes, the forks or the June 1999 debug build; the base SimpleText is Tribes simGuiSimpleText.h (used as
// it is; layout verified by the swapped sibling GuiButton: hFont +0x1cc, hFontHL +0x1d0, textVPosDelta +0x2d8, size 0x2e0). The code follows
// the swapped sibling GuiButton (guiButton_p.h: same idioms for the click sound, the bitmap array, the frame drawing).
//
// RTTI (verified): SimGui::GuiYNButton 756 B (0x2f4), base SimGui::SimpleText@0, vtable 0x6d6774 (67 slots: SimpleText's 66 and onMouseEnter
// at slot 66), Responder vtable 0x6d6888 at +0x6c (17 slots; ten 8-byte thunks 0x4dbfd0-0x4dc018).
// Layout (constructor 0x4db344; inspectRead 0x4dbcd4 / inspectWrite 0x4dbd40; write 0x4dbf24 / read 0x4dbf80; renders 0x4db52c / 0x4db8ec):
//   +0x2e0 Int32 yesMessage     message sent by onAction when the "yes" half is selected (inspect tag 0x61a91, filter "*"; persisted first)
//   +0x2e4 Int32 noMessage      message of the "no" half (inspect tag 0x61a92)
//   +0x2e8 Int32                never read or written in this file (the gap between noMessage and the resource handle)
//   +0x2ec Resource<GFXBitmapArray> pba   7 frame bitmaps (tag 0x29819 from onAdd): 0 disabled, 1-3 unselected (normal, focus, pressed),
//                               4-6 selected; the left half draws bitmap n, the right half the same bitmap flipped in x
//   +0x2f0 bool yes             which half is selected (ctor true; mouse down sets it from the click x, Return toggles it)
#ifndef _GUIYNBUTTON_P_H_
#define _GUIYNBUTTON_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include "simBase.h"
#include "simResource.h"
#include "resManager.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simTagDictionary.h"
#include "soundFX.h"
#include "inspect.h"

namespace SimGui
{

class GuiYNButton : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Int32 yesMessage;                         // +0x2e0
   Int32 noMessage;                          // +0x2e4
   Int32 field2e8;                           // +0x2e8 (unknown, never used here)
   Resource<GFXBitmapArray> pba;             // +0x2ec
   bool yes;                                 // +0x2f0
   char pad2f1[3];

   GuiYNButton();                                        // 0x4db344
   virtual void onAction();                              // slot 52, 0x4db394
   virtual void onMouseEnter(const Event &event);        // slot 66 (also a Responder override), 0x4db3c4
   void onMouseDown(const Event &event);                 // slot 54, 0x4db3fc
   void onKeyDown(const Event &event);                   // slot 59, 0x4db464
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4db4a8
   void renderYes(GFXSurface *sfc, Point2I offset);      // 0x4db52c (GUESS 0.3): the left half, text tag 0x1fc08
   void renderNo(GFXSurface *sfc, Point2I offset);       // 0x4db8ec (GUESS 0.3): the right half, text tag 0x1fc09
   void inspectRead(Inspect *insp);                      // slot 11, 0x4dbcd4
   void inspectWrite(Inspect *insp);                     // slot 12, 0x4dbd40
   bool onAdd();                                         // slot 13, 0x4dbdf0
   void loadBitmaps(Int32 tag);                          // 0x4dbe30 (GUESS 0.3)
   DECLARE_PERSISTENT(GuiYNButton);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4dbf24
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4dbf80
};

};

#endif
