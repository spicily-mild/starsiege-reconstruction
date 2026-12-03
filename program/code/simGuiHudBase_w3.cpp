// Reconstruction (partial file w3 (draft, labelOverlapOf 0x50f894 at 93.2% try_func.py, NOT exact) of the HudMapView file, Starsiege-only; retail 1.000 0x50f894-0x50fa54; map icon label placement, all names GUESSES 0.2).
// HudMapView has no declaration of these members in include/hudBase_p.h (shared header, not edited): they are written as functions that take the
// control as first argument (register convention: this in eax is the same). REQUEST to the lead: declare them as HudMapView members.
#include "hudBase_p.h"
#include <r_clip.h>

namespace SimGui
{

float labelOverlapOf(HudMapView *map, HudMapIcon *icon);                       // 0x50f894 (GUESS 0.2: places the label of one icon, returns its overlap)
float labelRectOverlap(HudMapView *map, RectI *rect, HudMapIcon *skip);         // 0x50fa54 (GUESS 0.2)
void labelPlace(HudMapView *map, HudMapIcon *icon, int dir, Point2I *out);      // 0x50fcdc (GUESS 0.2: label position for one of 8 directions)

// 0x6dd7f4 (the eight directions, tried in order when the icon has no direction yet) and 0x6dd814 (a scratch list: the current direction and its two neighbours)
static int allDirs[8] = {0, 1, 2, 3, 4, 5, 6, 7};
static int nearDirs[3];

// The label position and size of an icon are Point2I members in retail (pairs copied as a unit); hudBase_p.h declares ints. REQUEST: HudMapIcon
// { Point2I labelPos; /*+0x2c*/ Point2I labelSize; /*+0x34*/ }. Until then these views stand in (same offsets).
static inline Point2I &labelPosOf(HudMapIcon *i) { return *(Point2I *)&i->labelX; }
static inline Point2I &labelSizeOf(HudMapIcon *i) { return *(Point2I *)&i->labelW; }


// 0x50f894
float labelOverlapOf(HudMapView *map, HudMapIcon *icon)
{
   if (!map->fits(labelPosOf(icon), labelSizeOf(icon)) || icon->int50)
      icon->int24 = 9;
   int *dirs;
   int count;
   if (icon->int24 != 9)
   {
      nearDirs[0] = icon->int24;
      nearDirs[1] = icon->int24 - 1;
      nearDirs[2] = icon->int24 + 1;
      if (nearDirs[1] < 0)
         nearDirs[1] = 7;
      if (nearDirs[2] > 7)
         nearDirs[2] = 0;
      dirs = nearDirs;
      count = 3;
   }
   else
   {
      dirs = allDirs;
      count = 8;
   }
   float best = 1.0f;
   icon->int28 = *dirs;
   for (int i = 0, *d = dirs; i < count; i++, d++)
   {
      Point2I p;
      labelPlace(map, icon, *d, &p);
      if (map->fits(p, labelSizeOf(icon)))
      {
         RectI r;
         r.upperL = p;
         r.lowerR = p;
         r.lowerR += labelSizeOf(icon);
         float o = labelRectOverlap(map, &r, icon);
         if (best > o)
         {
            best = o;
            icon->int28 = *d;
         }
      }
   }
   Point2I q;
   labelPlace(map, icon, icon->int28, &q);
   labelPosOf(icon) = q;
   if (best > 1.0f)
      best = 1.0f;
   return best;
}

}
