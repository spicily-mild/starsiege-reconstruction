// Draft of drawIconBitmap 0x50d9b8 (GUESS 0.1): an icon pinned to the map edge (int50 = edge code: 1 left, 2 right, 4 top, 8 bottom, sums = corners): position it and take the arrow bitmaps.
#include "hudBase_w14_p.h"
#include <g_barray.h>

namespace SimGui
{

void drawIconBitmap(HudMapView *map, HudMapIcon *icon);   // 0x50d9b8 (GUESS 0.1)

void drawIconBitmap(HudMapView *map, HudMapIcon *icon)
{
   int base = 0;
   switch (icon->kind)
   {
      case 1: base += 0; break;
      case 2: base += 6; break;
      case 4: base += 0xc; break;
      case 8: base += 0x12; break;
      case 0: base += 0x18; break;
   }
   int halfW = map->arrowBma->getBitmap(0)->width >> 1;
   int halfH = map->arrowBma->getBitmap(0)->height >> 1;
   switch (icon->int50)
   {
      case 1:
         icon->pad5c = 1;
         base += 2;
         icon->screen.x = halfW;
         break;
      case 2:
         base += 2;
         icon->screen.x = map->extent.x - halfW - 1;
         break;
      case 4:
         base += 0;
         icon->screen.y = halfH;
         break;
      case 8:
         icon->pad5c = 2;
         base += 0;
         icon->screen.y = map->extent.y - halfH - 1;
         break;
      case 5:
         icon->pad5c = 1;
         base += 1;
         icon->screen.set(halfW, halfH);
         break;
      case 9:
         icon->pad5c = 3;
         base += 1;
         icon->screen.set(halfW, map->extent.y - halfH - 1);
         break;
      case 6:
         base += 1;
         icon->screen.set(map->extent.x - halfW - 1, halfH);
         break;
      case 10:
         icon->pad5c = 2;
         base += 1;
         icon->screen.set(map->extent.x - halfW - 1, map->extent.y - halfH - 1);
         break;
   }
   icon->bmp54 = map->arrowBma->getBitmap(base);
   icon->bmp58 = map->arrowBma->getBitmap(base + 3);
}

}
