// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList, part p6 of simGuiTextEdit.cpp: retail 0x4e321c-0x4e327f (onWake, clear). Bounds and evidence: simGuiTextEdit.cpp / the report. Names are GUESSES (0.3) unless guiTextEdit_p.h says.
// onRender is the base of GuiIRCListBox::onRender (guiIRCListBox.cpp 0x4c4b74), which draws the same rows plus icon columns.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e321c (slot 44)
void GuiTextList::onWake()
{
   if (bool(hFont))
   {
      cellHeight = hFont->getHeight() + 8;
      updateSize();
   }
}

// 0x4e3260
void GuiTextList::clear()
{
   while (textList.size() != 0)
      removeLast();
   updateSize();
}

};
