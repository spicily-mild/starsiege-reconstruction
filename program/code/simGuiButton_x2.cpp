// Reconstruction (retail 1.000), Starsiege-only: part x2 of simGuiButton.cpp, retail 0x4d8878-0x4d8db0 (setStyle; jump table data after the code).
// Bounds of the whole 1999 file, layout evidence and names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
// Compiler note: the switch variable must be a local copy (Int32 st = newStyle; style = st; switch (st)): retail copies edx to eax first and
// has one more stack slot; "switch (style = newStyle)" and "style = newStyle; switch (newStyle)" gave 94.5% / 91.7% (try_func.py).
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d8878 (GUESS 0.3): the look of the button: size, fonts and (for some) the bitmaps
void GuiButton::setStyle(Int32 newStyle)
{
   Int32 st = newStyle;
   style = st;
   switch (st)
   {
      case 8:
         textVPosDelta = -5;
         extent.y = frames->getBitmap(20)->height + 2;
         setFont(0x251df);
         setFontHL(0x251df);
         setFontDisabled(0x251e2);
         break;
      case 4:
         extent.y = frames->getBitmap(20)->height;
         setFont(0x24e15);
         setFontHL(0x24e15);
         setFontDisabled(0x24e18);
         break;
      case 3:
         extent.y = frames->getBitmap(12)->height;
         textVPosDelta = -3;
         setFont(0x24e15);
         setFontHL(0x24e14);
         setFontDisabled(0x24e18);
         labelVDelta = -5;
         setLabelFont(0x251df);
         setLabelFontHL(0x251de);
         setLabelFontDis(0x251e2);
         break;
      case 2:
         extent.y = frames->getBitmap(0)->height;
         textVPosDelta = -3;
         setFont(0x24e01);
         setFontHL(0x24e00);
         setFontDisabled(0x24e04);
         break;
      case 0:
         extent.y = frames->getBitmap(4)->height;
         textVPosDelta = -3;
         setFont(0x24e1f);
         setFontHL(0x24e1e);
         setFontDisabled(0x24e22);
         break;
      case 5:
         extent.x = frames->getBitmap(29)->width;
         extent.y = frames->getBitmap(29)->height;
         break;
      case 6:
         setPbaTag(pbaTag);
         if (bool(pba))
         {
            extent.x = pba->getBitmap(1)->width;
            extent.y = pba->getBitmap(1)->height;
         }
         break;
      case 7:
      {
         setBitmapTag(bmpTag, 0, 0);
         setPbaTag(0x29827);
         for (int i = 0; i < pba->getCount(); i++)
            pba->getBitmap(i)->attribute |= 1;
         if (bool(bitmap))
            bmpSize.set(extent.x - 3, extent.y - 3);
         break;
      }
      default:
         extent.y = frames->getBitmap(8)->height;
         textVPosDelta = -3;
         setFont(0x24e3d);
         setFontHL(0x24e3c);
         setFontDisabled(0x24e40);
         break;
   }
}

}
