// Reconstruction (retail 1.000), Starsiege-only: SimGui::OmniwebDelegate, a screen delegate with two modes (a video/list mode and a text
// mode) switched by four controls. Private header of recon/program/code/omniwebDelegate*.cpp (nothing else includes it). The RTTI name
// SimGui::OmniwebDelegate is verified (92 B = 0x5c, base SimGui::Delegate@0 (0x58), vtable 0x6e61e8, 33 slots, Responder vtable 0x6e6274
// at +0x4c); every method and member name below is a GUESS (confidence 0.2-0.3, from the retail code only; no strings but "simCanvas").
// Sources read first (scripts/sources.py OmniwebDelegate, formatControlString, descriptionTag, 0x4e1b58, 0x507fe4): no Tribes or fork
// counterpart; the controls are GuiScanXList (RTTI 0x4ca00c, descriptionTag 0x507390), SmackerCtrl (0x4c8790, open(tag) 0x4e1b58),
// TextFormat (0x4c225c, formatControlString 0x5b7710) and GuiEncyList (0x4ca084, selectedText 0x507fe4).
//
// File bounds (decided 2026-11-28): code 0x54155c-0x541950. 0x54155c (the constructor, vtable 0x6e61e8) is the first function of the file:
// the function before it (0x541460, 252 B) belongs to the previous file (VehDepotDelegate); the next file starts with the SaveLoadDelegate
// constructor 0x541950. After the thunk of slot 32 (0x541854) comes the inline helper set 0x54185c-0x541950 (field getters and a
// Timer wrapper); data: the literal "simCanvas" 0x6e61cf, then the vtable 0x6e61e8 and the Responder vtable 0x6e6274.
//
// Layout: +0x00 SimObject, +0x4c Responder (Delegate = 0x58 B), +0x58 Canvas *canvas (onAdd: findObject("simCanvas") - 0x150; the
// constructor clears it), total 0x5c (RTTI 92 B).
#ifndef _OMNIWEBDELEGATE_P_H_
#define _OMNIWEBDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "simGuiTextFormat.h"
#include "guiScanXList.h"
#include "smackerCtrl.h"
#include "guiEncyList_p.h"

// retail 0x74c2fc is gSaveGame.campaign (SaveGame +0x190 of 0x74c16c), through guiEncyList_p.h -> SaveGame.h; its flag30 is read by onMessage

namespace SimGui
{
class OmniwebDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58

   OmniwebDelegate();                      // 0x54155c
   virtual bool onAdd();                   // slot 13, 0x5415b0 (the first out-of-line virtual: the key function, so this file emits the vtable)
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce70 (persistent.cpp; without this declaration the vtable slot is Persistent::Base's 0x565208)
   virtual void onRemove();                // slot 14, 0x5415ec
   virtual void onGainDelegation();        // slot 25, 0x541594 (empty)
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x541598
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x541678 (thunk 0x541854 for the Responder)

   void setMode(bool on);                  // 0x5415f4 (GUESS 0.2)
   void updateVideo();                     // 0x541710 (GUESS 0.2)
   void updateText();                      // 0x541798 (GUESS 0.2)
};
};

#endif
