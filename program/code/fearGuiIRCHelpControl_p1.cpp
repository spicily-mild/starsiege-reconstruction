// Reconstruction (retail 1.000), Starsiege-only: PART 1 of recon/program/code/fearGuiIRCHelpControl.cpp (the IRC server list; see its first comment for the
// bounds and the header recon/include/fearGuiIRCHelpControl_p.h). Retail range 0x4c33e8-0x4c37e0: selectServer .. GuiIRCServerScrollList::onWake.
// The rest of the file is not a part: 0x4c2d18 compareServers and 0x4c32a8 addServer are DIFF (register allocation, stop rule), and constructor, destructor,
// onAdd, clearServers, onRemove, sort (0x4c2db0-0x4c32a7, with the class vtable) wait on the callback's static (0x6ce4ac) that sits in the first function.
#include "fearGuiIRCHelpControl_p.h"

namespace SimGui
{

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
