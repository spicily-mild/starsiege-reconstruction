// Reconstruction (retail 1.000, Starsiege-only; class run `phonelist1` 2026-11-30). File name GUESS (0.3). The 1999 file of
// SimGui::GuiPhoneList (a name / address list of the join screen), retail 0x4e6678-0x4e7134.
// BOUNDS (evidence): starts at the qsort comparator 0x4e6678 (pushed by sort() 0x4e6e18, no other caller) right after the ten Responder thunks
// 0x4e6628-0x4e6670 of the GuiServerList file; data starts at 0x6d82d0 (static sort key and direction, then ".sae" ".dtb" ".dtf" and the console
// variable names), ends with the type descriptor / vtable 0x6d836c and the Responder vtable 0x6d8498; the template instances of Vector<Entry>
// 0x4e7000 (dtor), 0x4e7030 (ctor), 0x4e704c (resize) and ten Responder thunks 0x4e70e4-0x4e712c close it.
// Functions: compare 0x4e6678, ctor 0x4e6734, onAdd 0x4e67c4, setSelectedRow 0x4e6984, findSelected 0x4e6a08, setSelected 0x4e6a88, addEntry 0x4e6af4,
// removeEntry 0x4e6cf4, clear 0x4e6dbc, sort 0x4e6e18, onRenderCell 0x4e6e74, GuiPhoneScrollList::onWake 0x4e6fc8. Names GUESSES (0.3), see guiPhoneList_p.h.
// Copied from the sibling simGuiServerList.cpp (same shapes).
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiCanvas.h"
#include "guiPhoneList_p.h"
#include "simTagDictionary.h"
#include "console.h"
#include "m_qsort.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

// the sort of the list (set by sort() just before the qsort; retail 0x6d82d0 / 0x6d82d4)
int gSortKey = 0;
bool gSortInc = true;

// 0x4e6678 (GUESS 0.3): qsort comparator over Entry rows; key 0 = name, 1 = address, ties fall through to the address
int _USERENTRY comparePhones(const void *pa, const void *pb)
{
   const GuiPhoneList::Entry *a = (const GuiPhoneList::Entry *) pa;
   const GuiPhoneList::Entry *b = (const GuiPhoneList::Entry *) pb;
   bool tie = false;
   bool less = true;
   switch (gSortKey)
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
      {
         int c = stricmp(a->address, b->address);
         if (c == 0)
            tie = true;
         else
            less = c < 0;
         break;
      }
   }
   if (tie)
   {
      int c = stricmp(a->address, b->address);
      if (c == 0)
         return 0;
      less = c < 0;
   }
   if (less)
   {
      int r = -1;
      if (!gSortInc)
         r += 2;
      return r;
   }
   int r = 1;
   if (!gSortInc)
      r += -2;
   return r;
}

// 0x4e6734
GuiPhoneList::GuiPhoneList()
   : entries(5)
{
   numColumns = 2;
   fixedSize.set(1, 0);
   fontNameTagHL = 0x251de;
   fontNameTagDisabled = 0x251df;
   tag = 0x230f5;
   numRows = 0;
   varPrefix = "$client::GFLPhoneList";
   selected = 0;
   sortIncreasing = false;
}

// 0x4e67c4, slot 13: the icon, the column headers, widths (console variables $client::GFLPhoneListN) and ids; the sort column and direction
bool GuiPhoneList::onAdd()
{
   if (!Parent::onAdd())
      return false;

   icon = SimResource::loadByTag(manager, 0x27110, true);
   icon->attribute |= BMA_TRANSPARENT;
   int col = 0;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fc4e));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLPhoneList0", 0x91));
   columns[col].id = 0;
   col++;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fd7f));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLPhoneList1", 0x3c));
   columns[col].id = 1;
   col++;
   numColumns = col;
   sortKey = Console->getIntVariable("$client::GFLPhoneListSort", 0);
   if (sortKey >= numColumns)
      sortKey = 0;
   sortIncreasing = Console->getBoolVariable("$client::GFLPhoneListSortInc", true);
   sort();
   loadColumns();
   return true;
}

// 0x4e6984, slot 67: remember the address of the selected row
void GuiPhoneList::setSelectedRow(int row)
{
   Parent::setSelectedRow(row);
   delete [] selected;
   selected = 0;
   if (selectedRow >= 0 && selectedRow < numRows)
      selected = strnew(entries[selectedRow].address);
}

// 0x4e6a08 (GUESS 0.3): after a sort, find the remembered address again and select its row, else clear the selection
void GuiPhoneList::findSelected()
{
   bool found = false;
   if (selected)
   {
      for (int i = 0; i < entries.size(); i++)
      {
         if (!strcmp(selected, entries[i].address))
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
      delete [] selected;
      selected = 0;
   }
}

// 0x4e6a88 (GUESS 0.3): select the row of an address
void GuiPhoneList::setSelected(const char *address)
{
   delete [] selected;
   selected = strnew(address);
   findSelected();
   setUpdate();
}

// 0x4e6af4 (GUESS 0.3): add a name / address pair (replacing the name of the row that has the address), then sort
void GuiPhoneList::addEntry(const char *name, const char *address)
{
   bool replaced = false;
   for (int i = 0; i < entries.size(); i++)
   {
      if (!strcmp(entries[i].address, address))
      {
         delete [] entries[i].address;
         delete [] entries[i].name;
         entries[i].address = strnew(address);
         entries[i].name = name ? strnew(name) : 0;
         replaced = true;
         break;
      }
   }
   if (!replaced)
   {
      Entry e;
      e.address = strnew(address);
      e.name = name ? strnew(name) : 0;
      entries.push_back(e);
   }
   sort();
}

// 0x4e6cf4 (GUESS 0.3). 186th round: strict SAME-SHAPE 100% but 208 vs 200 B (first inline-strcmp jne threaded to the loop increment; retail jumps to the 2nd jne). Tried: return/break/continue, else-form, while, do-while, ++i, ==0, int/bool temp, swapped operands, index=size: none moves it.
void GuiPhoneList::removeEntry(const char *address)
{
   for (int i = 0; i < entries.size(); i++)
   {
      if (!strcmp(address, entries[i].address))
      {
         int next = i + 1;
         if (next >= entries.size())
            next = i - 1;
         setSelectedRow(next);
         delete entries[i].name;
         delete entries[i].address;
         entries.erase(i);
         sort();
         return;
      }
   }
}

// 0x4e6dbc (GUESS 0.3)
void GuiPhoneList::clear()
{
   numRows = 0;
   for (int i = 0; i < entries.size(); i++)
   {
      delete entries[i].name;
      delete entries[i].address;
   }
   entries.clear();
   delete [] selected;
   selected = 0;
}

// 0x4e6e18, slot 66
void GuiPhoneList::sort()
{
   numRows = entries.size();
   gSortKey = sortKey;
   gSortInc = sortIncreasing;
   if (entries.size() > 1)
      m_qsort(entries.address(), entries.size(), sizeof(Entry), comparePhones);
   findSelected();
   setUpdate();
}

// 0x4e6e74, slot 72: draw one cell (column 0 the name with the icon on the selected row, column 1 the address), then the grid
void GuiPhoneList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   GFXFont *font = (row == selectedRow) ? hFontHL : hFontDisabled;
   const char *text = 0;
   switch (columns[col].id)
   {
      case 0:
      {
         Point2I at(pos.x + 4, ((cellHeight - icon->getHeight()) >> 1) + pos.y);
         if (row == selectedRow)
            sfc->drawBitmap2d(icon, &at, GFX_FLIP_NONE);
         text = entries[row].name;
         break;
      }
      case 1:
         text = entries[row].address;
         break;
   }
   if (text && *text)
   {
      Point2I textPos(icon->getWidth() + 7, ((cellHeight - font->getHeight()) >> 1) - 3);
      textPos += pos;
      sfc->drawText_p(font, &textPos, text);
   }
   Parent::onRenderCell(sfc, col, pos, row);
}

// 0x4e6fc8, slot 44 of GuiPhoneScrollList (GUESS 0.3): make the list and hand it to the scroll container
void GuiPhoneScrollList::onWake()
{
   GuiPhoneList *list = new GuiPhoneList;
   manager->addObject(list);
   setList(list);
}

};
