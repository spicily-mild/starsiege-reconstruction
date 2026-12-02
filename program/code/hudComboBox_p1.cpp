// Reconstruction (retail 1.000), Starsiege-only: part p1 of hudComboBox.cpp, retail 0x5134c0-0x5135a0 (constructors of HudComboPopUp and HudComboBox and
// HudComboBox::createPopUp). Bounds of the whole 1999 file and the evidence: see hudComboBox.cpp and hudComboBox_p.h. Names GUESSES (0.5).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "hudComboBox_p.h"

namespace SimGui
{

// 0x5134c0
HudComboPopUp::HudComboPopUp(GuiComboBox *_parentCb) : GuiComboPopUp(_parentCb)
{
   pbaTag = 0x2983d;
   bitmapTag = 0x27195;
   fillColor = 0xf7;
   lineColor = 0xf6;
}

// 0x513504
HudComboBox::HudComboBox()
{
   frameTag = 0x29857;
   activeLineColor = 0xf6;
   hotLineColor = 0xf5;
   idleLineColor = 0xfb;
   activeFillColor = 0xf7;
   idleFillColor = 0xf7;
   fontNameTag = 0x24a47;
   fontNameTagHL = 0x24a47;
   textVPosDelta = 0;
}

// 0x513578 (slot 66)
GuiComboPopUp *HudComboBox::createPopUp()
{
   return new HudComboPopUp(this);
}


};
