// Reconstruction (retail 1.000), Starsiege-only: part p3 of simGuiButton.cpp, retail 0x4d74c8-0x4d7540 (setKeyFont, setKeyFontDis, setKeyTextTag; no data. setLabelText 0x4d7458 and setKeyText 0x4d7540 are left to the delinked code: their "bad tag" literals 0x6d5f7f-0x6d5f8e end mid-dword in front of the "mount_size.pba" literal of the DIFF function renderDefault).
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d74c8, 0x4d74fc (GUESS 0.3)
void GuiButton::setKeyFont(Int32 tag)
{
   keyFont = tag;
   hKeyFont = SimResource::loadByTag(manager, keyFont, true);
}

void GuiButton::setKeyFontDis(Int32 tag)
{
   keyFontDis = tag;
   hKeyFontHL = SimResource::loadByTag(manager, keyFontDis, true);
}

// 0x4d7530 (GUESS 0.3)
void GuiButton::setKeyTextTag(Int32 tag)
{
   keyTextTag = tag;
   setKeyText(0);
}

};
