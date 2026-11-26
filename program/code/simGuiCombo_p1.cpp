// Reconstruction (retail 1.000), Starsiege-only: part p1 of simGuiCombo.cpp, retail 0x4dc020-0x4dc08f (GuiComboTextList::onAdd, vfunc_68, setLastEntryData, getSelectedData).
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dc020 (slot 13)
bool GuiComboTextList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   textVPosDelta = -2;
   return true;
}

// 0x4dc040 (slot 66)
void GuiComboTextList::vfunc_68(Entry &entry)
{
   Parent::vfunc_68(entry);
}

// 0x4dc048 (GUESS name)
void GuiComboTextList::setLastEntryData(void *data)
{
   if (getNumEntries() > 0)
   {
      int last = getNumEntries() - 1;
      textList[last].data = data;
   }
}

// 0x4dc074 (GUESS name)
void *GuiComboTextList::getSelectedData()
{
   if (selectedRow > 0)
      return textList[selectedRow].data;
   return 0;
}

};
