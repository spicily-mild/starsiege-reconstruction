// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiCellList, the base class of the list controls of equal-sized cells (retail
// 0x4e7134-0x4e7918). Layout and names: guiCellList_p.h (all names GUESSES, 0.3-0.4; sources.py found no relative in Tribes or the forks).
// Bounds (evidence): the file starts at the GuiCellList constructor 0x4e7134 (100 B; it calls the SimpleText constructor 0x5c0924 and stores
// vtable 0x6d84e8 and Responder vtable 0x6d8604); 0x4e70e4-0x4e712c before it are the Responder thunks that end the previous GUI file. It ends with
// the ten 8-byte Responder thunks 0x4e78d0-0x4e7918 (the GUI file-end marker; the 10 overrides: becomeFirstResponder, loseFirstResponder,
// onKeyDown, onKeyRepeat, onKeyUp, onMouseDragged, onMouseLeave, onMouseMove, onMouseUp, onMouseDown). 0x4e7920 (a constructor calling 0x4e7134,
// vtable 0x6d8654) is GuiBmpList's, the next file (guiBmpList.cpp).
// Data: no literals; the vtable 0x6d84e8 and the Responder vtable 0x6d8604.
// Parts in the relink (tools/swaps.txt lines in the report): guiCellList_p1.cpp 0x4e7198-0x4e75b3, _p2.cpp 0x4e76a0 (onRenderCell), _p3.cpp 0x4e77a0-0x4e78cf. They replace the twin
// files ArrayCtrl_g_4e71fc.cpp (onKeyRepeat) and SimSoundSource_g_4e77a0.cpp (inspectWrite). Not in a part: the constructor (needs the whole class: onRender 0x4e75b4 is DIFF,
// retail keeps `last` on the stack and updateRect in ecx, ours caches cellSize.x in edi) and write / read 0x4e7718 / 0x4e775c (the twin GuiCompList_4e99d8 calls them GuiContainer::write/read).
#include "guiCellList_p.h"
#include <dinput.h>

namespace SimGui
{

// 0x4e7134
GuiCellList::GuiCellList()
{
   active = true;
   selected = -1;
   horizontal = 0;
   extent.set(200, 200);
   cellSize.set(40, 40);
   numCells = 0;
}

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

// 0x4e75b4 (slot 30): draws the cells that touch the update rectangle
void GuiCellList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (numCells)
   {
      int first, last;
      if (horizontal == 1)
      {
         first = (updateRect.fMin.x - offset.x) / cellSize.x;
         last = (updateRect.fMax.x - offset.x) / cellSize.x + 1;
      }
      else
      {
         first = (updateRect.fMin.y - offset.y) / cellSize.y;
         last = (updateRect.fMax.y - offset.y) / cellSize.y + 1;
      }
      if (first < 0)
         first = 0;
      if (last >= numCells)
         last = numCells - 1;
      if (first <= last)
      {
         for (; first <= last; first++)
         {
            Point2I at = offset;
            if (horizontal == 1)
               at.x += cellSize.x * first;
            else
               at.y += cellSize.y * first;
            onRenderCell(sfc, first, at);
         }
      }
   }
}

// 0x4e76a0 (slot 67): the plain cell, a filled rectangle (0xfe selected, 0xfd the others)
void GuiCellList::onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset)
{
   RectI rect(offset.x, offset.y, offset.x + cellSize.x, offset.y + cellSize.y);
   if (index == selected)
      sfc->drawRect2d_f(&rect, 0xfe);
   else
      sfc->drawRect2d_f(&rect, 0xfd);
}

// 0x4e7718 (slot 1)
Persistent::Base::Error GuiCellList::write( StreamIO &sio, int version, int user )
{
   sio.write(horizontal);
   return Parent::write(sio, version, user);
}

// 0x4e775c (slot 0)
Persistent::Base::Error GuiCellList::read( StreamIO &sio, int version, int user )
{
   Int32 value;
   sio.read(&value);
   horizontal = value;
   return Parent::read(sio, version, user);
}

// 0x4e77a0 (slot 12; a twin file, SimSoundSource_g_4e77a0.cpp, holds it in the relink)
void GuiCellList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8fd, horizontal);
   insp->write(0x10c8fd, numCells);
}

// 0x4e7808 (slot 11)
void GuiCellList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8fd, horizontal);
   insp->read(0x10c8fd, numCells);
   setNumCells(numCells);
}

};
