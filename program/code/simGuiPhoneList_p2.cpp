// Reconstruction (retail 1.000, Starsiege-only; class run `phonelist1` 2026-11-30), PART 2 of simGuiPhoneList.cpp: retail 0x4e6dbc-0x4e7000 (clear, sort, onRenderCell,
// GuiPhoneScrollList::onWake) and the data 0x6d82d0 (the static sort key and direction). Waiting in simGuiPhoneList.cpp: the constructor with the vtable and
// thunks (it needs removeEntry, 0x4e6cf4, which stays 8 B longer: retail does not thread the first inline-strcmp jne). Bounds and layout: simGuiPhoneList.cpp.
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiCanvas.h"
#include "guiPhoneList_p.h"
#include "simTagDictionary.h"
#include "m_qsort.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

int gSortKey = 0;
bool gSortInc = true;

int _USERENTRY comparePhones(const void *pa, const void *pb);   // 0x4e6678 (part 1)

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
