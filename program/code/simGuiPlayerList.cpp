// Reconstruction (retail 1.000, Starsiege-only; class run `playerlist1` 2026-11-30). File name GUESS (0.3). The 1999 file of
// SimGui::GuiPlayerList (the player list of the join screen), retail 0x4e43a4-0x4e4a64.
// BOUNDS (evidence): the file starts with the sort comparator 0x4e43a4 (348 B, no function symbol in the export: the address is pushed as the
// qsort callback by sort() 0x4e47d0 (`&LAB_004e43a4`), no other caller); it follows the helper set 0x4e42b0-0x4e43a4 that closes the GuiAddrList
// file (simGuiAddrList*.cpp). Data starts at 0x6d7dac (the static sort key, direction and dictionary pointer the comparator reads, then
// ".sae" ".dtb" ".dtf" (C38) and the console variable names) and ends with the type descriptor pointer 0x6d7e6c / vtable 0x6d7e80; the ten
// Responder thunks 0x4e4a14-0x4e4a5c close it; 0x4e4a64 is the GuiServerList comparator (simGuiServerList.cpp).
// Functions: comparator 0x4e43a4, ctor 0x4e4500, onAdd 0x4e4578, setInfo 0x4e47a4, sort 0x4e47d0, onPreRender 0x4e4820, onRenderCell 0x4e4824,
// GuiPlayerScrollList::onWake 0x4e49c4 (inline new GuiPlayerList; the scroll list's vtable lies in another file).
// The twin job06 line for 0x4e4500 (named GFXCDSSurface there) is a wrong guess: this is the GuiPlayerList constructor.
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiCanvas.h"
#include "guiPlayerList_p.h"
#include "simTagDictionary.h"
#include "console.h"
#include "m_qsort.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

typedef ESCSDelegate::GameInfo::PlayerInfo PlayerInfo;

// the sort of the list and the manager whose tag dictionary names the vehicles (set by sort() just before the qsort;
// retail 0x6d7dac / 0x6d7db0 / 0x6d7db4)
static int sortKeyNow = 0;
static bool sortIncNow = true;
static SimManager *sortManager = 0;

// 186th round: 98.0% strict, unchanged; ~25 more spellings (operand swaps, != with the tie block second gives the reload but 348 B in the wrong block order at 97.7%, BYTE temps, reference, casts, ternary, break forms) did not reach it. 0x4e43a4 (DIFF, stop rule: 98.0% under funcdiff -s, 345 B vs 348 B: retail reloads b->team (`mov cl,[edi+0x17]`) before the team compare `cmp al,cl / setb`, mine reuses dl; the tie test in either operand order, if/else and bool spellings, a BYTE temp, `b->team > a->team` and the permuter (timed out at 600 s) did not move it; the `add eax,-2` vs `sub eax,2` of the final step went away with `r += -2`): qsort comparator over PlayerInfo rows (GUESS 0.3); the sort column 0 = name, 1 = team, 2 = vehicle name; ties fall through to the name
int _USERENTRY comparePlayers(const void *pa, const void *pb)
{
   const PlayerInfo *a = (const PlayerInfo *) pa;
   const PlayerInfo *b = (const PlayerInfo *) pb;
   bool tie = false;
   bool less = true;
   switch (sortKeyNow)
   {
      case 0:
      {
         int c = stricmp(a->name, b->name);
         if (c == 0)
            tie = true;
         else
            less = c < 0;
         break;
      }
      case 1:
         if (a->team == b->team) tie = true; else { less = a->team < b->team; }
         break;
      case 2:
      {
         SIVehDef *da = findVehicleDefinition(a->vehicle);
         SIVehDef *db = findVehicleDefinition(b->vehicle);
         const char *sa = 0;
         const char *sb = 0;
         if (da)
            sa = SimTagDictionary::getString(sortManager, da->nameTag);
         if (db)
            sb = SimTagDictionary::getString(sortManager, db->nameTag);
         if (sa == sb)
            tie = true;
         else if (!sa)
            less = true;
         else if (!sb)
            less = false;
         else
         {
            int c = stricmp(sa, sb);
            if (c == 0)
               tie = true;
            else
               less = c < 0;
         }
         break;
      }
   }
   if (tie)
   {
      int c = stricmp(a->name, b->name);
      if (c == 0)
         return 0;
      less = c < 0;
   }
   if (less)
   {
      int r = -1;
      if (!sortIncNow)
         r += 2;
      return r;
   }
   int r = 1;
   if (!sortIncNow)
      r += -2;
   return r;
}

// 0x4e4500 (the vtable and the Responder thunks come with it)
GuiPlayerList::GuiPlayerList()
{
   numColumns = 3;
   fixedSize.set(1, 0);
   fontNameTagHL = 0x251de;
   fontNameTagDisabled = 0x251df;
   numRows = 0;
   varPrefix = "$client::GFLPlayerList";
   tag = 0x230ff;
   sortIncreasing = false;
   info = 0;
}

// 0x4e4578, slot 13: the column headers, widths (console variables $client::GFLPlayerListN) and ids; the sort column and direction;
// then the list shows the players of the join screen's game info
bool GuiPlayerList::onAdd()
{
   if (!Parent::onAdd())
      return false;

   int col = 0;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fc58));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLPlayerList0", 0x9b));
   columns[col].id = 0;
   col++;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fc59));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLPlayerList1", 0x32));
   columns[col].id = 1;
   col++;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fc5a));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLPlayerList2", 0x50));
   columns[col].id = 2;
   col++;
   numColumns = col;
   sortKey = Console->getIntVariable("$client::GFLPlayerListSort", 0);
   if (numColumns <= sortKey)
      sortKey = 0;
   sortIncreasing = Console->getBoolVariable("$client::GFLPlayerListSortInc", true);
   sort();
   loadColumns();
   SimObject *screen = manager->findObject(0x281);
   setInfo((GameInfo *) ((char *) screen + 0x98));
   return true;
}

// 0x4e47a4 (GUESS 0.3): show the players of that game info
void GuiPlayerList::setInfo(GameInfo *gi)
{
   info = gi;
   sort();
   if (info)
      numRows = info->players.size();
}

// 0x4e47d0, slot 66: sort the rows by the column and direction in use
void GuiPlayerList::sort()
{
   if (info)
   {
      sortKeyNow = sortKey;
      sortIncNow = sortIncreasing;
      sortManager = manager;
      if (info->players.size() > 1)
         m_qsort(info->players.address(), info->players.size(), sizeof(PlayerInfo), comparePlayers);
   }
}

// 0x4e4820, slot 43
void GuiPlayerList::onPreRender()
{
}

// 0x4e4824, slot 72: draw the text of a cell (name, team name or vehicle name), then the grid
void GuiPlayerList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   if (info)
   {
      GFXFont *font = (row == selectedRow) ? hFontHL : hFontDisabled;
      bool draw = true;
      const char *text = 0;
      int xOffset = 0;
      switch (columns[col].id)
      {
         case 0:
            text = info->players[row].name;
            break;
         case 1:
         {
            if (info->players[row].team > 0 && info->players[row].team <= 8)
               text = getTeamName(info->players[row].team, manager);
            break;
         }
         case 2:
         {
            SIVehDef *def = findVehicleDefinition(info->players[row].vehicle);
            if (def)
               text = SimTagDictionary::getString(manager, def->nameTag);
            break;
         }
      }
      if (draw && text && *text)
      {
         Point2I textPos(xOffset + 4, ((cellHeight - font->getHeight()) >> 1) - 3);
         textPos += pos;
         sfc->drawText_p(font, &textPos, text);
      }
      Parent::onRenderCell(sfc, col, pos, row);
   }
}

// 0x4e49c4, slot 44 of GuiPlayerScrollList (GUESS 0.3): make the list and hand it to the scroll container
void GuiPlayerScrollList::onWake()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      GuiPlayerList *list = new GuiPlayerList;
      manager->addObject(list);
      setList(list);
   }
}

};
