// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPilotSummaryCtrl, the pilot summary panel of the squad screen (portrait, name, rank,
// accuracy, skill, birth data and the biography text of one pilot). Private header of recon/program/code/simGuiPilotSummaryCtrl_w15*.cpp (nothing else
// includes it; the stand-in in guiSquadController_p.h is the same class, which is why this header does not include that one).
// Name from the retail RTTI (verified: SimGui::GuiPilotSummaryCtrl 432 B = 0x1b0, base SimGui::Control@0 (0x1ac), vtable 0x6d614c, 51 slots,
// slot 7 = deleting destructor 0x4d9c9c, Responder vtable 0x6d6220 at +0x6c). Sources read first (scripts/sources.py GuiPilotSummaryCtrl, TextFormat,
// printRank): no Tribes relative; SaveGame.h (gSaveGame.pilotsA, Pilot and its three print functions 0x5539d8 / 0x553af0 / 0x553bb0), guiHeadAnimate_p.h
// (open 0x501f78, setForceEnd 0x502624), waitRoomDelegate_p.h-style TextFormat (formatControlString 0x5b7710) are used as they are or restated.
// Member and function names are GUESSES (0.3).
//   +0x1ac StringTableEntry shown   the pilot name last shown (interned; showPilot returns early when the same name comes again)
#ifndef _GUIPILOTSUMMARY_W15_P_H_
#define _GUIPILOTSUMMARY_W15_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "SimGuiTextFormat.h"
#include "guiHeadAnimate_p.h"
#include "simGuiScrollCtrl.h"
#include "SaveGame.h"
#include "simTagDictionary.h"
#include <string.h>

namespace SimGui
{

class GuiPilotSummaryCtrl : public Control
{
public:
   StringTableEntry shown;               // +0x1ac
   DECLARE_PERSISTENT(GuiPilotSummaryCtrl);   // slot 5 getClass 0x4c5b3c (8 B, the TaggedClass): another TU, declared only
   GuiPilotSummaryCtrl();                // 0x4d9c78
   ~GuiPilotSummaryCtrl();               // slot 7, 0x4d9c9c
   void showPilot(const char *name);     // 0x4d9cd0 (GUESS 0.3)
};
typedef char GuiPilotSummaryCtrl_size_check[sizeof(GuiPilotSummaryCtrl) == 0x1b0 ? 1 : -1];

};

#endif
