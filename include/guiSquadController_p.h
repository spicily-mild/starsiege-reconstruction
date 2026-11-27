// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSquadController, the squad-selection screen of the campaign (four pilot portraits
// (GuiHeadAnimate), four vehicle icons (GuiVehIcon), tab-like groups of panels shown one at a time, the "launch" button). Private header of
// recon/program/code/simGuiSquadController*.cpp (nothing else includes it). Name from the retail RTTI (verified: SimGui::GuiSquadController 448 B
// = 0x1c0, base SimGui::Control@0 (0x1ac, recon/include/simGuiCtrl.h, used as it is), vtable 0x6db760, 52 slots, Responder vtable 0x6db838 at +0x6c).
// Every member and function name except the vtable overrides is a GUESS (0.2-0.4). Sources read first (scripts/sources.py GuiSquadController, GuiTextWrap,
// GuiPilotSummaryCtrl): no Tribes relative; recon/include/SaveGame.h (gSaveGame, Pilot, Inventory, Campaign: used as they are; names of the fields
// used here: current[] 0x74c2cc, blobs[] 0x74c2dc, pilotsA 0x74c2ac/0x74c2b8, campaign 0x74c2fc, flag14 = campaign flag), guiButton_p.h (GuiButton),
// guiHeadAnimate_p.h (GuiHeadAnimate::open(const char *) 0x501f78 is the real member), missionBriefInfo_p.h (gMissionBriefInfo->planet).
// Layout evidence (constructor 0x503780 clears three ints; the functions of 0x5037d4-0x503fb4 use the others):
//   +0x1ac int freePilots     pilots that are available and not yet in the squad (0x503a34, shown in the portraits' text)
//   +0x1b0 int freeVehicles   vehicles of the campaign inventory and the file inventory, minus the ones already picked (0x503988)
//   +0x1b4 int selected       the squad slot (0..3) the player works on (message handler 0x503fb4), the ActiveCtrl byte +0x1b4 of the controls is `active`
//   +0x1b8 int vehiclesLeft   all vehicles (0x503988), decremented by onWake
//   +0x1bc int pilotsOk       pilots that may be recruited (0x503a34)
// The helper set 0x50368c-0x50377f precedes the constructor (the Axis/Timer helper set of the 1999 compiler: not written).
#ifndef _GUISQUADCONTROLLER_P_H_
#define _GUISQUADCONTROLLER_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiActiveCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "guiButton_p.h"
#include "guiHeadAnimate_p.h"
#include "simTagDictionary.h"
#include "console.h"
#include "SaveGame.h"
#include "missionBriefInfo_p.h"

class Vehicle;

namespace SimGui
{

// STAND-INS (the real classes are other 1999 files, not in recon/include; guiVehIcon_p.h cannot be included next to guiHeadAnimate_p.h: both declare
// RandomGen). Only the retail names and the called members matter here; the RTTI names are the real ones (0x4c9774, 0x4c9850, 0x4c94a8).
class GuiVehIcon : public Control                    // RTTI 740 B (stand-in: real base GuiVehicleView)
{
public:
   void setVehicle(Vehicle *v);                      // 0x503544 (guiVehIcon_p.h)
   void loadVehicle(const char *a, const char *b);    // 0x50355c (as guiVehIcon_p.h; called with blob +4 (the int size field, cast) and blob +0)
};
class GuiPilotSummaryCtrl : public Control           // RTTI 432 B, vtable 0x6d614c
{
public:
   void showPilot(const char *name);                 // 0x4d9cd0 (GUESS 0.3: called with Pilot::name)
};
class GuiVehicleSummaryCtrl : public Control         // table class GuiVehicleSummaryCtrl, only the call 0x4daa30 is seen here (no cast)
{
public:
   void showVehicle(int slot);                       // 0x4daa30 (GUESS 0.3: the saved vehicle of blob `slot`)
};
class GuiTextWrap : public TextWrap                  // RTTI 0x4c94a8, 540 B (as inputConfigDelegate_p.h)
{
public:
   virtual ~GuiTextWrap();                           // declared only
};

class GuiSquadController : public Control
{
private:
   typedef Control Parent;
public:
   int freePilots;                      // +0x1ac
   int freeVehicles;                    // +0x1b0
   int selected;                        // +0x1b4
   int vehiclesLeft;                    // +0x1b8
   int pilotsOk;                        // +0x1bc

   GuiSquadController();                                                       // 0x503780
   virtual bool onAdd();                                                       // slot 13, 0x5037b4
   virtual void onRemove();                                                    // slot 14, 0x5037cc
   virtual void onWake();                                                      // slot 44, 0x5037d4
   void countVehicles();                                                       // 0x503988 (GUESS 0.3)
   void countPilots();                                                         // 0x503a34 (GUESS 0.3)
   void showPilotPanel(int tag);                                               // 0x503b34 (GUESS 0.3)
   void showVehiclePanel(int tag);                                             // 0x503b88 (GUESS 0.3)
   void updateButtons();                                                       // 0x503bc8 (GUESS 0.3)
   void clearSlot();                                                           // 0x503d40 (GUESS 0.3)
   void updatePilots();                                                        // 0x503d7c (GUESS 0.3)
   void updateVehicles();                                                      // 0x503e10 (GUESS 0.3)
   void updateLaunch();                                                        // 0x503eb0 (GUESS 0.3)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);                      // Responder, 0x503fb4
   virtual void setVisible(bool visible);                                      // slot 39, 0x504244
   virtual void onPreRender();                                                 // slot 43, 0x504284
   virtual void inspectRead(Inspect *insp);                                    // slot 11, 0x504288
   virtual void inspectWrite(Inspect *insp);                                   // slot 12, 0x504290
   DECLARE_PERSISTENT(GuiSquadController);                                     // slot 5 getClass 0x4c5a64 (returns the TaggedClass 0x6cfd50), slot 7 0x4cced4: another TU (the TaggedClass block)
};

};

#endif //_GUISQUADCONTROLLER_P_H_
