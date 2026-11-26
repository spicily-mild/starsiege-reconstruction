// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList, part p1 of simGuiTextEdit.cpp: retail 0x4e2d84-0x4e2e1f (vfunc_68,
// onAdd, onMouseDown; createEntry 0x4e2cac is in the swapped twin GuiTextList_4e2c90.cpp; moveSelection 0x4e2e20 follows in simGuiTextEdit_x1.cpp, not exact). Bounds of the whole 1999 file: see simGuiTextEdit.cpp (decided in the report
// recon/notes/reports/textedit_2026-11-26.md): the TextEdit family (GuiTextEdit, GuiActiveTextEdit, ...) 0x4e270c-0x4e2c8f, then the
// GuiTextList code, ending with the GuiTextList constructor / Vector<Entry> members / thunks. Names are GUESSES (0.3) unless the header says.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e2d84 (slot 66)
void GuiTextList::vfunc_68(Entry &entry)
{
   if (entry.text)
      delete [] entry.text;
}

// 0x4e2d94 (slot 13)
bool GuiTextList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   hBmpSelected = SimResource::loadByTag(manager, 0x27110, true);
   hBmpSelected->attribute |= BMA_TRANSPARENT;
   return true;
}

// 0x4e2de8 (slot 54)
void GuiTextList::onMouseDown(const Event &event)
{
   Point2I pt = globalToLocalCoord(event.ptMouse);
   setSelected(pt.y / cellHeight);
   Parent::onMouseDown(event);
}

};
