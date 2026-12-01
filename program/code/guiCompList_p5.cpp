// Reconstruction (retail 1.000), Starsiege-only: part p5 of guiCompList.cpp, retail 0x4e9350-0x4e9373 (getSelectedId); no data. Bounds and evidence: guiCompList.cpp's first comment.
// Names are GUESSES (guiCompList_p.h).
#include "guiCompList_p.h"

namespace SimGui
{

// 0x4e9350 (GUESS 0.3)
int GuiCompList::getSelectedId()
{
   if (selected < 0 || selected >= components.size())
      return 0;
   return components[selected]->id;
}

};
