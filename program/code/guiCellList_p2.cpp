// Reconstruction (retail 1.000), Starsiege-only: part p2 of guiCellList.cpp, retail 0x4e76a0-0x4e7717 (GuiCellList::onRenderCell; no data). Leaves out the
// constructor 0x4e7134, onRender 0x4e75b4 (guiCellList.cpp) and write / read 0x4e7718 / 0x4e775c: the twin file GuiCompList_4e99d8.cpp (the vehicle lab
// run) calls them as GuiContainer::write / read, so swapping them under their GuiCellList names fails the relink (UNRESOLVED-AFTER-SWAP). Names are GUESSES (guiCellList_p.h).
#include "guiCellList_p.h"

namespace SimGui
{

// 0x4e76a0 (slot 67): the plain cell, a filled rectangle (0xfe selected, 0xfd the others)
void GuiCellList::onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset)
{
   RectI rect(offset.x, offset.y, offset.x + cellSize.x, offset.y + cellSize.y);
   if (index == selected)
      sfc->drawRect2d_f(&rect, 0xfe);
   else
      sfc->drawRect2d_f(&rect, 0xfd);
}

};
