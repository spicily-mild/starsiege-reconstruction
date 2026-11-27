// Reconstruction (retail 1.000), Starsiege-only: the IRC server list, SimGui::GuiIRCServerFancyList (a GuiFancyList of name/port rows, the options
// screen's IRC server table) and SimGui::GuiIRCServerScrollList::onWake. File name is the queue's, NOT the content's: the brief named Tribes files
// fearGuiIRCHelpControl.cpp / fearGuiIRCActiveTextFormat.cpp, which are retail 0x4c1d3c.. / 0x4c28e0.. (other agents / swapped); this range has no Tribes file.
// Built from the draft recon/program/code/fearGuiIRCServerList.cpp (ircconn run, 2026-11-26; not edited) and the shape of the swapped sibling
// fearGuiIRCChannelList.cpp (sources.py: same GuiFancyList base, same ctor / onAdd / onRenderCell / sort pattern; Starsiege-only classes).
// BOUNDS (evidence 2026-11-27): code 0x4c2d18-0x4c3a18, data 0x6ce4ac-0x6ce580 (+ the vtables 0x6ce580 and 0x6ce6ac).
//  * 0x4c2d18 is the qsort callback (reads the statics 0x720d04 / 0x6ce4ac, whose byte is the first of the file's data; ".sae" 0x6ce4ad follows as in the
//    sibling); 0x4c2cd0-0x4c2d17 are the GuiTextFormat thunks that end the previous file (fearGuiIRCActiveFormat.cpp swapped 0x4c28e0-0x4c2d18).
//  * 0x4c2db0 ctor, 0x4c2e64 dtor, 0x4c2fac onAdd, 0x4c31a8 clearServers, 0x4c3204 onRemove, 0x4c322c sort (slot 66), 0x4c32a8 addServer, 0x4c33e8
//    selectServer, 0x4c3430 getSelected, 0x4c3450 / 0x4c36a8 inline getters, 0x4c3458 selectRow, 0x4c347c getServer, 0x4c3498 onRenderCell (slot 72),
//    0x4c36b0 deleteSelected, 0x4c3764 onKeyDown, 0x4c377c GuiIRCServerScrollList::onWake (builds the list, tag 0x2316a), Vector<ServerEntry *> dtor/ctor/
//    resize triple 0x4c37e4/0x4c3814/0x4c3830 (48/28/152 B), type descriptors 0x4c38c8.., Responder thunks 0x4c3958-0x4c39a7 (add eax,-0x6c; jmp).
//  * 0x4c3a18 is GuiIRCTextEdit's constructor (the next file, vtable users list of the brief).
#include "fearGuiIRCHelpControl_p.h"

namespace SimGui
{

static bool sortNegate = false;      // 0x6ce4ac (set by sort() from sortIncreasing; the callback negates its result when set)
static int sortKeyNow;               // 0x720d04 (bss: sortKey when sort() ran: 0 name, else port)

// 0x4c2d18: qsort callback over Vector<ServerEntry *> elements
int _USERENTRY compareServers(const void *pa, const void *pb)
{
   int key = sortKeyNow;
   ServerEntry *a = *(ServerEntry **)pa;
   ServerEntry *b = *(ServerEntry **)pb;
   const char *a1, *b1, *a2, *b2;
   if (key == 0)
   {
      a1 = a->name; b1 = b->name; a2 = a->port; b2 = b->port;
   }
   else
   {
      a1 = a->port; b1 = b->port; a2 = a->name; b2 = b->name;
   }
   int r = stricmp(a1, b1);
   if (r == 0)
   {
      if (sortNegate)
         return 0 - stricmp(a2, b2);
      return stricmp(a2, b2);
   }
   return sortNegate ? 0 - r : r;
}

// 0x4c2db0
GuiIRCServerFancyList::GuiIRCServerFancyList()
   : servers(5)
{
   numColumns = 2;
   fontNameTag = 0x251d6;
   fontNameTagHL = 0x251d6;
   fontNameTagDisabled = 0x251d6;
   numRows = 0;
   cellHeight = 16;
   sortIncreasing = false;
   sortKey = 0;
   varPrefix = "$client::IRCServerList";
   fixedSize.set(0, 0);
}

// 0x4c2e64 (slot 7)
GuiIRCServerFancyList::~GuiIRCServerFancyList()
{
}

// 0x4c2fac (slot 13)
bool GuiIRCServerFancyList::onAdd()
{
   if (Parent::onAdd())
   {
      strcpy(columns[0].name, SimTagDictionary::getString(manager, 0x2001b));
      setColumnLimits(0, 200, 500);
      setColumnWidth(0, Console->getIntVariable("$client::IRCServerList0", 375));
      columns[0].id = 0;
      strcpy(columns[1].name, SimTagDictionary::getString(manager, 0x1fc8c));
      setColumnLimits(1, 30, 300);
      setColumnWidth(1, Console->getIntVariable("$client::IRCServerList1", 104));
      columns[1].id = 1;
      sortKey = Console->getIntVariable("$client::IRCServerListSort", 0);
      if (sortKey > 1)
         sortKey = 0;
      sortIncreasing = Console->getBoolVariable("$client::IRCServerListSortInc", true);
      sort();
      markBmp = SimResource::loadByTag(manager, 0x27110, true);
      fontNormal = SimResource::loadByTag(manager, 0x251d5, true);
      fontSelected = SimResource::loadByTag(manager, 0x251d4, true);
      fontInactive = SimResource::loadByTag(manager, 0x251d8, true);
      return true;
   }
   return false;
}

// 0x4c31a8 (GUESS name 0.3)
void GuiIRCServerFancyList::clearServers()
{
   for (int i = 0; i < servers.size(); i++)
   {
      delete [] servers[i]->name;
      delete [] servers[i]->port;
      delete servers[i];
   }
   servers.clear();
   numRows = 0;
}

// 0x4c3204 (slot 14)
void GuiIRCServerFancyList::onRemove()
{
   clearServers();
   Parent::onRemove();
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false, NULL, 0);
}

// 0x4c322c (slot 66): re-sorts, keeping the selected server selected by name
void GuiIRCServerFancyList::sort()
{
   char *selected = NULL;
   numRows = servers.size();
   if (numRows > 1)
   {
      if (selectedRow >= 0 && selectedRow < servers.size())
         selected = servers[selectedRow]->name;
      sortNegate = sortIncreasing;
      sortKeyNow = sortKey;
      m_qsort(servers.address(), numRows, sizeof(ServerEntry *), compareServers);
      setUpdate();
      if (selected)
         selectServer(selected);
   }
}

// 0x4c32a8: an entry with the same name and port is not entered again; the port defaults to "6667"
void GuiIRCServerFancyList::addServer(const char *name, const char *port)
{
   if (name && *name)
   {
      if (!port || !*port)
         port = "6667";
      for (int i = 0; i < servers.size(); i++)
      {
         if (stricmp(servers[i]->name, name) == 0 && stricmp(servers[i]->port, port) == 0)
            return;
      }
      ServerEntry *e = new ServerEntry;
      e->name = strnew(name);
      e->port = strnew(port);
      servers.push_back(e);
      sort();
   }
}

// 0x4c33e8
void GuiIRCServerFancyList::selectServer(const char *name)
{
   if (name && *name)
   {
      for (int i = 0; i < servers.size(); i++)
      {
         if (!stricmp(name, servers[i]->name))
         {
            selectedRow = i;
            return;
         }
      }
   }
}

// 0x4c3430
ServerEntry *GuiIRCServerFancyList::getSelected()
{
   if (selectedRow >= 0 && selectedRow < servers.size())
      return servers[selectedRow];
   return NULL;
}

// 0x4c3450
int GuiIRCServerFancyList::getSelectedIndex()
{
   return selectedRow;
}

// 0x4c3458: selects a row (-1 = none) and fires the list's action
void GuiIRCServerFancyList::selectRow(int row)
{
   // retail 1.000: row >= -1 is tested before the count is loaded; the count is a local compared as `n > row` (other spellings: wrong cmp order)
   if (row >= -1)
   {
      int n = servers.size();
      if (n > row)
      {
         selectedRow = row;
         if (selectedRow >= 0)
            onAction();
      }
   }
}

// 0x4c347c
ServerEntry *GuiIRCServerFancyList::getServer(int row)
{
   if (row >= 0 && row < servers.size())
      return servers[row];
   return NULL;
}

// 0x4c3498 (slot 72): the name column gets the marker bitmap on the selected row, then the text in the row's font; the base draws the cell frame
void GuiIRCServerFancyList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   Resource<GFXFont> font;
   if (row >= 0 && row < servers.size())
   {
      Point2I textPos(pos.x + 4, pos.y);
      if (active)
      {
         if (row == selectedRow)
            font = fontSelected;
         else
            font = fontNormal;
      }
      else
         font = fontInactive;
      switch (columns[col].id)
      {
         case 0:
            if (servers[row]->name)
            {
               if (row == selectedRow)
               {
                  Point2I bmpPos(textPos.x, ((cellHeight - markBmp->getHeight()) >> 1) + textPos.y + 1);
                  sfc->drawBitmap2d(markBmp, &bmpPos);
               }
               textPos.x += markBmp->getWidth() + 5;
               sfc->drawText_p(font, &textPos, servers[row]->name);
            }
            break;
         case 1:
            if (servers[row]->port)
               sfc->drawText_p(font, &textPos, servers[row]->port);
            break;
      }
   }
   Parent::onRenderCell(sfc, col, pos, row);
}

// 0x4c36a8
int GuiIRCServerFancyList::getCount()
{
   return servers.size();
}

// 0x4c36b0: removes the selected server and re-sorts
void GuiIRCServerFancyList::deleteSelected()
{
   if (selectedRow >= 0 && selectedRow < servers.size())
   {
      delete [] servers[selectedRow]->name;
      delete [] servers[selectedRow]->port;
      delete servers[selectedRow];
      servers.erase(selectedRow);
      selectedRow = -1;
      sort();
   }
}

// 0x4c3764
void GuiIRCServerFancyList::onKeyDown(const Event &event)
{
   Parent::onKeyDown(event);
   onAction();
}

// 0x4c377c (slot 44): builds the list control (tag 0x2316a) unless $Gui::NoAutoCreate is set and hands it to the scroll wrapper
void GuiIRCServerScrollList::onWake()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      GuiIRCServerFancyList *list = new GuiIRCServerFancyList;
      manager->addObject(list);
      list->setTag(0x2316a);
      list->setMessage(0x2316a);
      setList(list);
   }
}

};
