// Reconstruction (retail 1.000), Starsiege-only: part p3 of guiCompList.cpp, retail 0x4e85b8-0x4e85ef (selectId); no data. Bounds and evidence: guiCompList.cpp's first comment.
// Names are GUESSES (guiCompList_p.h).
#include "guiCompList_p.h"

namespace SimGui
{

// 0x4e85b8: selects the cell of an id (-1: none)
void GuiCompList::selectId(int id)
{
   int i;
   for (i = 0; i < components.size(); i++)
      if (id == components[i]->id)
      {
         setSelected(i);
         return;
      }
   setSelected(-1);
}

};
