// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray / SimGui::GuiActiveList, part p2 of guiActiveList.cpp (the draft with the
// bounds, evidence and notes on the functions that differ): layoutCell, layoutAll: retail 0x4f6684-0x4f677c. Layout and names (all GUESSES): guiActiveList.h.
#include "guiActiveList.h"
#include "simGuiActiveCtrl.h"

#define IDITG_ENUMERATE_LIST    1100029     // the tag of every inspector row here (0x10c8fd)

namespace SimGui
{

// 0x4f6684
void GuiActiveArray::layoutCell(Point2I cell)
{
   if (cells[cell.y][cell.x].obj)
      static_cast<Control *>(cells[cell.y][cell.x].obj)->position.set(cell.x * cellSize.x + gap.x, cell.y * cellSize.y + gap.y);
   for (int row = 255; row >= 0; row--)
      for (int col = numCols - 1; col >= 0; col--)
         if (cells[row][col].obj)
         {
            extent.y = (row + 1) * cellSize.y + gap.y;
            resize(position, extent);
            return;
         }
}

// 0x4f6740
void GuiActiveArray::layoutAll()
{
   for (int row = 0; row < 256; row++)
      for (int col = 0; col < numCols; col++)
         layoutCell(Point2I(col, row));
}

};
