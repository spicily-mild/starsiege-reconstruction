// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList, draft x2 of simGuiTextEdit.cpp: onRender retail 0x4e3044 (DIFF, not in a part). Bounds and evidence: simGuiTextEdit.cpp / the report. Names are GUESSES (0.3) unless guiTextEdit_p.h says.
// onRender is the base of GuiIRCListBox::onRender (guiIRCListBox.cpp 0x4c4b74), which draws the same rows plus icon columns.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e3044 (slot 30)
void GuiTextList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (textList.size() != 0)
   {
      int topEdge = updateRect.fMin.y - offset.y;
      int bottomEdge = updateRect.fMax.y - offset.y;
      int firstRow = topEdge / cellHeight;
      int lastRow = bottomEdge / cellHeight;
      if (firstRow >= textList.size())
         firstRow = textList.size() - 1;
      if (lastRow >= textList.size())
         lastRow = textList.size() - 1;

      Point2I cur(offset.x, offset.y);
      cur.y += firstRow * cellHeight;
      Point2I pt, lineB;

      for (int row = firstRow; row <= lastRow; row ++)
      {
         if (row == selectedRow)
         {
            pt.x = cur.x + 4;
            pt.y = (cellHeight - hBmpSelected->height >> 1) + cur.y;
            sfc->drawBitmap2d(hBmpSelected, &pt);
         }

         pt.x = cur.x + 13;
         pt.y = cur.y + textVPosDelta + 4;
         Resource<GFXFont> *fontRes;
         if (row == selectedRow && this == root->getFirstResponder())
            fontRes = &hFontHL;
         else
            fontRes = &hFont;
         GFXFont *font = *fontRes;
         if (bool(hFontHL) && textList[row].text)
            sfc->drawText_p(font, &pt, textList[row].text);

         cur.y += cellHeight;
         pt.x = cur.x;
         lineB.y = cur.y - 1;
         lineB.x = updateRect.fMax.x - 1;
         if (lineB.y < updateRect.fMax.y)
         {
            pt.y = lineB.y;
            sfc->drawLine2d(&pt, &lineB, 0xf0);
         }
      }
   }
}

};
