// Reconstruction (retail 1.000), Starsiege-only: SimGui::RecordingController, private header of recon/program/code/recordingController*.cpp
// (nothing else includes it). The class name is from retail RTTI (verified, type descriptor 0x4c9b80); every member name is a GUESS
// (confidence 0.3-0.4), the control tags come from the retail code.
//
// RTTI 440 B (0x1b8), base SimGui::Control (0x1ac); vtable 0x6e70f0 (52 slots, Control has 51), Responder vtable 0x6e71c8 at +0x6c.
// Layout (constructor 0x54c770 zeroes +0x1ac and +0x1b0; onWake 0x54c7d0 fills all three from the content by tag):
//   +0x1ac  Control   *recordButton   tag 0x23387 (GUESS 0.3: the message 0x23387 of the record handler is this control's)
//   +0x1b0  TextEdit  *nameEdit       tag 0x23386 (its text is the recording name: getText in the record handler)
//   +0x1b4  SimpleText *timeoutText   tag 0x23388 (setText at vtable +0x104 = slot 65, like SimpleText elsewhere; shows the
//                                     "$Pref::RecordTimeOut" setting through the tags 0x1fe83 (a format) and 0x1fe84)
//   = 0x1b8.
// Slot 7 is the deleting destructor 0x54c79c, slot 44 onWake 0x54c7d0, slot 51 the Responder::onMessage override 0x54c878
// (a new primary slot, like the GuiActiveArray::onKeyDown override); the Responder-vtable entry is the 8-byte thunk 0x54c910.
#ifndef _RECORDINGCONTROLLER_H_
#define _RECORDINGCONTROLLER_H_

#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiActiveCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextEdit.h"
#include "simTagDictionary.h"
#include <string.h>
#include <stdio.h>

extern bool validateSaveName(const char *name, SimGui::Canvas *canvas);   // 0x4bf3a0

namespace SimGui
{

class RecordingController : public Control
{
private:
   typedef Control Parent;

public:
   Control    *recordButton;     // +0x1ac
   TextEdit   *nameEdit;         // +0x1b0
   SimpleText *timeoutText;      // +0x1b4

   DECLARE_PERSISTENT(RecordingController);            // slot 5: getClass 0x4c5b8c (the 8-byte block of getClass functions, not in this file)

   RecordingController();                              // 0x54c770
   ~RecordingController();                             // 0x54c79c (slot 7, the deleting destructor)
   void onWake();                                      // 0x54c7d0 (slot 44)
   DWORD onMessage(SimObject *sender, DWORD msg);      // 0x54c878 (slot 51; thunk 0x54c910)
};

};

#endif
