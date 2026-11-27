// Reconstruction (retail 1.000), Starsiege-only: part p5 of simGuiButton.cpp, retail 0x4d87d0-0x4d8878 (getTextWidth; no data).
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d87d0 (GUESS 0.3): the width the button wants: the text plus a check box (styles 4 and 8)
Int32 GuiButton::getTextWidth()
{
   switch (style)
   {
      case 4:
      case 8:
      {
         GFXBitmap *bm = frames->getBitmap(19);
         if (bm)
         {
            if (bool(hFont) && text != 0)
               return hFont->getStrWidth(text) + bm->width + 15;
         }
      }
   }
   return extent.x;
}

};
