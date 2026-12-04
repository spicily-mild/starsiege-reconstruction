// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiServerInfoController and SimGui::GuiServerInfoList, the server-information
// panel (mission name, game settings and the list of connected players of the game being joined or hosted). Private header of
// recon/program/code/guiServerInfo*.cpp (nothing else includes it). Class names are from the retail RTTI (verified); every member and
// function name except the RTTI names and the vtable overrides is a GUESS (confidence 0.3 unless noted), chosen from the strings and the
// globals the code reads ($server:: variables of PlayerManager.cpp).
//
// RTTI (verified): SimGui::GuiServerInfoController 436 B (0x1b4), base SimGui::Control@0 (0x1ac), vtable 0x6da2b0 (51 slots, slot 44 =
// onWake 0x4fa8f0), Responder vtable 0x6da384 at +0x6c; SimGui::GuiServerInfoList 880 B (0x370), base SimGui::GuiFancyList@0 (0x360),
// vtable 0x6da508 (73 slots: onAdd 13, onRemove 14, onWake 44, sort 66, onRenderCell 72), Responder vtable 0x6da634 at +0x6c.
//
// Controller layout (constructor 0x4fa8c4, onWake 0x4fa8f0):
//   +0x1ac GuiServerInfoList *list          created by onWake (operator new 0x370), added to the manager, woken, set as the scroll list
//   +0x1b0 GuiFancyScrollList *scroll       created by onWake (operator new 0x1dc), position (6, 0x65), extent (0x210, 0xbb)
// onWake does nothing when the console variable Gui::NoAutoCreate is set (the GUI editor); it fills the status texts (tags 0x22986..
// 0x22991: GuiStatusDisp and SimpleText controls) from the $server:: globals of PlayerManager.cpp.
//
// List layout (constructor 0x4fb21c, onAdd 0x4fb28c, onWake 0x4fbab4, the row functions 0x4fbbcc..0x4fbfdc):
//   +0x360 Vector<ServerInfo> servers (0x10 B: count, capacity, chunk 5, array at +0x36c): one row per connected client, the local
//          client (id = manager +0x3c) is the first row
//   ServerInfo (0x9c B, from the row copy loops: 0x27 dwords): id +0, ready +4 (PlayerRep +0xc8), name +5 (64 B, PlayerRep +4), squad +0x45
//          (64 B, PlayerRep +0x64), vehicleName +0x88 (new[] string of the vehicle's name tag), level +0x8c (int, vehicle +0x41c),
//          f90 +0x90 (float, vehicle +0x418), f94 +0x94 (float, vehicle +0x414), team +0x98 (BYTE, PlayerRep +0xa4)
#ifndef _GUISERVERINFO_H_
#define _GUISERVERINFO_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiFancyList.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "console.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include <string.h>
#include <stdio.h>
#include "m_qsort.h"


// light views of other files' classes (their own files are not reconstructed here)
struct SIPlayerRep { int id; char name[64]; char address[32]; char squad[64]; BYTE team; char pad_a5[0xc8 - 0xa5]; bool ready;
                     char pad_c9[0xdc - 0xc9]; int vehicleDataSize; char *vehicleData; };   // PlayerManager::PlayerRep (PlayerManager.h)
class PlayerManager : public SimObject
{
public:
   char pad4c[0x468 - 0x4c];
   Vector<SIPlayerRep *> clients;        // +0x468
   SIPlayerRep *findClient(int id);      // 0x41d760
};
struct SIVehDef { char pad00[0x10]; int nameTag; };      // what 0x4fbfdc reads of a vehicle definition (+0x10 the name tag)
class SIVehicle : public SimObject                          // 0x200: definition id; 0x414..0x41c: the numbers shown
{
public:
   char pad4c[0x200 - 0x4c];
   int definitionId;                     // +0x200
   char pad204[0x414 - 0x204];
   float f414;                           // +0x414
   float f418;                           // +0x418
   int i41c;                             // +0x41c
};
inline PlayerManager *getPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }
extern SIVehicle *loadVehicleFromMemory(int size, const void *data);   // 0x467da0 (retail name; vehicle_m5a.cpp)
extern SIVehDef *findVehicleDefinition(int id);                          // 0x4670c0 (GUESS 0.4)

// PlayerManager.cpp globals (retail _DATA 0x6b7654..)
extern char curMission[64];            // 0x6b7654
extern int maxPlayers;                 // 0x6b7694
extern int spawnLimit;                 // 0x6b7698
extern int fragLimit;                  // 0x6b769c
extern int timeLimit;                  // 0x6b76a0
extern int techLevelLimit;             // 0x6b76a4
extern float combatValueLimit;         // 0x6b76a8
extern float massLimit;                // 0x6b76ac
extern float teamCombatValueLimit;     // 0x6b76b0
extern float teamMassLimit;            // 0x6b76b4
extern bool teamPlay;                  // 0x6b76b8
extern bool dropInProgress;            // 0x6b76b9

namespace SimGui
{

class GuiStatusDisp : public SimpleText                // RTTI 0x4c911c, 772 B (its own file starts at 0x4f27cc)
{
public:
   void setIntValue(int which, int value);             // 0x4f2878
   void setValue(int which, float value);              // 0x4f289c
};

class GuiServerInfoList : public GuiFancyList
{
   typedef GuiFancyList Parent;
public:
   // retail 1.000: nested Row (RTTI 0x4cce20 Vector<SimGui::GuiServerInfoList::Row>, verified name; was ::ServerInfo, 167th)
   struct Row                  // 0x9c B (names GUESSES 0.3)
   {
      UInt32 id;                      // +0 (compared unsigned by the row callback)
      char ready;                     // +4 (a signed char: the row callback compares it as one)
      char name[64];                  // +5
      char squad[64];                 // +0x45
      char pad85[3];
      char *vehicleName;              // +0x88
      int level;                      // +0x8c
      float f90;                      // +0x90
      float f94;                      // +0x94
      BYTE team;                      // +0x98
      char pad99[3];
   };
   Vector<Row> servers;                     // +0x360

   GuiServerInfoList();                     // 0x4fb21c
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5a7c, another file)
   virtual ~GuiServerInfoList();            // slot 7 (0x4ccd1c, another file)
   virtual bool onAdd();                    // slot 13, 0x4fb28c
   virtual void onRemove();                 // slot 14, 0x4fb768
   virtual void onWake();                   // slot 44, 0x4fbab4
   virtual void sort();                     // slot 66, 0x4fb724
   virtual void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);   // slot 72, 0x4fb7b4

   void addClient(SimObjectId id);                // 0x4fbbcc (GUESS 0.4)
   void updateClient(SimObjectId id);             // 0x4fbdbc (GUESS 0.4)
   void removeClient(SimObjectId id);             // 0x4fbf0c (GUESS 0.4)
   void updateVehicle(SimObjectId id);             // 0x4fbfdc (GUESS 0.4)
};

class GuiServerInfoController : public Control
{
   typedef Control Parent;
public:
   GuiServerInfoList *list;                 // +0x1ac
   GuiFancyScrollList *scroll;              // +0x1b0

   GuiServerInfoController();               // 0x4fa8c4
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5a74, another file)
   virtual ~GuiServerInfoController();      // slot 7 (0x4cce84, another file)
   virtual void onWake();                   // slot 44, 0x4fa8f0

   void onClientAdded(int id);              // 0x4fada0 (GUESS 0.3)
   void onClientRemoved(int id);            // 0x4fae34 (GUESS 0.3)
   void onClientChanged(int id);            // 0x4faec8 (GUESS 0.3)
   void onVehicleChanged(int id);           // 0x4faedc (GUESS 0.3)
   void showMissionName();                  // 0x4faef0 (GUESS 0.3)
   void showPlayerCount();                  // part of 0x4fada0 / 0x4fae34 (inline)
};

};

typedef SimGui::GuiServerInfoList::Row ServerInfo;   // was the stand-in name (placeholder_names.csv)

#endif //_GUISERVERINFO_H_
