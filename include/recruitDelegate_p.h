// Private header of recruitDelegate.cpp / hostDelegate.cpp and their parts (reconstruction, retail 1.000, Starsiege-only; nothing else includes it).
// Layout evidence (retail 0x530b24-0x5353fc, Ghidra export, retdis, RTTI):
//  SimGui::Delegate (Tribes simGuiDelegate.h): SimObject 0x4c B, Responder at +0x4c (vptr, next), mbDeleteOnLoseContent at +0x54, size 0x58.
//  SimGui::RecruitDelegate (RTTI 124 B = 0x7c, base Delegate; vtable 0x6e2240, Responder vtable 0x6e22cc): +0x58 canvas (found as "simCanvas" in
//  onAdd 0x530cac), +0x5c..+0x7b a table of 32 bytes indexed by a pilot id (0x530b88 fills it: "pilot may be recruited"). GUESS names (0.3).
//  SimGui::HostDelegate (RTTI see hostDelegate.cpp): the "Host game" screen.
// Globals of other 1999 files (names GUESSES, 0.3): gSaveGame 0x74c16c (SaveGame.h): pilotsA (Vector<Pilot*>) at +0x140 = 0x74c2ac (count at
// 0x74c2ac, array at 0x74c2b8), current[4] at +0x160 = 0x74c2cc, campaign at +0x190 = 0x74c2fc; 0x74d85c a bool (the campaign flag, as in PlayerManager.cpp).
#ifndef _RECRUITDELEGATE_P_H_
#define _RECRUITDELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "base.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "SaveGame.h"
#include "simGuiSimpleText.h"
#include "simGuiTextEdit.h"
#include "simGuiBitmapCtrl.h"
#include "simTagDictionary.h"
#include "simGame.h"
#include "ircClient.h"
#include "netCSDelegate.h"
#include "esCSDelegate.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

// STAND-IN, kept for unswapped drafts only: the object is gSaveGame.flag16f0 (0x74c16c+0x16f0), SaveGame.h; swapped files use that (2026-11-27, job B).
extern bool gFlag_74d85c;                  // 0x74d85c (GUESS 0.1: the campaign flag; PlayerManager.cpp calls it the same)
#include "missionBriefInfo_p.h"         // gMissionBriefInfo 0x6e8448 (was the stand-ins MissionInfo_rd / gMissionInfo_rd, +0x10 `inventoryName` GUESS 0.2 =
                                    // MissionBriefInfo::planet, the registered field; 2026-11-27)

namespace SimGui
{
// The text list control (tag 0x23349 of the recruit screen) and the combo box's popup list of the host screens were the stand-ins
// TextList_rd and TextList_hd (2026-12-03): the real class is SimGui::GuiTextList (RTTI 0x4c56fc; guiTextEdit_p.h declares it whole,
// simGuiTextEdit_p0a..p7 define these members; the swapped definitions carry these names, the stand-ins left recruitDelegate_x1 and
// hostDelegate_x1b unresolved). Only the members these files call, as in joinDelegate_p.h; names from guiTextEdit_p.h.
class GuiTextList : public SimpleText
{
public:
   void clear();                           // 0x4e3260
   int findEntry(const char *text);        // 0x4e3280 (swapped twin)
   void sort();                            // 0x4e32c0 (GUESS 0.3)
   int getNumEntries();                    // 0x4e3504
   void addEntry(const char *text);        // 0x4e36b0
   void setSelected(int index);            // 0x4e3838
   int getSelectedIndex();                 // 0x4e3884 (was TextList_hd::getSelected)
   const char *getSelectedText();          // 0x4e388c
};
typedef GuiTextList TextList_rd;           // was the stand-in class TextList_rd (placeholder_names.csv)
typedef GuiTextList TextList_hd;           // was the stand-in class TextList_hd (placeholder_names.csv)
class TextLabel_rd : public Control
{
public:
   void setText(const char *text);         // 0x4d9cd0 (GUESS 0.3)
};

// The combo box of the host screens was the stand-in class ComboBox_hd (placeholder_names.csv, 163rd 2026-12-04): the real class is
// SimGui::GuiComboBox (guiCombo_p.h; simGuiCombo_p9.cpp defines getArrayCtrl 0x4dd3a8, the swapped twin ComboBox_g_4dd3b8.cpp updateFromArrayCtrl).
// Only the members these files call, as GuiTextList above (guiCombo_p.h would redeclare GuiTextList); the real getArrayCtrl returns
// GuiComboTextList *, a GuiTextList: Borland names leave the return type out, so the mangled names are the real ones.
class GuiComboBox : public SimpleText
{
public:
   GuiTextList *getArrayCtrl();            // 0x4dd3a8
   void updateFromArrayCtrl();             // 0x4dd3b8 (swapped twin)
};
typedef GuiComboBox ComboBox_hd;           // was the stand-in class ComboBox_hd
// GuiButton (RTTI 0x4c834c, 1052 B = 0x41c, base SimpleText 736 B): the check-box style toggle buttons the host screen builds for vehicles and weapons.
// +0x3d8 the toggled state, +0x410 the value it stands for (a vehicle/team/weapon id); GUESS names (0.3)
class GuiButton : public SimpleText
{
public:
   char pad2e0[0x3d8 - sizeof(SimpleText)];
   bool checked;                           // +0x3d8
   char pad3d9[0x410 - 0x3d9];
   int value;                              // +0x410
   char pad414[0x41c - 0x414];
   GuiButton();                         // 0x4d6fb8
   void setStyle(Int32 style);             // 0x4d8878 (GUESS 0.2; Int32 as guiButton_p.h: simGuiButton_x2 defines @setStyle$qqrl)
};
// the scrolling container the button builders fill (RTTI GuiActiveArray, 8644 B = 0x21c4, base Control; the four ints at +0x21b0 are its cell size and gaps)
class GuiActiveArray_hd : public Control
{
public:
   char pad1ac[0x21b0 - sizeof(Control)];
   Point2I cellSize;                       // +0x21b0 (GUESS 0.3)
   Point2I gap;                            // +0x21b8
   char pad21c0[0x21c4 - 0x21c0];
   void setMode(int mode);                 // 0x4f639c (GUESS 0.2)
};
struct VehDef_rd                            // the first vehicle definition list (retail 0x71f860/0x71f86c; VehicleDefinition of PlayerManager.cpp): GUESS names
{
   char pad0[4];
   int id;                                 // +4
   unsigned char flags8;                   // +8 (bits 1 and 2 are used by the filters)
   char pad9[0xc - 9];
   bool noSelect;                          // +0xc
   bool selectable;                        // +0xd
   char pade[0x10 - 0xe];
   int nameTag;                            // +0x10
   char pad14[0x6c - 0x14];
   int kind;                               // +0x6c (2 = never listed)
   char pad70[0x17c - 0x70];
   bool allowed;                           // +0x17c
};
struct WeaponDef_rd                           // the second list (retail 0x7208c0/0x7208cc)
{
   int id;                                 // +0
   char pad4[0x94 - 4];
   unsigned flags94;                       // +0x94
   char pad98[0xa0 - 0x98];
   int nameTag;                            // +0xa0
   char pada4[0xd4 - 0xa4];
   bool flagd4;                            // +0xd4
   bool flagd5;                            // +0xd5
   char padd6[0x178 - 0xd6];
   bool allowed;                           // +0x178
};
struct ItemDef_rd                           // the third list (retail 0x71e064/0x71e070; findItem 0x4192a8 looks one up by id)
{
   int id;                                 // +0
   unsigned flags4;                        // +4
   char pad8[0x14 - 8];
   unsigned flags14;                       // +0x14
   char pad18[0xac - 0x18];
   int nameTag;                            // +0xac
   bool allowed;                           // +0xb0
};
};
extern VectorPtr<SimGui::VehDef_rd *> vehicleDefs;     // 0x71f860 (count; array at 0x71f86c): the name esCSDelegate.cpp gives it (GUESS 0.4)
extern VectorPtr<SimGui::WeaponDef_rd *> weaponDefs;   // 0x7208c0 (array 0x7208cc)
extern VectorPtr<SimGui::ItemDef_rd *> componentDefs;  // 0x71e064 (array 0x71e070; the component definitions)
SimGui::VehDef_rd *findVehicleDefinition(int id);      // 0x4670c0 (the name PlayerManager.cpp uses)
SimGui::WeaponDef_rd *findWeaponData(int id);            // 0x49839c (the name the Weapon parts use)
SimGui::ItemDef_rd *findComponent(int id);              // 0x4192a8 (GUESS 0.2)
const char *getTeamName(BYTE team, SimManager *manager);   // 0x4193d0 (PlayerManager.cpp)
void m_qsort(void *base, unsigned count, unsigned size, int (__cdecl *compare)(const void *, const void *));   // 0x55ced4 (m_qsort.cpp, swapped; was SimGui::sortRecords (stand-in), 2026-12-04)
extern void clearObject3();   // 0x4022d4 (netStats_p4.cpp, swapped; as spMainDelegate_p2.cpp; was SimGui::dismissLoading_4022d4 (stand-in), 2026-12-04)
namespace SimGui
{
// was: void __fastcall sortRecords(void *base, int count, int size, int (__cdecl *compare)(const void *, const void *));   // 0x55ced4 (GUESS 0.3: Starsiege's own qsort, register convention)
// was: void dismissLoading_4022d4();                          // 0x4022d4 (GUESS 0.2: SimGame::get()->getManager(2) ... object 3, a virtual call; called before the server is built)

class RecruitDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58
   bool canRecruit[32];                    // +0x5c (GUESS 0.3)

   RecruitDelegate();                      // 0x530b24
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce88 (other file)
   virtual ~RecruitDelegate();             // slot 7, 0x530b54
   bool onAdd();                           // slot 13, 0x530cac
   void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x530cf8
   DWORD onMessage(SimObject *sender, DWORD msg);                // slot 32, 0x530dc0

   void fillCanRecruit();                  // 0x530b88 (GUESS 0.3)
   void fillPilotList();                   // 0x530c4c (GUESS 0.3)
};

// SimGui::HostDelegate (RTTI 92 B = 0x5c, base Delegate; vtable 0x6e32c4, Responder vtable 0x6e3350): +0x58 canvas ("simCanvas", onAdd 0x533c80)
class HostDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58

   HostDelegate();                         // 0x530fcc
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce00 (other file)
   virtual ~HostDelegate();                // slot 7, 0x52e648 (other file)
   bool onAdd();                           // slot 13, 0x533c80
   Int32 onDialogPop(Control *dialogGui, Int32 message);         // slot 28, 0x535138
   void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x533bd8
   DWORD onMessage(SimObject *sender, DWORD msg);                // slot 32, 0x5334cc

   int getVisiblePageTab();                // 0x530ffc (GUESS 0.4, as OptionsDelegate::getVisiblePageTab)
   void showPage(int msg);                 // 0x531058 (GUESS 0.4)
   void focusEdit(DWORD tag);              // 0x5310a8 (GUESS 0.4)
   void saveServerSettings();              // 0x531110 (GUESS 0.4: the $server:: variables from the controls)
   void saveTeamAllowance();               // 0x531438 (GUESS 0.3)
   void saveTransport();                   // 0x531590 (GUESS 0.3)
   void startServer();                     // 0x531650 (GUESS 0.4)
   void loadMissionList();                 // 0x5318f4 (GUESS 0.4)
   void resetMissionCycling();             // 0x531998 (GUESS 0.4)
   void buildVehicleButtons();             // 0x5319b0 (GUESS 0.3)
   void buildWeaponButtons();                // 0x531be4 (GUESS 0.3)
   void buildItemButtons();                // 0x531df0 (GUESS 0.3)
   void buildTeamButtons();                // 0x532964 (GUESS 0.3)
   void fillTransportCombo();              // 0x532ae4 (GUESS 0.3)
   void setVehicleFilter(int filter);      // 0x532c30 (GUESS 0.3)
   void setWeaponFilter(int filter);         // 0x532d54 (GUESS 0.3)
   void setItemFilter(int filter);         // 0x532f34 (GUESS 0.3)
   void fillGameTypeCombo();               // 0x533084 (GUESS 0.3)
   void updatePreview();                   // 0x533120 (GUESS 0.4)
   void updateControls();                  // 0x5331c0 (GUESS 0.3)
   void onMissionChanged();                // 0x5339d4 (GUESS 0.3)
   void saveServerPrefs();                 // 0x533ccc (GUESS 0.3)
   void loadSettings(bool first);          // 0x533cf8 (GUESS 0.3)
   bool validate();                        // 0x5344bc (GUESS 0.4)
   bool parseNumber(const char *text, int *value);   // 0x534d44 (GUESS 0.3)
   bool isNumber(const char *text);        // 0x534dc8 (GUESS 0.3)
   void showError(int code);               // 0x534df8 (GUESS 0.4)
   void loadVehicleChecks();               // 0x53517c (GUESS 0.3)
   void loadWeaponChecks();                  // 0x535204 (GUESS 0.3)
   void loadItemChecks();                  // 0x53528c (GUESS 0.3)
};
};
#endif
