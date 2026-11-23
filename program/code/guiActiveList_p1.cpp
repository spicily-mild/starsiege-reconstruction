// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray / SimGui::GuiActiveList, part p1 of guiActiveList.cpp (the draft with the
// bounds, evidence and notes on the functions that differ): setNumCols .. addObject(obj, cell): retail 0x4f639c-0x4f6618 (9 functions of GuiActiveArray). Layout and names (all GUESSES): guiActiveList.h.
#include "guiActiveList.h"
#include "simGuiActiveCtrl.h"

#define IDITG_ENUMERATE_LIST    1100029     // the tag of every inspector row here (0x10c8fd)

namespace SimGui
{

// 0x4f639c
void GuiActiveArray::setNumCols(int n)
{
   numCols = n;
}

// 0x4f63a4 (slot 13)
bool GuiActiveArray::onAdd()
{
   if (!Parent::onAdd())
      return false;
   return true;
}

// 0x4f63bc (slot 14)
void GuiActiveArray::onRemove()
{
   Parent::onRemove();
}

// 0x4f63c4 (slot 24)
void GuiActiveArray::removeObject(SimObject *obj)
{
   Point2I cell = findCell(obj);
   if (cell.x != -1)
   {
      cells[cell.y][cell.x].obj = 0;
      cells[cell.y][cell.x].fixed = false;
      Control *loose = takeLooseControl();
      if (loose)
         placeInFirstFree(loose);
      root->rebuildTabList();
   }
   Parent::removeObject(obj);
}

// 0x4f6438 (slot 18)
void GuiActiveArray::onDeleteNotify(SimObject *obj)
{
   Point2I cell = findCell(obj);
   if (cell.x != -1)
   {
      cells[cell.y][cell.x].obj = 0;
      cells[cell.y][cell.x].fixed = false;
      Control *loose = takeLooseControl();
      if (loose)
         placeInFirstFree(loose);
      root->rebuildTabList();
   }
   Parent::onDeleteNotify(obj);
}

// 0x4f64ac: the last placed-by-default control (fixed == false), taken out of its cell (0 = none)
Control *GuiActiveArray::takeLooseControl()
{
   int row, col;
   for (row = 255; row >= 0; row--)
      for (col = numCols - 1; col >= 0; col--)
      {
         if (cells[row][col].obj && !cells[row][col].fixed)
         {
            Control *ctrl = static_cast<Control *>(cells[row][col].obj);
            cells[row][col].obj = 0;
            return ctrl;
         }
      }
   return 0;
}

// 0x4f64f8: the cell holding obj, (-1, -1) if none
Point2I GuiActiveArray::findCell(SimObject *obj)
{
   for (int row = 0; row < 256; row++)
      for (int col = 0; col < 4; col++)
         if (cells[row][col].obj == obj)
            return Point2I(col, row);
   return Point2I(-1, -1);
}

// 0x4f6540 (slot 23)
SimObject *GuiActiveArray::addObject(SimObject *obj)
{
   SimObject *result = Parent::addObject(obj);
   placeInFirstFree(obj);
   return result;
}

// 0x4f6564
SimObject *GuiActiveArray::addObject(SimObject *obj, Point2I cell)
{
   SimObject *result = Parent::addObject(obj);
   if (cells[cell.y][cell.x].obj)
   {
      SimObject *old = cells[cell.y][cell.x].obj;
      cells[cell.y][cell.x].obj = obj;
      cells[cell.y][cell.x].fixed = true;
      placeInFirstFree(old);
   }
   else
   {
      cells[cell.y][cell.x].obj = obj;
      cells[cell.y][cell.x].fixed = true;
   }
   layoutCell(cell);
   return result;
}

};
