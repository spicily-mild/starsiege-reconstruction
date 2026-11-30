// Reconstruction (retail 1.000, Starsiege-only; class run `gsl1` 2026-11-30, run 1 of 2). The 1999 file of SimGui::GuiServerList (the server
// list of the join screen), retail 0x4e4a64-0x4e6678.
// BOUNDS (evidence): starts at the sort comparator 0x4e4a64 right after the ten Responder thunks 0x4e4a14-0x4e4a5c of the previous file (their
// Responder vtable is not ours); the data starts at 0x6d7ff0 (the static sort key and direction, then ".sae" ".dtb" ".dtf" and the console variable
// names); ends with its own ten 8-byte Responder thunks 0x4e6628-0x4e6670 (Responder vtable 0x6d828c, ends 0x6d82d4); 0x4e6678 on is the phone list file.
// Functions: compare 0x4e4a64, ctor 0x4e4e9c, onAdd 0x4e4f70, onCellSelect 0x4e56f4, setSelectedRow 0x4e5734, findSelectedAddress 0x4e57b8,
// addAddress 0x4e583c, addServer 0x4e5974, removeAddress 0x4e5c68, clear 0x4e5d3c, sort 0x4e5da0, onRenderCell 0x4e5dfc, then GuiServerScrollList
// 0x4e650c (inline new GuiServerList; the scroll list's vtable 0x6d4eb4 lies in another file) and the Vector<GameInfo*> instances 0x4e6544 (dtor),
// 0x4e6574 (ctor), 0x4e6590 (resize). Names are GUESSES (0.3), see simGuiServerList.h.
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiCanvas.h"
#include "simGuiServerList.h"
#include "simTagDictionary.h"
#include "console.h"
#include "m_qsort.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

typedef ESCSDelegate::GameInfo GameInfo;

// a flag of a record that answered with the right game version (the same test sits inline in the comparator and in onRenderCell)
static inline bool flagSet(GameInfo *i, int f)
{
   return i->match ? (i->flags & f) != 0 : false;
}

// the sort of the list (set by sort() just before the qsort; retail 0x6d7ff0 / 0x6d7ff4)
static int gServerSortKey = 0;
static bool gServerSortInc = true;

// 0x4e4a64 (run 2: 99.0% under funcdiff with the static removed; EXACT since 2026-11-30 (lead: case 9 spelt `before = !b->b5e`, strict try_func 100% with the static removed; a char b5e did NOT help); conditions in parentheses, operands a < b, if/else for the status codes are what moved it from 86%): qsort comparator over GameInfo pointers; column ids as set by onAdd (0 name, 1 ping, 2 version, 3 address, 4 team play, 5 cpu speed,
// 6 players, 7 mission, 8 status, 9 favorite)
static int _USERENTRY compareServers(const void *pa, const void *pb)
{
   GameInfo *a = *(GameInfo **)pa;
   GameInfo *b = *(GameInfo **)pb;
   bool done = false;
   bool equal = false;
   bool before = true;

   if (gServerSortKey > 3 && gServerSortKey < 8)
   {
      if (!a->match && !b->match)
      {
         int c = stricmp(a->serverName, b->serverName);
         if (c == 0)
            equal = true;
         else
            before = c < 0;
         done = true;
      }
      else if (!a->match)
         return 1;
      else if (!b->match)
         return -1;
   }
   if (!done && (gServerSortKey != 0 && gServerSortKey < 8 && gServerSortKey != 3))
   {
      if (!a->valid && !b->valid)
      {
         int c = stricmp(a->serverName, b->serverName);
         if (c == 0)
            equal = true;
         else
            before = c < 0;
         done = true;
      }
      else if (!a->valid)
         return 1;
      else if (!b->valid)
         return -1;
   }
   if (!done && (gServerSortKey > 3 && gServerSortKey < 8 && gServerSortKey != 6))
   {
      if (a->pingOnly && a->pingOnly)      // retail tests a's flag twice (0x4e4b66, 0x4e4b6b)
      {
         int c = stricmp(a->serverName, b->serverName);
         if (c == 0)
            equal = true;
         else
            before = c < 0;
         done = true;
      }
      else if (a->pingOnly)
         return 1;
      else if (b->pingOnly)
         return -1;
   }
   if (!done)
   {
      switch (gServerSortKey)
      {
         case 0:
         {
            int c = stricmp(a->serverName, b->serverName);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 1:
            if (a->ping == b->ping)
               equal = true;
            else
               before = a->ping < b->ping;
            break;
         case 2:
         {
            int c = stricmp(a->version, b->version);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 3:
         {
            int c = stricmp(a->address, b->address);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 4:
            if (a->teamPlay == b->teamPlay)
               equal = true;
            else
               before = a->teamPlay < b->teamPlay;
            break;
         case 5:
            if (a->cpuSpeed == b->cpuSpeed)
               equal = true;
            else
               before = a->cpuSpeed < b->cpuSpeed;
            break;
         case 6:
            if (a->numPlayers == b->numPlayers)
               equal = true;
            else
               before = a->numPlayers < b->numPlayers;
            break;
         case 7:
         {
            int c = stricmp(a->mission, b->mission);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 8:
         {
            int sa, sb;
            if (a->b5f || a->pingOnly)
            {
               if (a->pingOnly && !a->match)
                  sa = 1;
               else
                  sa = 3;
            }
            else if (a->b60)
               sa = 4;
            else if (!a->valid)
               sa = 2;
            else
            {
               if (flagSet(a, 4))
                  sa = 5;
               else
                  sa = 6;
            }
            if (b->b5f || b->pingOnly)
            {
               if (b->pingOnly && !b->match)
                  sb = 1;
               else
                  sb = 3;
            }
            else if (b->b60)
               sb = 4;
            else if (!b->valid)
               sb = 2;
            else
            {
               if (flagSet(b, 4))
                  sb = 5;
               else
                  sb = 6;
            }
            equal = sa == sb;
            if (!equal)
               before = sa < sb;
            break;
         }
         case 9:
            equal = b->b5e == a->b5e;
            if (!equal)
               before = !b->b5e;   // 2026-11-30 lead: `!` gives retail's movsx/cmp 1/sbb/neg (the `== 0` and cast spellings give test/sete); bool kept, no header change
            break;
      }
   }
   if (equal)
   {
      int c = stricmp(a->serverName, b->serverName);
      if (c == 0)
         return 0;
      before = c < 0;
   }
   if (before)
      return gServerSortInc ? -1 : 1;
   return gServerSortInc ? 1 : -1;
}

// 0x4e4e9c
GuiServerList::GuiServerList()
   : servers(5)
{
   // (base constructor 0x4f7804 first; the members below are the ones the retail constructor stores, in its order)
   numColumns = 10;
   fixedSize.set(1, 0);
   fontNameTagHL = 0x251de;
   fontNameTagDisabled = 0x251df;
   tag = 0x230f3;
   numRows = 0;
   varPrefix = "$client::GFLServerList";
   selectedAddress = 0;
   sortIncreasing = false;
}

// 0x4e4f70 (run 2, stop rule: retail unlocks via obj in edx first (no xchg) and re-reads [esi]; 8 spellings (comma in each argument position, reference/pointer locals, ResourceObject local, explicit unlock) and the permuter (3 rounds) did not move it; -S 77%), slot 13: the column headers, widths (console variables $client::GFLServerListN) and ids; the sort column and direction
bool GuiServerList::onAdd()
{
   if (!Parent::onAdd())
      return false;

   icon0 = SimResource::loadByTag(manager, 0x27110, true);
   icon0->attribute |= BMA_TRANSPARENT;
   icon1 = SimResource::loadByTag(manager, 0x2711e, true);
   icon1->attribute |= BMA_TRANSPARENT;
   icon3 = SimResource::loadByTag(manager, 0x27187, true);
   icon3->attribute |= BMA_TRANSPARENT;
   icon5 = SimResource::loadByTag(manager, 0x27189, true);
   icon5->attribute |= BMA_TRANSPARENT;
   icon6 = SimResource::loadByTag(manager, 0x2718a, true);
   icon6->attribute |= BMA_TRANSPARENT;
   icon4 = SimResource::loadByTag(manager, 0x27188, true);
   icon4->attribute |= BMA_TRANSPARENT;
   icon2 = SimResource::loadByTag(manager, 0x27131, true);
   icon2->attribute |= BMA_TRANSPARENT;
   fontNoMatch = SimResource::loadByTag(manager, 0x251e2, true);

   strcpy(columns[0].name, SimTagDictionary::getString(manager, 0x1fc4e));
   setColumnLimits(0, 30, 300);
   setColumnWidth(0, Console->getIntVariable("$client::GFLServerList0", 0x91));
   columns[0].id = 0;
   strcpy(columns[1].name, SimTagDictionary::getString(manager, 0x1fc4f));
   setColumnLimits(1, 30, 300);
   setColumnWidth(1, Console->getIntVariable("$client::GFLServerList1", 0x3c));
   columns[1].id = 1;
   strcpy(columns[2].name, SimTagDictionary::getString(manager, 0x1fc51));
   setColumnLimits(2, 30, 300);
   setColumnWidth(2, Console->getIntVariable("$client::GFLServerList6", 0x50));
   columns[2].id = 6;
   strcpy(columns[3].name, SimTagDictionary::getString(manager, 0x1fd74));
   setColumnLimits(3, 30, 300);
   setColumnWidth(3, Console->getIntVariable("$client::GFLServerList7", 0x82));
   columns[3].id = 7;
   strcpy(columns[4].name, SimTagDictionary::getString(manager, 0x1fc06));
   setColumnLimits(4, 30, 300);
   setColumnWidth(4, Console->getIntVariable("$client::GFLServerList8", 0x50));
   columns[4].id = 8;
   strcpy(columns[5].name, SimTagDictionary::getString(manager, 0x1fc50));
   setColumnLimits(5, 30, 300);
   setColumnWidth(5, Console->getIntVariable("$client::GFLServerList4", 100));
   columns[5].id = 4;
   strcpy(columns[6].name, SimTagDictionary::getString(manager, 0x1fc93));
   setColumnLimits(6, 30, 300);
   setColumnWidth(6, Console->getIntVariable("$client::GFLServerList5", 0x50));
   columns[6].id = 5;
   strcpy(columns[7].name, SimTagDictionary::getString(manager, 0x1fd80));
   setColumnLimits(7, 30, 300);
   setColumnWidth(7, Console->getIntVariable("$client::GFLServerList9", 0x3c));
   columns[7].id = 9;
   strcpy(columns[8].name, SimTagDictionary::getString(manager, 0x1fd73));
   setColumnLimits(8, 30, 300);
   setColumnWidth(8, Console->getIntVariable("$client::GFLServerList2", 0x5a));
   columns[8].id = 2;
   strcpy(columns[9].name, SimTagDictionary::getString(manager, 0x1fd77));
   setColumnLimits(9, 30, 300);
   setColumnWidth(9, Console->getIntVariable("$client::GFLServerList3", 200));
   columns[9].id = 3;

   numColumns = 10;
   sortKey = Console->getIntVariable("$client::GFLServerListSort", 0);
   if (sortKey >= numColumns)
      sortKey = 0;
   sortIncreasing = Console->getBoolVariable("$client::GFLServerListSortInc", true);
   sort();
   loadColumns();
   return true;
}

// 0x4e56f4, slot 69: a click on the favorite column toggles the flag of the row
void GuiServerList::onCellSelect(int row, int col)
{
   if (columns[col].id == 9)
   {
      servers[row]->b5e = !servers[row]->b5e;
      setUpdate();
   }
}

// 0x4e5734, slot 67: remember the address of the selected row
void GuiServerList::setSelectedRow(int row)
{
   Parent::setSelectedRow(row);
   delete [] selectedAddress;
   selectedAddress = 0;
   if (selectedRow >= 0 && selectedRow < numRows)
      selectedAddress = strnew(servers[selectedRow]->address);
}

// 0x4e57b8 (GUESS): after a sort, find the remembered address again and select its row, else clear the selection
void GuiServerList::findSelectedAddress()
{
   bool found = false;
   if (selectedAddress)
   {
      for (int i = 0; i < servers.size(); i++)
      {
         if (!strcmp(selectedAddress, servers[i]->address))
         {
            selectedRow = i;
            found = true;
            break;
         }
      }
   }
   if (!found)
   {
      selectedRow = -1;
      delete [] selectedAddress;
      selectedAddress = 0;
   }
}

// 0x4e583c (GUESS 0.3): add a favorite / typed-in address as a server row that has not answered yet
void GuiServerList::addAddress(const char *name, const char *address, bool favorite)
{
   GameInfo info;
   info.serverName[0] = '\0';
   if (name)
   {
      strncpy(info.serverName, name, 0x16);
      info.serverName[0x15] = '\0';
   }
   strncpy(info.address, address, 0x28);
   info.address[0x27] = '\0';
   info.version[0] = '\0';
   info.valid = false;
   info.match = true;
   info.b5e = favorite;
   info.ping = 99999;
   info.flags = 0;
   addServer(&info);
}

// 0x4e5974 (GUESS 0.3): copy a record into the list (replacing the one with the same address, keeping its favorite flag), then sort
void GuiServerList::addServer(GameInfo *info)
{
   bool replaced = false;
   info->serverName[0x15] = '\0';       // retail 0x4e597d, 0x4e5981: the name and the address are cut before the copy
   info->address[0x27] = '\0';
   GameInfo *copy = new GameInfo;
   *copy = *info;
   for (int i = 0; i < servers.size(); i++)
   {
      if (!strcmp(info->address, servers[i]->address))
      {
         copy->b5e = servers[i]->b5e;
         delete servers[i];
         servers[i] = copy;
         replaced = true;
         break;
      }
   }
   if (!replaced)
      servers.push_back(copy);
   sort();
}

// 0x4e5c68 (GUESS 0.3)
void GuiServerList::removeAddress(const char *address)
{
   for (int i = 0; i < servers.size(); i++)
   {
      if (!strcmp(address, servers[i]->address))
      {
         int next = i + 1;
         if (next >= servers.size())
            next = i - 1;
         setSelectedRow(next);
         delete servers[i];
         servers.erase(i);
         sort();
         break;
      }
   }
}

// 0x4e5d3c (GUESS 0.3)
void GuiServerList::clear()
{
   numRows = 0;
   for (int i = 0; i < servers.size(); i++)
      delete servers[i];
   servers.clear();
   delete [] selectedAddress;
   selectedAddress = 0;
}

// 0x4e5da0, slot 66
void GuiServerList::sort()
{
   numRows = servers.size();
   gServerSortKey = sortKey;
   gServerSortInc = sortIncreasing;
   if (servers.size() > 1)
      m_qsort(servers.address(), servers.size(), 4, compareServers);
   findSelectedAddress();
   setUpdate();
}

// 0x4e5dfc, slot 72 (FIRST DRAFT, run 2 iterates): one cell of a row; the column id says what it shows (0 name with its flag icons, 1 ping bar
// and number, 2 version, 3 address, 4 team play, 5 cpu speed, 6 players "n/max", 7 mission, 8 status text, 9 favorite star)
void GuiServerList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   GameInfo *info = servers[row];
   Resource<GFXFont> *fontRes;
   if (info->match)
   {
      if (row == selectedRow)
         fontRes = &hFontHL;
      else
         fontRes = &hFontDisabled;
   }
   else
      fontRes = &fontNoMatch;
   GFXFont *font = *fontRes;
   bool draw = true;
   const char *text = 0;
   int advance = 0;
   char buf[128];

   switch (columns[col].id)
   {
      case 0:
      {
         Point2I at(pos.x + 4, ((cellHeight - icon0->getHeight()) >> 1) + pos.y);
         if (row == selectedRow)
            sfc->drawBitmap2d(icon0, &at, GFX_FLIP_NONE);
         advance += icon0->getWidth() + 3;
         if (flagSet(info, 1))
         {
            at.x = pos.x + advance + 4;
            at.y = ((cellHeight - icon1->getHeight()) >> 1) + pos.y;
            sfc->drawBitmap2d(icon1, &at, GFX_FLIP_NONE);
            advance += icon1->getWidth() + 3;
         }
         if (flagSet(info, 2))
         {
            at.x = pos.x + advance + 4;
            at.y = ((cellHeight - icon2->getHeight()) >> 1) + pos.y;
            sfc->drawBitmap2d(icon2, &at, GFX_FLIP_NONE);
            advance += icon2->getWidth() + 3;
         }
         if (flagSet(info, 0x20))
         {
            at.x = pos.x + advance + 4;
            at.y = ((cellHeight - icon3->getHeight()) >> 1) + pos.y;
            sfc->drawBitmap2d(icon3, &at, GFX_FLIP_NONE);
            advance += icon3->getWidth() + 3;
         }
         if (flagSet(info, 0x10))
         {
            at.x = pos.x + advance + 4;
            at.y = ((cellHeight - icon4->getHeight()) >> 1) + pos.y;
            sfc->drawBitmap2d(icon4, &at, GFX_FLIP_NONE);
            advance += icon4->getWidth() + 3;
         }
         text = info->serverName;
         break;
      }
      case 1:
         if (info->valid)
         {
            Resource<GFXBitmap> bar;
            Point2I at(pos.x + 4, ((cellHeight - icon0->getHeight()) >> 1) + pos.y);
            sprintf(buf, "%d", info->ping);
            text = buf;
            bar = SimResource::loadByTag(manager, info->ping > 300 ? 0x2718b : info->ping > 100 ? 0x2718c : 0x2718d, true);
            at.x = pos.x + advance + 4;
            at.y = ((cellHeight - bar->getHeight()) >> 1) + pos.y + 1;
            sfc->drawBitmap2d(bar, &at, GFX_FLIP_NONE);
            advance += bar->getWidth() + 8;
            bar.unlock();
         }
         break;
      case 2:
         if (info->valid)
            text = info->version;
         break;
      case 3:
         text = info->address;
         break;
      case 8:
         if (!info->b5f && !info->pingOnly)
         {
            if (info->b60)
               text = SimTagDictionary::getString(manager, 0x1fd7d);
            else if (!info->valid)
               text = "???";
            else if (flagSet(info, 4))
               text = SimTagDictionary::getString(manager, 0x1fd78);
            else
               text = SimTagDictionary::getString(manager, (flagSet(info, 8)) ? 0x1fd7a : 0x1fd79);
         }
         else if (info->pingOnly && info->match)
            text = SimTagDictionary::getString(manager, 0x1fd85);
         else
            text = SimTagDictionary::getString(manager, 0x1fd7c);
         break;
      case 9:
      {
         Point2I at(pos.x + 4, ((cellHeight - icon5->getHeight()) >> 1) + pos.y);
         Resource<GFXBitmap> &star = info->b5e ? icon5 : icon6;
         sfc->drawBitmap2d(star, &at, GFX_FLIP_NONE);
         break;
      }
   }
   if (info->match && info->valid)
   {
      switch (columns[col].id)
      {
         case 4:
            if (!info->pingOnly)
               text = SimTagDictionary::getString(manager, info->teamPlay == 2 ? 0x1fc35 : 0x1fc34);
            break;
         case 5:
            if (!info->pingOnly)
            {
               sprintf(buf, "%d", info->cpuSpeed);
               text = buf;
            }
            break;
         case 6:
            sprintf(buf, "%d/%d", info->numPlayers, info->maxPlayers);
            text = buf;
            break;
         case 7:
            if (!info->pingOnly)
               text = info->mission;
            break;
      }
   }
   if (draw && text && *text)
   {
      Point2I at(advance + 4 + pos.x, ((cellHeight - font->getHeight()) >> 1) - 3 + pos.y);
      sfc->drawText_p(font, &at, text);
   }
   Parent::onRenderCell(sfc, col, pos, row);
}

// 0x4e650c, slot 44 of GuiServerScrollList (GUESS 0.3): make the list and hand it to the scroll container
void GuiServerScrollList::onWake()
{
   GuiServerList *list = new GuiServerList;
   manager->addObject(list);
   setList(list);
}

};
