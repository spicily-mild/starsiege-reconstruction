// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiMisBriefController, the mission briefing screen (briefing text, planet / location /
// date, the objective lists, the drop point buttons, the briefing movie or picture with its sound). Private header of
// recon/program/code/simGuiMisBriefController*.cpp (nothing else includes it). The class name is verified (retail RTTI 0x4c90b4, 432 B = 0x1b0,
// base SimGui::Control@0 (0x1ac B, recon/include/simGuiCtrl.h, used as it is), vtable 0x6daa64 with 52 slots, Responder vtable 0x6dab3c at +0x6c).
// Every member name and every function that is not a vtable override is a GUESS (0.3). The control tags have retail names (tables/tag_refs_retail.csv, the
// 1999 resource ids): IDSPB_SMK_VIEW 0x22eff (the SmackerCtrl), IDSPB_BMP_VIEW 0x22efe (a BitmapCtrl), IDSPB_BRIEFING_SC_VIEW 0x22f00 and
// IDSPB_OBJ_LIST_SC_VIEW 0x22f02 (the two scroll panes shown one at a time), IDSPB_BRIEFING_VIEW 0x22f01 (the briefing text, a GuiTextFormat),
// IDSPB_CAMPAIGN 0x22f04, IDSPB_MISSION 0x22f05, IDSPB_PLANET 0x22f06, IDSPB_LOCATION 0x22f07, IDSPB_DATE 0x22f08 (SimpleText controls),
// IDSPB_OBJ_ACTIVE_ARRAY 0x22f03 (the objective list: GuiTextWrap rows with tag 0x22f03), IDSPB_OBJ_LIST_SC_PANE 0x22f0b, IDSPB_DROP_POINT_LIST 0x22f0d,
// IDSPB_DROP_POINT_BTN 0x22f0a (GuiButton), IDSPB_DROP_POINT_TXT 0x22f0c (the drop point's description rows).
// Layout (constructor 0x4fce94 clears +0x1ac; onRemove 0x4fced0, setVisible 0x4fcf18 and 0x4fda7c / 0x4fdc0c use it):
//   +0x1ac SFX_HANDLE soundHandle   the briefing sound being played (0 = none; stopped through the SoundFX manager, object id 0x15)
// The mission data are the globals of the mission-brief file (missionBrief_p.h): gMissionBriefInfo 0x6e8448, dropPoints 0x74c10c,
// primaryObjectives 0x74c11c, secondaryObjectives 0x74c12c.
#ifndef _GUIMISBRIEFCONTROLLER_P_H_
#define _GUIMISBRIEFCONTROLLER_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiActiveCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "simGuiTextFormat.h"
#include "simGuiBitmapCtrl.h"
#include "guiButton_p.h"
#include "smackerCtrl.h"
#include "soundFX.h"
#include "simTagDictionary.h"
#include "console.h"
#include "missionBrief_p.h"
#include "volstrm.h"

// the campaign record (retail 0x74c2fc = gSaveGame.campaign, SaveGame.h cannot be included next to missionBrief_p.h: both declare DatEntry/Pilot/Campaign);
// +0xfe78 is the date the briefing shows (Campaign::curDate, was intfe78, written after the inventories)
struct BriefCampaign { char pad[0xfe78]; int date; };
struct BriefSave { char pad[0x190]; BriefCampaign *campaign; };   // the head of SaveGame (SaveGame.h: campaign at +0x190)
extern BriefSave gSaveGame;                          // 0x74c16c (SaveGame.h's gSaveGame; its .campaign is the pointer at 0x74c2fc)

namespace SimGui
{

// WORKAROUND (W-new, request to headers): the retail briefing stores a control's tag with one `mov [obj+0x1b8], imm`; Control::tag is protected in
// recon/include/simGuiCtrl.h, so the store goes through this accessor (a derived class naming the protected member). Retail's Control::setTag
// (0x5ba980 neighbourhood, an out-of-line call) is used only for the panel.
struct TagAccess : public Control
{
   static void set(Control *c, DWORD t) { c->*(&TagAccess::tag) = t; }
};

// STAND-INS for classes of other 1999 files (only their retail names, the cast targets and the called members matter here)
class GuiTextFormat : public TextFormat              // RTTI 0x4c2c48, 764 B (as waitRoomDelegate_p.h)
{
public:
   virtual ~GuiTextFormat();                         // declared only
   char padg[0x2fc - 0x2f0];
};
class GuiBitmapCtrl : public BitmapCtrl              // RTTI 0x4be44c, 468 B; only its setBitmap(name) is called here (0x4be240, 136 B: BitmapCtrl::setBitmap, then a resource lock)
{
public:
   void setBitmap(const char *name);                 // 0x4be240
};
class GuiTextWrap : public TextWrap                  // RTTI 0x4c94a8, 540 B (as guiSquadController_p.h); its constructor 0x4ff88c is the next file's
{
public:
   char pad210[4];                                   // +0x210 (not seen)
   bool flag214;                                     // +0x214 (set by the briefing to 1 for the drop point descriptions; GUESS 0.2)
   Int32 value;                                      // +0x218 the row's index (objective number, negative for the secondary ones; drop point number)
   GuiTextWrap();                                    // 0x4ff88c
   virtual ~GuiTextWrap();                           // declared only
   virtual void onAction();                          // slot 52 (GUESS name 0.3: the row is picked)
};

class GuiMisBriefController : public Control
{
private:
   typedef Control Parent;
public:
   SFX_HANDLE soundHandle;                           // +0x1ac

   GuiMisBriefController();                          // 0x4fce94
   virtual bool onAdd();                             // slot 13, 0x4fceb8
   virtual void onRemove();                          // slot 14, 0x4fced0
   virtual void setVisible(bool visible);            // slot 39, 0x4fcf18
   virtual void onWake();                            // slot 44, 0x4fcfa0
   void fillTexts();                                 // 0x4fcfd4 (GUESS 0.3)
   void buildLists();                                // 0x4fd294 (GUESS 0.3)
   void startBriefing();                             // 0x4fda7c (GUESS 0.3)
   void stopBriefing();                              // 0x4fdc0c (GUESS 0.3)
   void showObjective(int index);                    // 0x4fdd10 (GUESS 0.3)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // Responder, slot 51, 0x4fdd70
   void selectDropPoint(int index);                  // 0x4fde78 (GUESS 0.3)
   void focusDropPoint(int index);                   // 0x4fded8 (GUESS 0.3)
   DECLARE_PERSISTENT(GuiMisBriefController);        // slot 5 getClass 0x4c5a9c, slot 7 0x4ccac0: another TU (the TaggedClass block)
   Persistent::Base::Error write(StreamIO &sio, int, int);   // slot 1, 0x4fdf68
   Persistent::Base::Error read(StreamIO &sio, int, int);    // slot 0, 0x4fe04c
};

};

// global, not SimGui:: (129th: the spMainDelegate parts call it at file scope; name_conflicts TWO-NAMES 0x55ad70)
extern void shellMusicDuck(bool on);                 // 0x55ad70 (ShellMusic file; GUESS name 0.2: called with 1 when the briefing starts, 0 when it stops)

extern void makeFileName(int id, char *out);         // 0x553650 (SaveGame_p1.cpp, global): here the campaign date text

#endif //_GUIMISBRIEFCONTROLLER_P_H_
