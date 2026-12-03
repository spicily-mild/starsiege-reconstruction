// Reconstruction (retail 1.000), Starsiege-only: part x1 of simGuiButton.cpp, retail 0x4d7270-0x4d72d0 (setBack; no data). Draft in simGuiButton.cpp.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d7270 (GUESS 0.3): the back picture of style 7 and its four margins
void GuiButton::setBack(const char *name, Int32 unused, Int32 top, Int32 left, Int32 bottom, Int32 right)
{
   back = SimResource::loadByName(manager, name, true);
   backLeft = left;
   backTop = top;
   backRight = right;
   backBottom = bottom;
   setUpdate();
}

}
