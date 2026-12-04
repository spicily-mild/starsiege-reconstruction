// Reconstruction (partial file uh1 of the HudMapView file, Starsiege-only; retail 1.000 0x50dce8-0x50e0c8: hover update, GUESS 0.2; 160th run wg_hudbase_a).
// The control's icon under the point (hoverIcon 0x248): the last icon within 2 pixels wins at once; otherwise within 10 pixels the icon's bitmap
// (first of the bitmap array chosen by the flag bits, as drawIconPlain 0x50d6b8; later tests override) is hit-tested with maskAt; else the label boxes.
#include <g_barray.h>
#include <stdlib.h>
#include "code/hudHover_p.h"

namespace SimGui
{

// 0x50dce8 (GUESS 0.2)
void HudMapView::updateHover(bool flag, Point2I local)
{
   if (!flag && lastHover == local)
      return;
   lastHover = local;
   hoverIcon = 0;
   int i = icons.size();
   if (i != 0)
   {
   while (true)
   {
      i--;
      if (i < 0)
         break;
      GFXBitmap *bmp = 0;
      if (icons[i].flags & 0x1000)
         continue;
      Point2I d = Point2I(local.x - icons[i].screen.x, local.y - icons[i].screen.y);
      if (abs(d.x) > 10 || abs(d.y) > 10)
         continue;
      if (abs(d.x) < 3 && abs(d.y) < 3)
      {
         hoverIcon = &icons[i];
         break;
      }
      if (icons[i].flags & 0x8000)
         bmp = iconBma[1]->getBitmap(0);
      if (icons[i].flags & 0x200000)
         bmp = iconBma[2]->getBitmap(0);
      if (icons[i].flags & 0x2000000)
         bmp = iconBma[4]->getBitmap(0);
      if (icons[i].flags & 0x800000)
         bmp = iconBma[3]->getBitmap(0);
      if (icons[i].flags & 0x80000)
         bmp = iconBma[0]->getBitmap(0);
      if (icons[i].flag48)
         bmp = iconBma[5]->getBitmap(0);
      if (bmp && maskAt((HudMapMask *)bmp, icons[i].pad5c, d.x + (bmp->width >> 1), d.y + (bmp->height >> 1)))
      {
         hoverIcon = &icons[i];
         break;
      }
   }
   if (!hoverIcon)
   {
      for (int j = 0; j < iconPtrs.size(); j++)
      {
         HudMapIcon *p = iconPtrs[j];
         HudMapIcon *q = iconPtrs[j];
         if (p->labelX <= local.x && local.x <= q->labelX + p->labelW && p->labelY <= local.y && local.y <= q->labelY + p->labelH)
         {
            hoverIcon = iconPtrs[j];
            break;
         }
      }
   }
   setUpdate();
   }
}

}
