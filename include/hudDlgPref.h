// Reconstruction (retail 1.000, Starsiege-only; run `dlgchat` 2026-11-28). Private header of hudDlgPref*.cpp: SimGui::HudDlgPrefPopUp (the key-map
// preferences pop-up of the HUD), declared on top of the shared simGuiHud2.h (never edited here). Layout from the retail constructor 0x528984 and
// onAdd 0x528acc / slot 65 0x529014; every member name is a GUESS (0.2-0.3).
#ifndef _HUDDLGPREF_H_
#define _HUDDLGPREF_H_

#include "simGuiHud2.h"
#include "simGuiSimpleText.h"
#include "guiCombo_p.h"

namespace SimGui
{

// GuiTextList / GuiComboTextList / GuiComboBox: guiCombo_p.h (minimal stand-ins stood here until 2026-11-28: guiTextEdit_p.h's Sfx::Manager stand-in
// clashed with soundFX.h, W-035).

// One size mode of the pop-up (0x30 B; two at 0x280). The empty inline constructor is retail 0x529628 (a bare `ret`, given to the vector constructor).
struct HudPrefSet
{
   Int32 margin;          // +0x00 (1 / 2)
   Int32 frameTag;        // +0x04 (0x2981d / 0x2981c: the scroll control's bitmap array)
   Point2I pos;           // +0x08 (the scroll control's position: margin, title height + margin; onAdd)
   Point2I size;          // +0x10 (the scroll control's size; onAdd)
   Int32 f18, f1c, f20, f24, f28, f2c;   // +0x18..+0x2c (row geometry of slot 65: 8 24 30 5 -1 21 / 11 24 80 3 -2 21; GUESSES)
   HudPrefSet() {}
};

// retail RTTI SimGui::HudDlgPrefPopUp 744 B = 0x2e8, base HudTitleWin, vtable 0x6dfb20 (68 slots: slot 67 is Responder::onMessage's override, 0x528e8c),
// Responder vtable 0x6dfc38 at +0x6c. File 0x528890-0x529684 (bounds: recon/program/code/hudDlgPref.cpp).
class HudDlgPrefPopUp : public HudTitleWin
{
public:
   DECLARE_PERSISTENT(HudDlgPrefPopUp);   // getClass 0x4c5d3c
   HudPrefSet prefSets[2];           // 0x280
   Control *scroll;                  // 0x2e0 (GuiScrollCtrl made by onAdd, 612 B)
   Control *content;                 // 0x2e4 (the ActiveCtrl it scrolls)

   HudDlgPrefPopUp();                // 0x528984
   virtual bool onAdd();             // slot 13, 0x528acc
   virtual void onRemove();          // slot 14, 0x528fd0
   virtual void onWake();            // slot 44, 0x528e78
   virtual void hudSlot65(int);      // 0x529014
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 67 (Responder::onMessage), 0x528e8c
   void fillKeyMapList();            // 0x52958c (GUESS 0.3: adds KeyMaps\*.cs to the list and selects $client::InputConfig)
};

};

#endif
