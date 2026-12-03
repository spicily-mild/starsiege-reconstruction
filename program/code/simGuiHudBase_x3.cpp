// Reconstruction (draft x3, HudMapView, retail 1.000 0x50e154 zoomStep and 0x50e35c centerInParent; names GUESS). Uses a local copy of hudMapZoom_p.h with the members added.
#include "code/hudMapZoom_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

extern float mapZoomTable[8];   // 0x6dd7c0: 0.3, 0.44, 0.66, 1, 1.5, 2.25, 3.375, 5

// 0x50e154 (GUESS 0.3): one step of the map zoom (in = true: closer), 8 levels, eases pixelsPerUnit towards the table value
void HudMapView::zoomStep(bool in)
{
   if (in)
   {
      if (zoom >= 7)
         return;
      zoom++;
      if (zoom >= 8)
         zoom = 7;
   }
   else
   {
      if (zoom == 0)
         return;
      zoom--;
      if (zoom < 0)
         zoom = 0;
   }
   float214 = mapZoomTable[zoom];
   flag204 = true;
   zoomRate = (float214 - pixelsPerUnit) * 0.25f;
   time208 = manager->getCurrentTime();
   Point2I half = parent->extent / 2;
   Point2I d = half - position;
   mapCenter = Point2F((float)d.x, (float)d.y) / pixelsPerUnit;
}

}
