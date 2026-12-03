// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPlayerSummaryCtrl, the pilot summary panel (head picture, pilot name, rank, combat
// drops and kills). Private header of recon/program/code/simGuiPlayerSummaryCtrl.cpp. Retail RTTI (verified): 428 B = 0x1ac, base SimGui::Control@0,
// vtable 0x6d6288, 51 slots, Responder vtable 0x6d635c at +0x6c, slot 7 = deleting destructor 0x4da6a4, slot 44 = onWake 0x4da6d8.
// No members of its own (428 B = Control). Names are GUESSES (0.3), the ctor/dtor shape as guiVehicleSummaryCtrl_p.h.
#ifndef _GUIPLAYERSUMMARYCTRL_P_H_
#define _GUIPLAYERSUMMARYCTRL_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simGuiBitmapCtrl.h"
#include "SaveGame.h"
#include <string.h>
#include <stdio.h>

namespace SimGui
{

class GuiPlayerSummaryCtrl : public Control
{
public:
   DECLARE_PERSISTENT(GuiPlayerSummaryCtrl);   // slot 5 getClass 0x4c5b4c (8 B): another TU, declared only
   GuiPlayerSummaryCtrl();               // 0x4da688
   ~GuiPlayerSummaryCtrl();              // slot 7, 0x4da6a4
   virtual void onWake();                // slot 44, 0x4da6d8
};
typedef char GuiPlayerSummaryCtrl_size_check[sizeof(GuiPlayerSummaryCtrl) == 0x1ac ? 1 : -1];

};

#endif
