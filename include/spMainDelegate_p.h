// Reconstruction (retail 1.000), Starsiege-only: private header of spMainDelegate*.cpp (nothing else includes it). Names are GUESSES.
// SimGui::SPMainDelegate: RTTI 112 B = 0x70, base SimGui::Delegate@0 (0x58), vtable 0x6e5dd0 (33 slots; getClass 0x52ce48 and the
// destructor 0x52e42c are out of line in persistent.cpp). Members (retail accesses of 0x53f2ec-0x540758, ctor 0x53f2ec):
//   +0x58 int tabAnim (0 = idle, 1 = sliding in, 2 = sliding out: set by selectTab 0x53f460, driven by preRender 0x53f390),
//   +0x5c float lastTime (manager time of the last animation step), +0x60 Resource<GFXPalette> (persistent_p.h, destructor 0x52e42c
//   unlocks it; never touched by the functions of this file), +0x64 Canvas *canvas (findObject("simCanvas") - 0x150, onAdd 0x53f338),
//   +0x68 int curTab (tag of the selected tab, ctor 0), +0x6c bool flag6c (ctor 0; ScrambleDelegate's inline ctor sets it to 1: the
//   scramble screen, tested by preRender 0x53f390 and onDialogPush 0x540634).
#ifndef _SPMAINDELEGATE_P_H_
#define _SPMAINDELEGATE_P_H_

#include "simAction.h"    // first three: their default-argument literals ".sae", ".dtb", ".dtf" are the first literals of retail's data (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "resManager.h"
#include "simTagDictionary.h"
#include "simGame.h"
#include "SaveGame.h"
#include "missionBriefInfo_p.h"
#include "esCSDelegate.h"
#include "simGuiBitmapCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "simGuiTextFormat.h"
#include "SimGuiHelpCtrl.h"
#include "guiButton_p.h"
#include "simResource.h"
#include <string.h>
#include <stdio.h>
#include <windows.h>

struct GFXPalette;

// light views of other files' objects (vehicle_p.h cannot be included beside SaveGame.h: both define ResHolder). Same offsets as vehicle_p.h /
// Weapon.h; names GUESSES. Used by tallyPilotVehicles 0x53feb4 only.
struct TallyWeaponList { unsigned char count; unsigned char ids[12]; };       // Weapon.h WeaponList
struct TallyWeaponArray { char pad[0xfd]; TallyWeaponList sel; };              // WeaponArray::sel at +0xfd
struct TallyVehicle                                                           // Vehicle: vtable slot 7 = the virtual destructor (delete)
{
   virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
   virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual ~TallyVehicle();
   char pad4[0x200 - 4];
   int vehicleId;                    // +0x200
   char pad204[0x318 - 0x204];
   TallyWeaponArray *weapons;        // +0x318
   char pad31c[0x728 - 0x31c];
   unsigned short slots[1];          // +0x728
};
struct TallyVehDef { char pad[0x118]; int slotCount; };                       // vehicle_p.h VehicleDef::slotList +0x118
struct TallyComp { int id; };                                                 // vehicle_p.h CompRec

namespace SimGui
{

// stand-ins for classes of other files (retail RTTI names and sizes; only the cast targets and the members called here)
class GuiTextFormat : public TextFormat { };     // RTTI 0x4c2c48, 764 B
class GuiTextWrap : public TextWrap { };         // RTTI 0x4c94a8, 540 B
class GuiSPHelpCtrl : public HelpCtrl            // 0x1cc B (new in 0x5400a0); constructor 0x4e250c, the 56-byte 0x4e2664 copies a control's rect into +0x1b4..+0x1c8
{
public:
   char padsp[0x1cc - sizeof(HelpCtrl)];
   GuiSPHelpCtrl();                              // 0x4e250c
   void setRect(Control *ctrl);                  // 0x4e2664 (GUESS 0.2)
};

class SPMainDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   int tabAnim;                    // +0x58
   float lastTime;                 // +0x5c
   Resource<GFXPalette> res;       // +0x60
   Canvas *canvas;                 // +0x64
   int curTab;                     // +0x68
   bool flag6c;                    // +0x6c
   char pad6d[3];

   SPMainDelegate();                                            // 0x53f2ec
   bool onAdd();                                                // slot 13, 0x53f338
   void preRender();                                            // slot 23, 0x53f390
   void onLoseDelegation();                                     // slot 24, 0x53fde8
   void onGainDelegation();                                     // slot 25, 0x53fc68
   void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);   // slot 27, 0x540634
   Int32 onDialogPop(Control *dialogGui, Int32 message);        // slot 28, 0x540758
   void onNewContentControl(Control *oldGui, Control *newGui);  // slot 29, 0x5400a0
   DWORD onMessage(SimObject *sender, DWORD msg);               // slot 32, 0x53f828

   void selectTab(int tag);                                     // 0x53f460
   const char *lastName() { return gSaveGame.inventoryNames.size() ? gSaveGame.inventoryNames.last() : 0; }   // inline (GUESS name 0.2: expanded twice in 0x53fdf4)
   void leave();                                                // 0x5407e0
   void registerMissionName();                                  // 0x53fdf4 (GUESS 0.2)
   void noteMissionPlanet();                                    // 0x53fe7c (GUESS 0.2)
   void tallyPilotVehicles(const char *oldPlanet, const char *newPlanet);   // 0x53feb4 (GUESS 0.2; eax this, edx old, ecx new: noteMissionPlanet 0x53fe7c leaves them in those registers)
};

}

#endif
