// Reconstruction (retail 1.000), Starsiege-only: part p3 of guiCellList.cpp, retail 0x4e77a0-0x4e78cf (GuiCellList::inspectWrite, inspectRead; no data).
// The twin file SimSoundSource_g_4e77a0.cpp (inspectWrite 0x4e77a0) is replaced by this part. Names are GUESSES (guiCellList_p.h).
#include "guiCellList_p.h"

namespace SimGui
{

// 0x4e77a0 (slot 12; a twin file, SimSoundSource_g_4e77a0.cpp, holds it in the relink)
void GuiCellList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8fd, horizontal);
   insp->write(0x10c8fd, numCells);
}

// 0x4e7808 (slot 11)
void GuiCellList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8fd, horizontal);
   insp->read(0x10c8fd, numCells);
   setNumCells(numCells);
}

};
