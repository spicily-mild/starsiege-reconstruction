// Reconstruction (retail 1.000), Starsiege-only: SimGui::OptionsDelegate, part 3 of optionsDelegate.cpp: retail 0x53a164-0x53a190 (1 function,
// 44 B, no data). Cut out of the whole-file draft optionsDelegate.cpp (bounds and evidence there); the neighbours (loadVideoDevices ..
// saveWindowedDevice, 0x53a190-0x53a30c) do not match yet.
#include "optionsDelegate_p.h"

namespace SimGui
{

// 0x53a164
void OptionsDelegate::on3DCardChanged()
{
   const char *name = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1ff52))->getArrayCtrl()->getSelectedText();
   if (name)
      apply3DCard(name);
}

};
