// Reconstruction (retail 1.000), Starsiege-only: part p2 of simGuiCombo.cpp, retail 0x4dc2a0-0x4dc487 (GuiComboPopUp::setDim, getDim, setPos, onPreRender).
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dc2a0: the Tribes setDim with the list's row height, and the height cut to whole rows
void GuiComboPopUp::setDim(Int32 w, Int32 hMin, Int32 hMax)
{
   if (sc && ac)
   {
      Int32 rows = hMax / ac->scroll_Line_V();
      if (rows != 0)
         hMax = ac->scroll_Line_V() * rows + 2;
      sc->extent.set(w, hMax);
      dim.set(w, hMax);
      sc->onWake();

      RectI viewRect(0, 0, sc->getScrollContentCtrl()->extent.x - 1, sc->getScrollContentCtrl()->extent.y - 1);
      Int32 borderLen = hMax - viewRect.len_y() + 1;
      Int32 maxTlLen = ac->scroll_Line_V() * ac->getNumEntries() + borderLen;
      if (maxTlLen < hMin)
         maxTlLen = hMin;
      if (maxTlLen < hMax)
      {
         sc->extent.y = maxTlLen;
         sc->onWake();
         dim.y = maxTlLen;
      }
      ac->extent.x = viewRect.len_x();
   }
}

// 0x4dc3dc
void GuiComboPopUp::getDim(Point2I &p)
{
   p = dim;
}

// 0x4dc3f0 (twin ComboPopUp_g::setPos, job03, SAME-SHAPE)
void GuiComboPopUp::setPos(Int32 x, Int32 y)
{
   if (sc)
      sc->position.set(x, y);
   setUpdate();
}

// 0x4dc410 (slot 43; twin ComboPopUp_g::onPreRender, job03)
void GuiComboPopUp::onPreRender()
{
   if (sc)
   {
      Point2I pos = sc->position;
      pos.x -= 3;
      pos.y -= 3;
      Point2I ext = sc->extent;
      ext.x += 6;
      ext.y += 6;
      setUpdateRegion(pos, ext);
   }
}

};
