// Reconstruction (retail 1.000), Starsiege-only: part p7 of simGuiCombo.cpp, retail 0x4dc22c-0x4dc29f (GuiComboPopUp constructor).
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dc22c
GuiComboPopUp::GuiComboPopUp(GuiComboBox *_parentCb)
{
   parentCb = _parentCb;
   ac = NULL;
   sc = NULL;
   dropsDown = 1;
   pbaTag = 0x29811;
   bitmapTag = 0x27132;
   fillColor = 0xf0;
   lineColor = 0xef;
}

};
