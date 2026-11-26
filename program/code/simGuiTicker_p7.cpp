// Reconstruction (partial file of simGuiTicker_p1.cpp; ticker run 2026-11-26). Retail 1.000 0x4dfbc8-0x4dfc38 (onRender slot 30). Functions cut from the draft simGuiTicker_p1.cpp (evidence, bounds and names there and in tickerCtrl_p.h; all names GUESSES).
#include "tickerCtrl_p.h"
#include "inspect.h"

namespace SimGui
{

// 0x4dfbc8 (slot 30)
void GuiTitleWin::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   switch (style)
   {
      case 0:
      case 1:
      case 2:
      case 3:
         renderLarge(sfc, offset);
         break;
      default:
         renderSmall(sfc, offset);
         break;
   }
   renderChildControls(sfc, offset, updateRect);
}

};
