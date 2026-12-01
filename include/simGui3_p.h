// Reconstruction (retail 1.000), Starsiege-only: SimGui::ProfileDelegate, the "new pilot profile" screen. Private header of
// recon/program/code/simGui3*.cpp (nothing else includes it; persistent_p.h has the older stub of the class, not included here).
// Evidence: RTTI SimGui::ProfileDelegate 92 B = 0x5c, base Delegate (0x58), vtable 0x6e2124, Responder vtable 0x6e21b0; ctor 0x5302d4,
// dtor 0x530304 (slot 7), onAdd 0x530338 (slot 13), slot 29 0x530374, slot 32 0x530598, thunk 0x530a28. +0x58 canvas ("simCanvas" - 0x150).
// Sources read (scripts/sources.py ProfileDelegate, FindFirstFile): mainMenuDelegate.cpp has the same "campaign\\*" loop; GuiTextList and
// GuiComboBox are the re-declarations of guiTextEdit_p.h / guiCombo_p.h. All method names are GUESSES (0.2-0.3).
#ifndef _SIMGUI3_P_H_
#define _SIMGUI3_P_H_
#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "guiCombo_p.h"
#include "guiProfilePack_p.h"
#include "guiButton_p.h"
#include "SaveGame.h"
#include "simGuiTextEdit.h"
namespace SimGui { void playIntroCinematic(SimManager *manager, Canvas *canvas); }   // 0x53fb3c (spMainDelegate_p2.cpp)

namespace SimGui
{
class ProfileDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58

   ProfileDelegate();                      // 0x5302d4
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce70.. (persistent.cpp)
   virtual ~ProfileDelegate();             // slot 7, 0x530304
   virtual bool onAdd();                   // slot 13, 0x530338
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x530374 (GUESS: fills the pilot-type combo)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x530598

   void showPage(int tag);                 // 0x53054c (GUESS 0.2: shows the control with this tag of two, hides the other)
};
};
#endif
