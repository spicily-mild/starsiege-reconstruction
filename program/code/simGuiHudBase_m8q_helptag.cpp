// 152nd we_hudbase: HudMapView::getHelpTag 0x5125d8, functional (REGISTERS-ONLY: retail keeps the random value in ecx and divides by ebx). Name/randomness: (int)manager->getCurrentTime() (retail 0x6adc90 is the float-to-int helper, loaded from manager+0x80). Not swappable.
#include "hudBase_p.h"
#include <stdlib.h>

namespace SimGui
{

// 0x5125d8 (slot 41, GUESS 0.3): the help string tag of what the mouse is over; random tip tags when over nothing
Int32 HudMapView::getHelpTag(float)
{
   if (dragging)
      return 0x1fe6d;
   switch (hitKind())
   {
   case 0:
      if (hoverIcon->int4c == 0)
         return 0x1fe5d;
      return 0x1fe66;
   case 1:
      return 0x1fe65;
   case 2:
      return 0x1fe5f;
   case 3:
      return 0x1fe60;
   case 4:
      return 0x1fe61;
   case 5:
      return 0x1fe62;
   case 6:
      return 0x1fe63;
   default:
      int r = (int)manager->getCurrentTime();
      int q;
      if (flag1cc)
         q = r % 0x1e / 5;
      else
         q = r % 0x19 / 5;
      switch (q)
      {
      case 0:
         return 0x1fe64;
      case 1:
         return 0x1fe6c;
      case 2:
         return 0x1fe6d;
      case 3:
         return 0x1fec6;
      case 4:
         return 0x1fec7;
      default:
         return 0x1fe6b;
      }
   }
}

}
