// Reconstruction (partial file uh2 of the HudMapView file, Starsiege-only; retail 1.000 0x50e41c-0x50e500: project every icon to the screen and place every label; 160th run wg_hudbase_a).
// Free function with the control first (register convention), as simGuiHudBase_w3.cpp; hudBase_p.h declares no such member (REQUEST). GUESS 0.2.
#include "code/hudHover_p.h"

namespace SimGui
{

void labelPlace(HudMapView *map, HudMapIcon *icon, int dir, Point2I *out);      // 0x50fcdc (simGuiHudBase_w4.cpp)
void projectAndPlace(HudMapView *map);                                          // 0x50e41c (GUESS 0.2)

void projectAndPlace(HudMapView *map)
{
   for (int i = 0; i < map->icons.size(); i++)
   {
      Point2F *pp = &map->icons[i].pos;
      Point2F p = *pp;
      Point2I a((int)(p.x * map->pixelsPerUnit), (int)(p.y * map->pixelsPerUnit));
      Point2I b = a;
      map->icons[i].screen = b;
   }
   for (int j = 0; j < map->iconPtrs.size(); j++)
   {
      Point2I q;
      labelPlace(map, map->iconPtrs[j], map->iconPtrs[j]->int28, &q);
      map->iconPtrs[j]->labelX = q.x;
      map->iconPtrs[j]->labelY = q.y;
   }
}

}
