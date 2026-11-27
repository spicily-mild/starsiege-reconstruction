// Reconstruction (retail 1.000), Starsiege-only: part p2 of simGuiButton.cpp, retail 0x4d72d0-0x4d7458 (setBitmapTag, getBitmapName, the three label font setters, setLabelTextTag; no data).
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d72d0 (GUESS 0.3): as setBitmap, by tag
void GuiButton::setBitmapTag(Int32 tag, Int32 w, Int32 h)
{
   bmpTag = tag;
   bitmap = SimResource::loadByTag(manager, tag, true);
   if (bool(bitmap) && w > 0 && h > 0)
   {
      extent.x = w + 3;
      extent.y = h + 3;
      bmpSize.set(w, h);
   }
   setUpdate();
}

// 0x4d7370 (GUESS 0.3): the file name of the picture (ResourceObject +0x28)
const char *GuiButton::getBitmapName()
{
   if (bool(bitmap))
      return bitmap.getFileName();
   return 0;
}

// 0x4d73ac, 0x4d73e0, 0x4d7414 (twin recon/twins/int/code/GuiButton_4d73ac.cpp, same shape)
void GuiButton::setLabelFont(Int32 tag)
{
   labelFont = tag;
   hLabelFont = SimResource::loadByTag(manager, labelFont, true);
}

void GuiButton::setLabelFontHL(Int32 tag)
{
   labelFontHL = tag;
   hLabelFontHL = SimResource::loadByTag(manager, labelFontHL, true);
}

void GuiButton::setLabelFontDis(Int32 tag)
{
   labelFontDis = tag;
   hLabelFontDis = SimResource::loadByTag(manager, labelFontDis, true);
}

// 0x4d7448 (GUESS 0.3)
void GuiButton::setLabelTextTag(Int32 tag)
{
   labelTextTag = tag;
   setLabelText(0);
}

};
