// Reconstruction (retail 1.000), Starsiege-only: part p1 of simGuiButton.cpp, retail 0x4d7154-0x4d7270 (onAction, onMessage, setBitmap; no data).
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d7154 (slot 52): the check styles toggle; styles 4 and 8 with flag418 behave as radio buttons
void GuiButton::onAction()
{
   checked = !checked;
   if (flag418 && (style == 4 || style == 8))
   {
      checked = true;
      messageSiblings(3);
   }
   Parent::onAction();
}

// 0x4d71a4 (Responder vtable slot 1): message 3 from the siblings clears the radio button
DWORD GuiButton::onMessage(SimObject *sender, DWORD msg)
{
   if (msg == 3 && (style == 4 || style == 8))
   {
      setUpdate();
      checked = false;
      return 0;
   }
   return Parent::onMessage(sender, msg);
}

// 0x4d71d8 (GUESS 0.3): the picture of the button, loaded by file name, and the control size around it
void GuiButton::setBitmap(const char *name, Int32 w, Int32 h)
{
   bitmap = SimResource::loadByName(manager, name, true);
   if (bool(bitmap) && w > 0 && h > 0)
   {
      extent.x = w + 3;
      extent.y = h + 3;
      bmpSize.set(w, h);
   }
   setUpdate();
}

};
