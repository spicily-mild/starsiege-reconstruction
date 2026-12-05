// Reconstruction (retail 1.000), Starsiege-only: private header of simGuiPlayerList*.cpp: SimGui::GuiPlayerList (the player list of the
// join screen: a GuiFancyList of ESCSDelegate::GameInfo::PlayerInfo rows) and the scroll container GuiPlayerScrollList.
// Layout evidence (retail RTTI 868 B = 0x364, base GuiFancyList 0x360; ctor 0x4e4500; vtable 0x6d7e80, 73 slots, Responder vtable at +0x6c):
//   0x360 GameInfo *info: the record whose player vector the rows show (0x4e47a4 stores it, calls sort() (slot 66) and copies the count
//   at info+0xa8 into numRows (0x2fc); the sort callback 0x4e43a4 and onRenderCell 0x4e4824 read the array at info+0xb4, 0x1c B per row:
//   name, team byte at +0x17, vehicle id at +0x18 = ESCSDelegate::GameInfo::PlayerInfo).
//   The constructor sets numColumns 3, fixedSize (1, 0), fontNameTagHL 0x251de, fontNameTagDisabled 0x251df, tag 0x230ff, numRows 0,
//   sortIncreasing false, varPrefix "$client::GFLPlayerList", info 0.
//   onAdd 0x4e4578 ends with setInfo(findObject(0x281) + 0x98): the GameInfo the join screen object (0x281, joinDelegate) holds at +0x98.
// Names are GUESSES (0.3); sources.py showed no Tribes / fork / June 1999 name for them.
#ifndef _GUIPLAYERLIST_P_H_
#define _GUIPLAYERLIST_P_H_

#include "simGuiFancyList.h"
#include "esCSDelegate.h"

// what 0x4670c0 returns and the comparator / onRenderCell read of it (as guiServerInfo.h, which cannot be included beside PlayerManager.h)
struct SIVehDef { char pad00[0x10]; int nameTag; };
extern SIVehDef *findVehicleDefinition(int id);                // 0x4670c0 (GUESS 0.4)
extern const char *getTeamName(BYTE team, SimManager *manager);   // 0x4193d0 (PlayerManager.cpp, GUESS 0.4)

namespace SimGui
{

class GuiPlayerList : public GuiFancyList
{
private:
   typedef GuiFancyList Parent;

public:
   typedef ESCSDelegate::GameInfo GameInfo;

   GameInfo *info;                          // +0x360

   GuiPlayerList();                         // 0x4e4500
   bool onAdd();                            // 0x4e4578, slot 13
   void setInfo(GameInfo *gi);              // 0x4e47a4 (GUESS 0.3)
   void sort();                             // 0x4e47d0, slot 66
   virtual void onPreRender();              // 0x4e4820, slot 43 (empty)
   void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);   // 0x4e4824, slot 72
   DECLARE_PERSISTENT(GuiPlayerList);       // getClass, slot 5 = 0x4c59fc (guiPersTags.cpp; vtable 0x6d7e80 + 0x14 = 0x6d7e94, pertag3 165th)
};

class GuiPlayerScrollList : public GuiFancyScrollList
{
private:
   typedef GuiFancyScrollList Parent;

public:
   GuiPlayerScrollList();
   ~GuiPlayerScrollList();
   bool onAdd();                            // declared only: retail's vtable is not in this file
   void onWake();                           // 0x4e49c4, slot 44 (GUESS 0.3: the list is made when the dialog wakes)
};

};

#endif
