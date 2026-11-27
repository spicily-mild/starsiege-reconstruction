// Reconstruction (retail 1.000), Starsiege-only: part p1 of guiCellList.cpp, retail 0x4e7198-0x4e75b3 (GuiCellList::setSelected, onMouseDown, onKeyRepeat,
// onKeyDown, moveSelection, scrollToSelected, cellAt; 7 functions, no data). It leaves out the constructor 0x4e7134 (it emits the vtable and
// the Responder thunks 0x4e78d0-0x4e7918, C30) and onRender 0x4e75b4 (stop rule: see guiCellList.cpp). The twin file ArrayCtrl_g_4e71fc.cpp
// (onKeyRepeat 0x4e71fc) is replaced by this part. Bounds of the whole 1999 file and the layout evidence: guiCellList.cpp, guiCellList_p.h. Names are GUESSES.
#include "guiCellList_p.h"
#include <dinput.h>

namespace SimGui
{

// 0x4e7198 (slot 66)
void GuiCellList::setSelected(Int32 index)
{
   if (index >= -1 && index < numCells)
   {
      setUpdate();
      selected = index;
   }
}

// 0x4e71bc (slot 54)
void GuiCellList::onMouseDown(const Event &event)
{
   Parent::onMouseDown(event);
   Point2I local = globalToLocalCoord(event.ptMouse);
   int cell = cellAt(local);
   if (cell > -1)
      setSelected(cell);
}

// 0x4e71fc (slot 68; a twin file, ArrayCtrl_g_4e71fc.cpp, holds it in the relink)
void GuiCellList::onKeyRepeat(const Event &event)
{
   if (root->getFirstResponder() == (Responder *) this)
      onKeyDown(event);
}

// 0x4e721c (slot 59)
void GuiCellList::onKeyDown(const Event &event)
{
   if (numCells)
   {
      if (horizontal == 1)
      {
         switch (event.diKeyCode)
         {
            case DIK_RIGHT:
               moveSelection(1);
               return;
            case DIK_LEFT:
               moveSelection(0);
               return;
         }
      }
      if (horizontal == 0)
      {
         switch (event.diKeyCode)
         {
            case DIK_DOWN:
               moveSelection(3);
               return;
            case DIK_UP:
               moveSelection(2);
               return;
         }
      }
   }
   Parent::onKeyDown(event);
}

// 0x4e7284: dir 0 / 2 = one cell back (left / up), 1 / 3 = one cell on (right / down); scrolls the list inside its parent so the cell stays in view
void GuiCellList::moveSelection(UInt32 dir)
{
   setUpdate();
   if (numCells == 0)
      return;
   switch (dir)
   {
      case 0:
      case 2:
         selected--;
         if (selected < 0)
            selected = 0;
         break;
      case 1:
      case 3:
         selected++;
         if (selected >= numCells)
            selected = numCells - 1;
         break;
   }
   setSelected(selected);
   RectI view(0, 0, parent->extent.x - 1, parent->extent.y);
   RectI cell(cellSize.x * selected + position.x, cellSize.y * selected + position.y, cellSize.x, cellSize.y);
   cell.lowerR += cell.upperL;
   switch (dir)
   {
      case 2:
      case 3:
         if (cell.upperL.y >= view.upperL.y && cell.lowerR.y <= view.lowerR.y)
            return;
         break;
      case 0:
      case 1:
         if (cell.upperL.x >= view.upperL.x && cell.lowerR.x <= view.lowerR.y)
            return;
         break;
   }
   switch (dir)
   {
      case 2:
         if (cell.upperL.y < view.upperL.y)
            position.y += view.upperL.y - cell.upperL.y;
         break;
      case 3:
         if (cell.lowerR.y > view.lowerR.y)
            position.y += view.lowerR.y - cell.lowerR.y;
         break;
      case 0:
         if (cell.upperL.x < view.upperL.x)
            position.x += view.upperL.x - cell.upperL.x;
         break;
      case 1:
         if (cell.lowerR.x > view.lowerR.x)
            position.x += view.lowerR.x - cell.lowerR.x;
         break;
   }
   resize(position, extent);
}

// 0x4e7434 (GUESS 0.2): after the selection or the contents changed, scrolls the list so the selected cell lies inside the parent
void GuiCellList::scrollToSelected()
{
   setUpdate();
   if (numCells)
   {
      RectI view(0, 0, parent->extent.x - 1, parent->extent.y);
      RectI cell(cellSize.x * selected + position.x, cellSize.y * selected + position.y, cellSize.x, cellSize.y);
      cell.lowerR += cell.upperL;
      if (horizontal == 0)
      {
         if (cell.upperL.y >= view.upperL.y && cell.lowerR.y <= view.lowerR.y)
            return;
      }
      else if (cell.upperL.x >= view.upperL.x && cell.lowerR.x <= view.lowerR.x)
         return;
      if (horizontal == 0)
      {
         if (cell.upperL.y < view.upperL.y)
            position.y += view.upperL.y - cell.upperL.y;
         if (cell.lowerR.y > view.lowerR.y)
            position.y += view.lowerR.y - cell.lowerR.y;
      }
      else
      {
         if (cell.upperL.x < view.upperL.x)
            position.x += view.upperL.x - cell.upperL.x;
         if (cell.lowerR.x > view.lowerR.x)
            position.x += view.lowerR.x - cell.lowerR.x;
      }
      resize(position, extent);
   }
}

// 0x4e757c: the cell under a point of the list (local coordinates), -1 outside
Int32 GuiCellList::cellAt(const Point2I &pt)
{
   int cell;
   if (horizontal == 1)
      cell = pt.x / cellSize.x;
   else
      cell = pt.y / cellSize.y;
   if (cell < 0 || cell >= numCells)
      return -1;
   return cell;
}

};
