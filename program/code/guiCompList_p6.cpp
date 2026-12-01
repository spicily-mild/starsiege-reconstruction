// Reconstruction (retail 1.000), Starsiege-only: part p6 of guiCompList.cpp, retail 0x4e9a48-0x4e9b0b (inspectWrite, inspectRead); no data. Bounds and evidence: guiCompList.cpp's first comment.
// Names are GUESSES (guiCompList_p.h).
#include "guiCompList_p.h"

namespace SimGui
{

// 0x4e9a48 (slot 12)
void GuiCompList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8fd, cellSize);
   insp->write(0x10ca3c, lockedStock);
}

// 0x4e9aac (slot 11)
void GuiCompList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8fd, cellSize);
   insp->read(0x10ca3c, lockedStock);
}

};
