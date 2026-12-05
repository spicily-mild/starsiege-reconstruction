// vcustw7 COPY of vehCustController_p.h (2026-12-05, the original may not be edited in a parallel run) with one change: SimGui::GuiButton has its
// two members setLabelText 0x4d7458 / setKeyText 0x4d7540 (the real class is guiButton_p.h; layout unchanged, member functions only) and the views
// the vehicle lab's panel functions need (LabShapeQuery, MountRef). REQUEST: the same two members in vehCustController_p.h.
// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiVehCustController, the vehicle customisation screen ("vehicle lab").
// Private header of recon/program/code/vehCustController*.cpp (nothing else includes it). The class name is verified (retail RTTI
// 0x4c8d70, 492 B = 0x1ec, base SimGui::Control@0 (0x1ac B), vtable 0x6d9330 with 52 slots; Control has 51). Every member name and
// every function that is not a vtable override is a GUESS (confidence 0.3 unless a string or the scripts name it; the function names
// vehicleLab__* are the old scripting-table names of retail 1.000, confidence 0.4). File name vehCustController.cpp is a GUESS (0.3).
//
// Layout evidence (retail): ctor 0x4ee97c, onAdd 0x4eea24, onRemove 0x4eea54, onDeleteNotify 0x4ef274 and the vehicle lab functions:
//   +0x1ac vehicle (Vehicle *: the vehicle being edited, a SimObject; onDeleteNotify clears it, onRemove deletes it)
//   +0x1b0 (float, the vehicle's level; shown by 0x4f0184)  +0x1b4 ?  +0x1b8 (float, compared in 0x4f0184)   all three 0 in the ctor
//   +0x1bc,+0x1c0 ints 0 (ctor)  +0x1c4,+0x1c8 floats summed over the team's other vehicles' combat value +0x418 and mass +0x414 (0x4ef920; 0 in the ctor)
//   +0x1cc,+0x1d0 ints 0 (ctor)  +0x1d4 bool (vehicle changed: set by 0x4ef3ac)  +0x1d5 bool (name changed)
//   +0x1d8 int: the tag of the visible panel, 0x22556 in the ctor (setPanelVisible 0x4f0900; hasChildren-like 0x4f09d8 compares it)
//   +0x1dc bool (the "team" mode switch of 0x4ef844)  +0x1e0 int (row height, 0 in the ctor; 0x4efa34 steps by it + 15)
//   +0x1e4 int (the first row's top, read by 0x4efa34; not set by the ctor)  +0x1e8,+0x1e9 bools 0, +0x1ea bool 1 (ctor)
// The Responder part of Control is at +0x6c (the ctor stores the secondary vtable 0x6d9408 there); the class's own virtual in slot 51
// (0x4f10e0, the Responder::onMessage override; the secondary vtable's thunk adjusts this and jumps there) is vehiclePanelInteractions.
// The vehicle lab's component counts live in a file-level Inventory (retail 0x720d64, constructed by the static constructor 0x4f26b4):
// a[] 0x720d74 (weapons by weapon id), b[] 0x721174 (components by component id), c[] 0x722174 (vehicle types by vehicle id).
#ifndef _VEHCUST_W7_P_H_
#define _VEHCUST_W7_P_H_

#include "vehicle_p.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "simGuiTextEdit.h"
#include "simTagDictionary.h"
#include "console.h"
#include "resManager.h"
#include "volstrm.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>

// ---- light copies of the SaveGame world (SaveGame.h cannot be included next to vehicle_p.h: both define ResHolder). Same layout, same names.
#include "dataBlockManager.h"     // DataBlockManager::DataBlockBase (was struct SaveObject here, a stand-in name, until 2026-11-27, W-047)
class Campaign;
struct SaveBlob { char *data; int size; };
class SaveGame
{
public:
   class Inventory : public DataBlockManager::DataBlockBase   // SaveGame::Inventory, nested (retail RTTI 0x52e308; SaveGame.h)
   {
   public:
      StringTableEntry name;             // +0x0c
      int  a[256];                       // +0x010
      int  b[1024];                      // +0x410
      int  c[64];                        // +0x1410
      char d[32];                        // +0x1510
      Inventory();
      ~Inventory();
      void clear();
   };
   char pad000[0x170];
   SaveBlob blobs[4];                    // +0x170
   Campaign *campaign;                   // +0x190
   char pad194[0x1b8 - 0x194];
   Inventory inventory;                  // +0x1b8
   char pad16e8[0x16f0 - 0x1b8 - sizeof(Inventory)];
   bool flag16f0;                        // +0x16f0 (a game is loaded)
};
class Campaign : public DataBlockManager::DataBlockBase
{
public:
   char pad0c[0x14 - 0xc];
   bool usePlanetInv;                    // +0x14 (was flag14; the script name, as SaveGame.h)
   char pad15[0xfe7c - 0x15];
   int  techLevel;                       // +0xfe7c (was intfe7c; the script name, as SaveGame.h)
   SaveGame::Inventory *getInventory(const char *name);
};
extern SaveGame gSaveGame;                // retail 0x74c16c
#include "missionBriefInfo_p.h"     // MissionBriefInfo / gMissionBriefInfo 0x6e8448 (was a stand-in struct here with +0x10 `campaignName`, GUESS 0.1:
                                // +0x10 is the registered field "planet", registerData("planet", 0, 0x10, 1); missionBrief_p1 pending note step 4, 2026-11-27)


extern SaveGame::Inventory labInventory;                // retail 0x720d64 (file-level, constructed by the static constructor 0x4f26b4; GUESS name)

// ---- helper functions of other files (names GUESSES; the vehicleLab_* ones are SaveGame.h's: its callers must find them under these names)
CompRec *findComponent(int id);               // 0x4192a8 (component record by id; +0x10 = tech level)
WeaponData *findWeaponData(int id);           // 0x49839c (weapon data by id; +4 = level in this file's use; the name weaponArray_p4.cpp defines, swapped; was sub_49839c (stand-in), 2026-12-04)
struct LabWeaponView { int id; int level; char pad08[0x94 - 8]; unsigned mask94; char pad98[0x178 - 0x98]; char avail178; };   // what 0x4eeb04 and 0x4eedb4 read of a weapon data record
struct LabCompView { char pad00[0x10]; int level; unsigned mask14; char pad18[0xb0 - 0x18]; char avail; };   // what 0x4eedb4 reads of a component record (+0x10 level, +0x14 type mask, +0xb0 available)
struct LabVehDefView { char pad00[0x64]; int level; char pad68[0x17c - 0x68]; char avail17c; };   // what 0x4ef76c reads of a vehicle definition
extern int techLevelLimit;                    // 0x6b76a4 $server::TechLevelLimit (as PlayerManager.cpp)
extern bool factoryVehOnly;                   // 0x6b76bc $server::FactoryVehOnly (as PlayerManager.cpp)
// light view of the server's player manager (RTTI PlayerManager, base SimObject): the client list at +0x468 and findClient 0x41d760
TMat3F *sub_494ee0(WeaponMount *m);           // 0x494ee0 (WeaponMount::getTransform in Weapon.h; vehicle_p.h's WeaponMount has no members)
struct LabPlayerRep { int id; char pad04[0xa4 - 4]; unsigned char team; char pad_a5[0xdc - 0xa5]; int vehicleDataSize; char *vehicleData; };
class PlayerManager : public SimObject
{
public:
   char pad4c[0x468 - 0x4c];
   Vector<LabPlayerRep *> clients;       // +0x468
   LabPlayerRep *findClient(int id);     // 0x41d760
};
// 0x564f78 is Persistent::Base::fileStore(const char *, int) const (persist.cpp, swapped): obj->fileStore(file, 0), 0 = done; was int persistSaveFile(SimObject *, const char *, int) (stand-in), 2026-12-04

Vehicle *loadVehicleFromMemory(int size, const void *data);   // 0x467da0 (retail name)
SimObject *findFvhObject(const char *name, SimManager *manager);   // 0x467dc8 (GUESS name, as SaveGame.h)
void vehicleLab_prepare();                    // 0x4ef150
void vehicleLab_getVehicleFileNames(char *name);   // 0x4f0a6c
bool vehicleLab_isLoaded(int a, const char *name, SimManager *manager, char b);   // 0x4ef76c
bool vehicleLab_check(SimObject *vehicle, SimManager *manager);   // 0x4eec60
void vehicleLab_unload(SimObject *vehicle);   // 0x4eebc4

// ---- file-level helpers of vehCustController.cpp (GUESS names), declared here because they are used before their definition
namespace SimGui
{
bool isCampaignGame();                                       // 0x4eeae8
void labAddInventory(SaveGame::Inventory *inv, int level);             // 0x4eeb04
void labUnsuitable(SimManager *manager, Vehicle *v, bool silent);   // 0x4eedb4
};
// (the Vector element of a vehicle's mount list is looked up with a range test; GUESS name of that inline accessor, as retail shows it)
struct LabMounts { char pad[0x718]; Vector<PairB> list718; PairB *at(int i) { if (i < 0 || i >= list718.size()) return 0; return &list718[i]; } };   // the vehicle's mount list at +0x718, as a view (GUESS name of the inline)
struct LabWeapons { char pad[0x60]; Vector<WeaponMount> mounts; Weapon *at(int i) { if (i < mounts.size()) return mounts[i].weapon; return 0; }
                  WeaponMount *mountAt(int i) { if (i < mounts.size()) return &mounts[i]; return 0; } };   // WeaponArray::mounts at +0x60 (GUESS name of the inline)

// the list control of the vehicle lab (SimGui::GuiTextList, RTTI 0x4c56fc) seen through the functions this file calls (the findEntry twin is swapped
// under this name, as in optionsDelegate_p.h; GUESS names, 0.3)
// was TextList_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList (RTTI 0x4c56fc; guiTextEdit_p.h declares it whole,
// simGuiTextEdit_p0a..p7 define these members); only the members this file calls, as in optionsDelegate_p.h
namespace SimGui
{
class GuiTextList
{
public:
   int findEntry(const char *text);        // 0x4e3280 (swapped twin)
   void clear();                           // 0x4e3260
   void sort();                            // 0x4e32c0 (GUESS 0.2)
   int getNumEntries();                    // 0x4e3504
   void addEntry(const char *text);        // 0x4e36b0
   void setSelected(int index);            // 0x4e3838
   int getSelectedIndex();                 // 0x4e3884 (GUESS 0.3)
   const char *getSelectedText();          // 0x4e388c
   void removeSelected();                  // 0x4e38e0 (GUESS 0.3)
};
}
typedef SimGui::GuiTextList TextList_g;    // was the stand-in struct TextList_g
struct LabResHolder { char pad[0x60]; ResourceManager *rm; };   // what the manager returns for id 2: the resource manager at +0x60 (as SaveGame.h)

// ---- placeholders for the other controls of the vehicle lab screen (RTTI class names verified, bases from the retail RTTI; used as
// dynamic_cast targets and for the few members this file calls; members GUESSES)
namespace SimGui
{
class GuiButton : public SimpleText                    // RTTI 0x4c834c, 1052 B (members used here, as guiButton_p.h; the layout is not repeated)
{
public:
   void setLabelText(const char *txt);                   // 0x4d7458
   void setKeyText(const char *txt);                     // 0x4d7540
   virtual void onAction();                              // slot 52, 0x4d7154 (guiButton_p.h)
   const char *textPtr() { return text; }                // SimpleText::text (+0x1d8, protected there; 0x4f10e0 passes its address)
};
class GuiCellList : public SimpleText { };             // RTTI 0x4c8afc, 756 B
class GuiCompList : public GuiCellList                 // RTTI 0x4c8bbc, 808 B
{
public:
   char pad2e0[0x2f8 - 0x2e0];            // (GuiCellList is an empty stand-in here: its 0x14 B of members would sit at 0x2e0..0x2f4; the offsets below are retail's)
   int slotIndex;                                        // +0x2f8 (GUESS 0.3: the mount slot being filled: 0..7 components, 8..13 weapons, 14 skins; 0x4f10e0 tests it)
   char pad2fc[0x320 - 0x2fc];
   SaveGame::Inventory *labInventory;                            // +0x320 (GUESS: the inventory the list may offer; 0 = all)
   bool campaignMode;                                    // +0x324 (GUESS 0.3: set by buildComponentList; 0x4f10e0 tests it with isCampaignGame)
   void buildComponentList(int a, int b, int c, int d);   // 0x4e83ac (vehicleLab__buildComponentList)
   void setVehicle(Vehicle *v);                        // 0x4e816c (GUESS 0.2)
};
class GuiShapeView : public ActiveCtrl { };            // RTTI 0x4c8c28, 708 B
class GuiVehicleView : public GuiShapeView            // RTTI 0x4c8ca8, 716 B
{
public:
   void setVehicle(Vehicle *v);                        // 0x4edecc (GUESS 0.2)
   void showFile(const char *name);                    // 0x4ede44 (GUESS 0.2)
   void setMarker(Point3F *pos);                       // 0x4ebc54 (GUESS 0.2: marks the position of the selected weapon mount; 0 = none)
};
class GuiActiveArray : public Control { };             // RTTI 0x4c9374, 8644 B
class GuiFireChainController : public GuiActiveArray   // RTTI 0x4c8f74, 8740 B (guiFireChainController_p.h; members used here)
{
public:
   void setVehicle(SimObject *obj);      // 0x4fc5fc
   void applyGroups();                   // 0x4fc774
};
class GuiTitleWin : public SimpleText { };             // RTTI 0x4c85f4, 764 B
class GuiTabCtrl : public SimpleText                   // RTTI 0x4c917c, 860 B
{
public:
   char pad2e0[0x354 - 0x2e0];
   virtual void onAction();                            // slot 52, 0x4f3334 (guiTabCtrl_p.h)
   bool vehTab;                                        // +0x354 (GUESS 0.2: set -> the lab lists .veh files, else .fvh)
};
class GuiTextEdit : public TextEdit { };               // RTTI 0x4bdd44, 1116 B
class GuiTextListS : public SimpleText { };            // RTTI 0x4c56fc SimGui::GuiTextList, 768 B
class GuiStatusDisp : public SimpleText                // RTTI 0x4c911c, 772 B (its own file starts at 0x4f27cc)
{
public:
   void setIntValue(int which, int value);             // 0x4f2878 (GUESS 0.3: converts to float and calls setValue, then sets the byte at +0x2e1)
   void setValue(int which, float value);              // 0x4f289c (GUESS 0.3: the status display's value/limit pair, which = 0 or 1)
};

class GuiVehCustController : public Control
{
private:
   typedef Control Parent;
public:
   Vehicle *vehicle;                     // +0x1ac
   Int32 i1b0;                           // +0x1b0 (the tech level limit: limitError gets it as a float; inspect value)
   float f1b4, f1b8;                     // +0x1b4 combat limit, +0x1b8 mass limit (limitError arguments; inspect value of +0x1b4)
   float f1bc, f1c0;                     // +0x1bc team combat limit, +0x1c0 team mass limit (teamLimitError arguments; 0 in the ctor)
   float f1c4, f1c8;                     // +0x1c4
   int   i1cc;                           // +0x1cc (the id of the component or weapon picked in the list)
   char *skinName;                       // +0x1d0 (a new[] copy of the vehicle's skin name, 0x4f10e0; ctor sets 0)                     // +0x1cc
   bool  changed;                        // +0x1d4
   bool  nameChanged;                    // +0x1d5
   char  pad1d6[2];
   int   panelTag;                       // +0x1d8
   bool  teamMode;                       // +0x1dc
   char  pad1dd[3];
   Int32 rowHeight;                      // +0x1e0
   Int32 firstRowTop;                    // +0x1e4
   bool  b1e8, b1e9, b1ea;               // +0x1e8
   char  pad1eb;

   GuiVehCustController();               // 0x4ee97c
   bool onAdd();                         // 0x4eea24 slot 13
   void onRemove();                      // 0x4eea54 slot 14
   void onWake();                        // 0x4eea8c slot 44
   void onDeleteNotify(SimObject *obj);  // 0x4ef274 slot 18
   void onPreRender();                   // 0x4f1e04 slot 43
   void inspectRead(Inspect *insp);      // 0x4f211c slot 11
   void inspectWrite(Inspect *insp);     // 0x4f21f0 slot 12
   DECLARE_PERSISTENT(GuiVehCustController);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // 0x4f24d4 slot 1
   Persistent::Base::Error read( StreamIO &sio, int, int );    // 0x4f25dc slot 0
   virtual DWORD onMessage(SimObject *sender, DWORD msg);      // 0x4f10e0 slot 51 (vehicleLab__vehiclePanelInteractions)

   void countVehicle();                  // 0x4eebb8
   void checkVehicle();                  // 0x4eed6c
   void swapComponent(int oldId, int newId);   // 0x4ef06c
   void swapWeapon(int oldId, int newId);      // 0x4ef088
   void clearHudPrefs();                 // 0x4ef0a4
   bool loadVehicleFile(const char *name);     // 0x4ef28c
   void setVehicle(const char *name);    // 0x4ef3ac
   void setNameText(const char *name);   // 0x4ef544
   void setVehicleFromMemory(int size, const void *data, bool fromNet);   // 0x4ef5f8
   void setTeamMode(bool on);            // 0x4ef844
   void sumTeamStats();                  // 0x4ef920
   void updatePanel();                   // 0x4efa34
   void calculateVehicleStats();         // 0x4f0184 (vehicleLab__calculateVehicleStats)
   void selectVehicle(const char *name); // 0x4f0824
   void setPanelVisible(int tag);        // 0x4f0900
   bool hasChildren();                   // 0x4f09d8 (twin name)
   void buildVehicleList(bool veh);      // 0x4f0aac (vehicleLab__buildVehicleList)
   void deleteCustomVehicle();           // 0x4f0df8
   void initVehicleSave();               // 0x4f0f54
   void saveEditFieldFocus();            // 0x4f1004
   void rebuildAndSelect();              // 0x4f10c0 (GUESS name)
   void selectWeaponMount(int index);    // 0x4f1fa0 (GUESS name)
   void onPlayerVehicle(SimObjectId id);         // 0x4f2084 (GUESS name)
   void saveVehicle(char **mem, int *len);   // 0x4f20fc (GUESS name)
   const char *limitMessage();           // 0x4f22fc (GUESS name)
   void refreshPanel(bool buttonsOnly);  // 0x4f240c (GUESS name)
   bool hasVehExtension(const char *name);     // 0x4f09ec (GUESS name)
   void vehicleLab__determineVehicleFileExtension(char *name);   // 0x4f0a20
};

};

// the answer of the object query 0x494 (as simCameraOrbit.h ShapeInstQuery): type, a flag byte at +8, two ints, the shape instance at +0x18
struct LabShapeQuery : public SimQuery
{
   int pad4;
   char flag8;
   char pad9[7];
   int unk10, unk14;
   ESShapeInstance *inst;              // +0x18
   int unk1c;                          // +0x1c (never touched; retail's frame leaves 4 bytes after the result, 0x4efa34's local query is 0x20 B)
};
struct MountRef;
int componentTypeShortId(MountRef **ref);   // 0x419354 (compType_p2.cpp: the id of a mount slot's type)
#endif
