// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList, part p5 of simGuiTextEdit.cpp: retail 0x4e39a8-0x4e3a63 (getEntryText,
// removeEntry). 0x4e3a64-0x4e3b4b are the Vector<GuiTextList::Entry> instance (destructor, constructor, resize) and 0x4e3b4c-0x4e3b94 the
// Responder thunks: they go with the constructor 0x4e349c (C30). Names are GUESSES (0.3).
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e39a8
const char *GuiTextList::getEntryText(int index)
{
   if (index >= 0)
   {
      if (index < textList.size())
         return textList[index].text;
   }
   return NULL;
}

// 0x4e39c8
void GuiTextList::removeEntry(int index)
{
   if (index >= 0 && index < textList.size())
   {
      Entry entry = textList[index];
      vfunc_68(entry);
      textList.erase(index);
      setSelected(-1);
      updateSize();
   }
}

};
