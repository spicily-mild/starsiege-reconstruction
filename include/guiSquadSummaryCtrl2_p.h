// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSquadMissionHistoryCtrl, the "missions seen" panel of the squad screens (squad logo,
// squad name, the list of mission names). Private header of recon/program/code/simGuiSquadSummaryCtrl2*.cpp (nothing else includes it).
// Name from the retail RTTI (verified): vtable 0x6d6644, Responder vtable 0x6d6718 at +0x6c, slot 7 = deleting destructor 0x4db124, slot 44 = onWake
// 0x4db158 (the vtable has the same 51 slots as GuiSquadSummaryCtrl, guiSquadSummaryCtrl_p.h). The constructor stores no member, so the class adds no
// field that the code shows (size not measured here: the RTTI of the brief gave none). onWake name is a GUESS (0.3), as in the sibling class.
// Sources read first (scripts/sources.py TextWrap): TextWrap with getMinYExtent from Tribes simGuiTextWrap.h (recon/include), GuiTextWrap as in
// guiMisBriefController_p.h (RTTI 0x4c94a8, used by the dynamic_cast at 0x4db203), gSaveGame.inventoryNames (+0x1a8, 0x74c314 count, 0x74c320 data).
#ifndef _GUISQUADSUMMARYCTRL2_P_H_
#define _GUISQUADSUMMARYCTRL2_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "guiButton_p.h"
#include "SaveGame.h"
#include <stdio.h>
#include <string.h>

namespace SimGui
{

class GuiTextWrap : public TextWrap                  // RTTI 0x4c94a8, 540 B (constructor 0x4ff88c is in another file)
{
public:
   char pad210[0x21c - 0x210];
   GuiTextWrap();
   virtual ~GuiTextWrap();                           // declared only
   virtual void onAction();                          // slot 52 (as guiMisBriefController_p.h)
};

class GuiSquadMissionHistoryCtrl : public Control
{
public:
   GuiSquadMissionHistoryCtrl();
   ~GuiSquadMissionHistoryCtrl();        // slot 7, 0x4db124
   virtual void onWake();                // slot 44, 0x4db158
   DECLARE_PERSISTENT(GuiSquadMissionHistoryCtrl);   // slot 5 getClass 0x4c5b74 (8 B, returns the TaggedClass 0x6d1180): another TU (the TaggedClass end block), declared only
};

};

#endif
