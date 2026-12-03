// Reconstruction (partial file w2 of the HudMapView file, Starsiege-only; retail 1.000 0x50fa54-0x50fb7c: labelRectOverlap; map icon label placement, all names GUESSES 0.2).
// HudMapView has no declaration of these members in include/hudBase_p.h (shared header, not edited): they are written as functions that take the
// control as first argument (register convention: this in eax is the same). REQUEST to the lead: declare them as HudMapView members.
#include "hudBase_p.h"
#include <r_clip.h>

namespace SimGui
{


// The label position and size of an icon are Point2I members in retail (pairs copied as a unit); hudBase_p.h declares ints. REQUEST: HudMapIcon
// { Point2I labelPos; /*+0x2c*/ Point2I labelSize; /*+0x34*/ }. Until then these views stand in (same offsets).
static inline Point2I &labelPosOf(HudMapIcon *i) { return *(Point2I *)&i->labelX; }
static inline Point2I &labelSizeOf(HudMapIcon *i) { return *(Point2I *)&i->labelW; }

// 0x50fa54
float labelRectOverlap(HudMapView *map, RectI *rect, HudMapIcon *skip)
{
   float worst = 0.0f;
   for (int i = 0; i < map->iconPtrs.size(); i++)
   {
      if (map->iconPtrs[i] == skip)
         continue;
      RectI other;
      other.upperL = labelPosOf(map->iconPtrs[i]);
      other.lowerR = labelPosOf(map->iconPtrs[i]);
      other.lowerR += labelSizeOf(map->iconPtrs[i]);
      RectI c = *rect;
      if (rectClip(&c, &other))
      {
         float a = (float)((c.lowerR.x - c.upperL.x) * (c.lowerR.y - c.upperL.y)) /
                   (float)((rect->lowerR.x - rect->upperL.x) * (rect->lowerR.y - rect->upperL.y));
         if (a > worst)
            worst = a;
      }
   }
   if (worst > 1.0f)
      worst = 1.0f;
   return worst;
}

}
