// Reconstruction (partial file x2 of the HudMapView file, Starsiege-only; retail 1.000 0x50e2a4-0x50e35c: HudMapView::centerMap, GUESS 0.2).
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50e2a4 (GUESS 0.2): put the map centre in the middle of the parent
void HudMapView::centerMap()
{
   Point2F c = mapCenter;
   Point2I o((int)(c.x * pixelsPerUnit), (int)(c.y * pixelsPerUnit));
   Point2I t = o + position;
   Point2I d = t - position;
   Point2I h = parent->extent / 2;
   position = h - d;
}

}
