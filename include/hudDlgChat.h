// Reconstruction (retail 1.000, Starsiege-only; run `dlgchat` 2026-11-28). Private header of hudDlgChat*.cpp (SimGui::HudDlgChat) and
// hudDlgPref*.cpp (SimGui::HudDlgPrefPopUp). simGuiHud2.h declares only HudDlgScoreBoard of the three HUD dialogs and is shared (never edited here),
// so the two other dialogs are declared in this file on top of it. Layouts from the retail constructors and functions (comments at each class);
// every member name is a GUESS (0.2-0.3).
#ifndef _HUDDLGCHAT_H_
#define _HUDDLGCHAT_H_

#include "simGuiHud2.h"
#include "ircTextEdit_p.h"   // GuiIRCTextEdit; GuiTextEdit (constructor 0x4e269c) comes through it from guiTextEdit_p.h

namespace SimGui
{

// One size mode of the chat dialog (0x14 B; two of them at 0x280): where the text field sits and its font tag. The inline empty constructor is
// retail 0x5285ec (a bare `ret`, passed to the vector constructor 0x6b01ec by the dialog constructor 0x5281e0).
struct HudChatEditSet
{
   Point2I pos;                    // +0x00 (10, 20 / 15, 30; slot 65 copies it to the field's position 0x19c)
   Point2I size;                   // +0x08 (260 x 24 / 300 x 24; slot 65 copies size.x to the field's extent.x 0x1a4)
   Int32 fontTag;                  // +0x10 (0x24a48 / 0x24a49: slot 65 passes it to the field's setFontHL)
   HudChatEditSet() {}
};

// retail RTTI SimGui::HudDlgChat 696 B = 0x2b8, base HudTitleWin, vtable 0x6df6f8 (67 slots), Responder vtable 0x6df80c at +0x6c;
// file 0x528130-0x528638 (bounds: recon/program/code/hudDlgChat.cpp).
class HudDlgChat : public HudTitleWin
{
public:
   DECLARE_PERSISTENT(HudDlgChat);   // getClass 0x4c5d2c (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44)
   HudChatEditSet editSets[2];       // 0x280
   GuiTextEdit *edit;                // 0x2a8 (created by onAdd; the Return key sends its text)
   Int32 tellType;                   // 0x2ac (the tag of "$Tell::Type": 0x1fc79..0x1fc7c all / target / team / ...; GUESS meaning)
   Int32 tellTarget;                 // 0x2b0 ("$Tell::Target": the ghost id when tellType is 0x1fc7a)
   Int32 unk2b4;                     // 0x2b4 (not touched by the functions of this file)

   HudDlgChat();                     // 0x5281e0
   virtual bool onAdd();             // slot 13, 0x5282cc
   virtual void onWake();            // slot 44, 0x528448
   virtual void onKeyDown(const Event &event);   // slot 59, 0x5284bc
   virtual void hudSlot65(int);      // 0x5283bc
};

};

#endif
