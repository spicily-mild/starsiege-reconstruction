// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiVehicleSummaryCtrl, the vehicle summary panel of the squad screen (vehicle picture,
// vehicle name, top speed and mass of the vehicle of one squad slot). Private header of recon/program/code/simGuiVehicleSummaryCtrl*.cpp
// (also included by guiSquadController_p.h since 2026-12-01, H-012). Name from the retail RTTI (verified: SimGui::GuiVehicleSummaryCtrl 444 B = 0x1bc, base SimGui::Control@0 (0x1ac),
// vtable 0x6d63d0, 51 slots, slot 7 = deleting destructor 0x4da918, slot 44 = onWake 0x4da94c, Responder vtable 0x6d64a4 at +0x6c).
// Member and function names are GUESSES (0.3). Sources read first (scripts/sources.py getDisplayName, GuiVehIcon, SysStatus24): no Tribes relative;
// guiVehIcon_p.h (GuiVehIcon::loadVehicle 0x4ede84, ::vehicle +0x2c8, autoRotate +0x28c), vehicle_p.h (Vehicle::getDisplayName 0x47951c, obj374 the
// engine state, mass414, def->turn7c) and SaveGame.h (gSaveGame.blobs[] 0x74c2dc: data, size) are used as they are.
//   +0x1ac GuiVehicleView *icon  control with tag 0x23392; onWake switches its autoRotate (+0x28c) off; showVehicle loads the vehicle of blob `slot` into it
//   +0x1b0 SimpleText *speed     tag 0x23390: the "%.2f" top speed (engine term, 0x4daa30)
//   +0x1b4 SimpleText *mass      tag 0x23391: the "%.2f" mass (Vehicle::mass414 * 10 / ... , 0x4daa30)
//   +0x1b8 TextWrap *name        tag 0x2338f: the vehicle name without ".veh" / ".fvh"
#ifndef _GUIVEHICLESUMMARYCTRL_P_H_
#define _GUIVEHICLESUMMARYCTRL_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "guiVehIcon_p.h"
#include "vehicle_p.h"
#include "SaveGame.h"          // gSaveGame.blobs[4] (+0x170 = 0x74c2dc: heap copy and size of the squad vehicles, as simGuiSquadController.cpp)
#include <string.h>
#include <stdio.h>

// the engine term the panel shows (0x4daa30 inlines it twice from the engine state at Vehicle +0x374; GUESS 0.2, a view of EngineState (vehicle_p.h) because
// that header is not ours to change: none without a record, 0 without a status reference, else (health * scale + 1) * v4 / 2)
struct EngineTerm : EngineState
{
   float term()
   {
      if (rec == 0)
         return 0.0f;
      return def == 0 ? 0.0 : (def->health * scale + 1.0f) * v4 * 0.5f;   // the 0.0 is a double constant in retail (0x4dac9c), the first a float (0x4dac98)
   }
};

namespace SimGui
{

class GuiVehicleSummaryCtrl : public Control
{
public:
   GuiVehicleView *icon;                   // +0x1ac
   SimpleText *speed;                    // +0x1b0
   SimpleText *mass;                     // +0x1b4
   TextWrap *name;                       // +0x1b8
   DECLARE_PERSISTENT(GuiVehicleSummaryCtrl);   // slot 5 getClass 0x4c5b44 (8 B, returns the TaggedClass 0x6d0df0): another TU (the TaggedClass end block), declared only
   GuiVehicleSummaryCtrl();              // 0x4da8fc
   ~GuiVehicleSummaryCtrl();             // slot 7, 0x4da918
   virtual void onWake();                // slot 44, 0x4da94c
   void showVehicle(int slot);           // 0x4daa30 (GUESS 0.3)
};
typedef char GuiVehicleSummaryCtrl_size_check[sizeof(GuiVehicleSummaryCtrl) == 0x1bc ? 1 : -1];   // retail RTTI 444 B

};

#endif
