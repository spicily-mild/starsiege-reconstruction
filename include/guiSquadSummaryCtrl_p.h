// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSquadSummaryCtrl, the squad summary panel of the campaign screens (squad logo,
// squad name, per pilot a name and a kill count). Private header of recon/program/code/simGuiSquadSummaryCtrl*.cpp (nothing else
// includes it). Name from the retail RTTI (verified: SimGui::GuiSquadSummaryCtrl 436 B = 0x1b4, base SimGui::Control@0 (0x1ac), vtable 0x6d6508,
// 51 slots, slot 7 = deleting destructor 0x4dadd8, slot 44 = onWake 0x4dae0c, Responder vtable 0x6d65dc at +0x6c). Member names are GUESSES (0.3).
// Sources read first (scripts/sources.py GuiSquadSummaryCtrl, setBitmap): no Tribes relative; SaveGame.h (gSaveGame: str16e8 = squad logo
// bitmap name, str16ec = squad name, current[4], Pilot::kills/name) and guiButton_p.h (GuiButton::setBitmap 0x4d71d8) are used as they are.
//   +0x1ac GuiButton *logo    control with tag 0x23443, set to the bitmap named gSaveGame.str16e8 (0x74d854)
//   +0x1b0 SimpleText *name   control with tag 0x23444, shows gSaveGame.str16ec (0x74d858)
// The four pilot rows (tags 0x23445+i name, 0x23449+i kills) are locals of onWake.
#ifndef _GUISQUADSUMMARYCTRL_P_H_
#define _GUISQUADSUMMARYCTRL_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "guiButton_p.h"
#include "SaveGame.h"
#include <stdio.h>

namespace SimGui
{

class GuiSquadSummaryCtrl : public Control
{
public:
   GuiButton *logo;                      // +0x1ac
   SimpleText *name;                     // +0x1b0
   GuiSquadSummaryCtrl();
   ~GuiSquadSummaryCtrl();               // slot 7, 0x4dadd8
   virtual void onWake();                // slot 44, 0x4dae0c
};

};

#endif
