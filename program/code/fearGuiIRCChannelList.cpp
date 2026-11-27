// Reconstruction (retail 1.000), Starsiege-only form of Tribes tribes/program/code/fearGuiIRCChannelList.cpp: SimGui::GuiIRCChannelFancyList
// (Tribes FGIRCChannelList; first built Oct 1998) and GuiIRCChannelScrollList::onWake. Layout and names: ircChannelList_p.h (GUESSES except RTTI names).
// Retail is NOT the Tribes file: the base is GuiFancyList (Starsiege-only), the sort/column code of Tribes (ColumnInfo, gChannelInfo, four callbacks)
// is replaced by two GuiFancyList columns and one qsort callback, onRenderCell draws through the fancy list's row font/bitmap resources.
// BOUNDS (evidence 2026-11-26): code 0x4bff1c-0x4c0c7c, data 0x6cd8fc-0x6cd9c4 (+ the vtables 0x6cd9d0 and 0x6cdafc).
//  * 0x4bff1c is the qsort callback (reads the statics 0x720d00 / 0x6cd8fc, whose byte is the first of the file's data; ".sae" 0x6cd8fd follows as in
//    guiActiveList.cpp); 0x4bfeb8-0x4bff1b is the previous file's (GuiIRCBanControl) type-descriptor block.
//  * 0x4bff9c ctor, 0x4c0060 dtor, 0x4c01b8 onAdd, 0x4c03b4 clear, 0x4c03f4 showMatches, 0x4c0528 onRemove, 0x4c0550 sort, 0x4c059c addChannel,
//    0x4c0630 getSelectedChannel, 0x4c0654 onRenderCell, 0x4c0864 GuiIRCChannelScrollList::onWake (calls the list ctor), Vector<GuiIRCChannelFancyList::Channel *>
//    dtor/ctor/resize triple 0x4c08cc/0x4c08fc/0x4c0918 (48/28/152 B), type descriptors 0x4c09b0, inline virtuals 0x4c0a48 (scroll_Line_H 0x14) and
//    0x4c0a50 (scroll_Line_V = cellHeight), the Responder thunks 0x4c0a58-0x4c0b87 and the GuiFancyList destructor 0x4c0b88 (244 B, the file's
//    end block as in other GUI files). 0x4c0c7c is the next file's (GuiIRCChannelPropertiesControl) Control constructor.
#include "ircChannelList_p.h"

namespace SimGui
{

static bool sortNegate = false;          // 0x6cd8fc (set by sort() from sortIncreasing; the callback negates its result when set)
static int sortKeyNow;                   // 0x720d00 (bss: sortKey when sort() ran: 0 name, else topic)

// 0x4bff1c: qsort callback over GuiIRCChannelFancyList::Channel * elements: by name (key 0) or topic, null text sorts first
static int _USERENTRY compareChannels(const void *pa, const void *pb)
{
   GuiIRCChannelFancyList::Channel *a = *(GuiIRCChannelFancyList::Channel **)pa;
   GuiIRCChannelFancyList::Channel *b = *(GuiIRCChannelFancyList::Channel **)pb;
   const char *sa, *sb;
   if (sortKeyNow == 0)
   {
      sa = a->name;
      sb = b->name;
   }
   else
   {
      sa = a->topic;
      sb = b->topic;
   }
   int r;
   if (sa == NULL)
      r = -1;
   else if (sb == NULL)
      r = 1;
   else
      r = strcmp(sa, sb);
   return sortNegate ? 0 - r : r;
}

// 0x4bff9c
GuiIRCChannelFancyList::GuiIRCChannelFancyList()
   : channels(5), show(5)
{
   numColumns = 2;
   fontNameTag = 0x251d6;
   fontNameTagHL = 0x251d6;
   fontNameTagDisabled = 0x251d6;
   numRows = 0;
   cellHeight = 16;
   sortIncreasing = false;
   sortKey = 0;
   varPrefix = "$client::IRCChannelList";
   fixedSize.set(0, 0);
}

// 0x4c0060 (slot 7)
GuiIRCChannelFancyList::~GuiIRCChannelFancyList()
{
}

// 0x4c01b8 (slot 13)
bool GuiIRCChannelFancyList::onAdd()
{
   if (Parent::onAdd())
   {
      strcpy(columns[0].name, SimTagDictionary::getString(manager, 0x2001b));
      setColumnLimits(0, 50, 300);
      setColumnWidth(0, Console->getIntVariable("$client::IRCChannelList0", 150));
      columns[0].id = 0;
      strcpy(columns[1].name, SimTagDictionary::getString(manager, 0x2001c));
      setColumnLimits(1, 50, 700);
      setColumnWidth(1, Console->getIntVariable("$client::IRCChannelList1", 280));
      columns[1].id = 1;
      sortKey = Console->getIntVariable("$client::IRCChannelListSort", 0);
      if (sortKey > 1)
         sortKey = 0;
      sortIncreasing = Console->getBoolVariable("$client::IRCChannelListSortInc", true);
      sort();
      markBmp = SimResource::loadByTag(manager, 0x27110, true);
      fontNormal = SimResource::loadByTag(manager, 0x251d5, true);
      fontSelected = SimResource::loadByTag(manager, 0x251d4, true);
      fontInactive = SimResource::loadByTag(manager, 0x251d8, true);
      return true;
   }
   return false;
}

// 0x4c03b4 (Tribes clear)
void GuiIRCChannelFancyList::clear()
{
   for (int i = 0; i < channels.size(); i++)
      delete channels[i];
   channels.clear();
   show.clear();
   numRows = 0;
}

// 0x4c03f4 (Tribes showMatches): the rows whose name contains the text (case-insensitive; every row for an empty text)
void GuiIRCChannelFancyList::showMatches(const char *text)
{
   char szOne[256], szTwo[256];
   show.clear();
   for (int i = 0; i < channels.size(); i++)
   {
      strcpy(szOne, text);
      strcpy(szTwo, channels[i]->name ? channels[i]->name : "");
      strupr(szOne);
      strupr(szTwo);
      if (strlen(szOne) == 0 || strstr(szTwo, szOne))
         show.push_back(channels[i]);
   }
   numRows = show.size();
   sort();
}

// 0x4c0528 (slot 14)
void GuiIRCChannelFancyList::onRemove()
{
   clear();
   Parent::onRemove();
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false, NULL, 0);
}

// 0x4c0550 (slot 66)
void GuiIRCChannelFancyList::sort()
{
   numRows = show.size();
   if (numRows > 1)
   {
      sortNegate = sortIncreasing;
      sortKeyNow = sortKey;
      m_qsort(show.address(), numRows, sizeof(GuiIRCChannelFancyList::Channel *), compareChannels);
      setUpdate();
   }
}

// 0x4c059c (Tribes addChannel): the strings are kept, not copied; an existing name is not entered again
void GuiIRCChannelFancyList::addChannel(const char *name, const char *topic, bool)
{
   for (int i = 0; i < channels.size(); i++)
   {
      if (channels[i]->name && stricmp(channels[i]->name, name) == 0)
         return;
   }
   GuiIRCChannelFancyList::Channel *c = new Channel;
   c->name = name;
   c->topic = topic;
   channels.push_back(c);
   sort();
}

// 0x4c0630 (Tribes getSelectedChannel)
const char *GuiIRCChannelFancyList::getSelectedChannel()
{
   if (selectedRow >= 0 && selectedRow < show.size())
      return show[selectedRow]->name;
   return NULL;
}

// 0x4c0654 (slot 72): the name column gets the marker bitmap on the selected row, then the text in the row's font; the base draws the cell frame
void GuiIRCChannelFancyList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   Resource<GFXFont> font;
   if (row >= 0 && row < show.size())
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
            if (show[row]->name)
            {
               if (row == selectedRow)
               {
                  Point2I bmpPos(textPos.x, ((cellHeight - markBmp->getHeight()) >> 1) + textPos.y + 1);
                  sfc->drawBitmap2d(markBmp, &bmpPos);
               }
               textPos.x += markBmp->getWidth() + 5;
               sfc->drawText_p(font, &textPos, show[row]->name);
            }
            break;
         case 1:
            if (show[row]->topic)
               sfc->drawText_p(font, &textPos, show[row]->topic);
            break;
      }
   }
   Parent::onRenderCell(sfc, col, pos, row);
}

// 0x4c0864 (slot 44): builds the list control (tag 0x233cd) unless $Gui::NoAutoCreate is set and hands it to the scroll wrapper
void GuiIRCChannelScrollList::onWake()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      GuiIRCChannelFancyList *list = new GuiIRCChannelFancyList;
      manager->addObject(list);
      list->setTag(0x233cd);
      list->setMessage(0x233cd);
      setList(list);
   }
}

};
