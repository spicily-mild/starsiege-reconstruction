// Reconstruction (retail 1.000), Starsiege-only: part p8 of simGuiCombo.cpp, retail 0x4dca3c-0x4dcae3 (GuiComboBox constructor).
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dca3c
GuiComboBox::GuiComboBox()
{
   onSelectedCursorTag = 0x224d6;
   frameTag = 0x29817;
   active = true;
   popUpActive = false;
   activeLineColor = 0xec;
   hotLineColor = 0xee;
   idleLineColor = 0xf2;
   activeFillColor = 0xf0;
   idleFillColor = 0xf4;
   fontNameTag = 0x251df;
   fontNameTagHL = 0x251de;
   textVPosDelta = 0;
   popUpCtrl = 0;
}

};
