// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList::moveSelection, retail 0x4e2e20-0x4e2f8f (part p7 of the GuiTextEdit/GuiTextList file;
// bounds in simGuiTextEdit_p0a.cpp). EXACT: the parent's visible box is built with the four-int Box2I constructor (retail loads extent.y then .x,
// decrements both and stores min.x, min.y, max.x, max.y; the Point2I-pair constructor and member-wise forms do not match). Name GUESS (0.3):
// moves the selected row by one (dir 1 = down, else up), fires onAction when `enumerate`, scrolls the list so the row stays visible.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e2e20
void GuiTextList::moveSelection(int dir)
{
   setUpdate();
   if (dir == 1)
   {
      selectedRow++;
      if (getNumEntries() - 1 <= selectedRow)
         selectedRow = getNumEntries() - 1;
   }
   else
   {
      selectedRow--;
      if (selectedRow < -1)
         selectedRow = -1;
      if (selectedRow == -1 && getNumEntries() != 0)
         selectedRow = 0;
   }
   if (enumerate)
      onAction();

   Box2I view(0, 0, parent->extent.x - 1, parent->extent.y - 1);   // the parent's visible box
   int rowTop = selectedRow * cellHeight + position.y;
   int rowBottom = cellHeight + rowTop;
   if (rowTop < view.fMin.y || view.fMax.y < rowBottom)
   {
      Point2I newPos = position;
      if (dir == 1)
      {
         newPos.y -= cellHeight;
         int limit = view.fMax.y - view.fMin.y - (extent.y - 1);
         if (newPos.y < limit)
            newPos.y = limit;
         if (getNumEntries() - 1 == selectedRow)
            newPos.y = limit;
      }
      else
      {
         newPos.y += cellHeight;
         if (0 < newPos.y)
            newPos.y = 0;
         if (selectedRow == 0)
            newPos.y = 0;
      }
      resize(newPos, extent);
   }
}

};
