// Reconstruction (partial file of simGuiTicker_p1.cpp; ticker run 2026-11-26). Retail 1.000 0x4e01d8-0x4e0248 (setStyle). Functions cut from the draft simGuiTicker_p1.cpp (evidence, bounds and names there and in tickerCtrl_p.h; all names GUESSES).
#include "tickerCtrl_p.h"
#include "inspect.h"

namespace SimGui
{

// 0x4e01d8
void GuiTitleWin::setStyle(Int32 s)
{
   Int32 v = s;
   style = v;
   switch (v)
   {
      case 0:
      case 2:
      case 4:
      case 6:
         barColor = 0xf7;
         break;
      default:
         barColor = 0xf9;
         break;
   }
   switch (style)
   {
      case 2:
      case 3:
         setFont(0x24e02);
         textVPosDelta = -4;
         showCaps = true;
         return;
   }
   showCaps = false;
}

};
