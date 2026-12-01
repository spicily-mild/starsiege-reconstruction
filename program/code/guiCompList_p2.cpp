// Reconstruction (retail 1.000), Starsiege-only: part p2 of guiCompList.cpp, retail 0x4e82b4-0x4e83ab (clearList); no data. Bounds and evidence: guiCompList.cpp's first comment.
// Names are GUESSES (guiCompList_p.h).
#include "guiCompList_p.h"

namespace SimGui
{

// 0x4e82b4: drops every cell record
void GuiCompList::clearList()
{
   for (int i = 0; i < components.size(); i++)
      delete components[i];
   numCells = 0;
   components.clear();
}

};
