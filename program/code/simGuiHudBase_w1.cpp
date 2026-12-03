// Reconstruction (partial file w1 of the HudMapView file, Starsiege-only; retail 1.000 0x50f804-0x50f894: placeLabels, labelOverlapAll; map icon label placement, all names GUESSES 0.2).
// HudMapView has no declaration of these members in include/hudBase_p.h (shared header, not edited): they are written as functions that take the
// control as first argument (register convention: this in eax is the same). REQUEST to the lead: declare them as HudMapView members.
#include "hudBase_p.h"

namespace SimGui
{

float labelOverlapOf(HudMapView *map, HudMapIcon *icon);                       // 0x50f894 (GUESS 0.2: places the label of one icon, returns its overlap)
float labelOverlapAll(HudMapView *map);                                         // 0x50f848 (GUESS 0.2: the worst overlap of all icons)
void labelPlace(HudMapView *map, HudMapIcon *icon, int dir, Point2I *out);      // 0x50fcdc (GUESS 0.2: label position for one of 8 directions)
float labelRectOverlap(HudMapView *map, RectI *rect, HudMapIcon *skip);         // 0x50fa54 (GUESS 0.2)


// 0x50f804 (GUESS 0.2): re-place every label until the worst overlap stops changing (at most 5 passes)
void placeLabels(HudMapView *map)
{
   if (map->iconPtrs.size())
   {
      float last = 1.1f;
      for (int i = 0; i < 5; i++)
      {
         float now = labelOverlapAll(map);
         if (now == last)
            break;
         last = now;
      }
   }
}


// 0x50f848
float labelOverlapAll(HudMapView *map)
{
   float worst = 0.0f;
   for (int i = 0; i < map->iconPtrs.size(); i++)
   {
      float o = labelOverlapOf(map, map->iconPtrs[i]);
      if (o > worst)
         worst = o;
   }
   return worst;
}

}
