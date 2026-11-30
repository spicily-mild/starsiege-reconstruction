// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPlayerList, part 1 of simGuiPlayerList.cpp: retail 0x4e4500-0x4e4a14 (constructor with the vtable and the Responder thunks, onAdd, setInfo, sort,
// onPreRender, onRenderCell, GuiPlayerScrollList::onWake) and the data 0x6d7dac-0x6d7e88 (the three statics, the header literals, the console variable
// names). The comparator 0x4e43a4 (98%, one extra reload of b->team) waits in simGuiPlayerList.cpp.
// Bounds and layout: simGuiPlayerList.cpp, guiPlayerList_p.h.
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

// 0x4e43a4: the comparator, defined in simGuiPlayerList.cpp (not exact yet)
int _USERENTRY comparePlayers(const void *pa, const void *pb);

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
