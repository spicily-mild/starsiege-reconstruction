// Reconstruction (partial file z1q of the HudMapView file, Starsiege-only; retail 1.000 0x50fec0-0x50ff94: two icon-list collectors, GUESS 0.2). 152nd run we_hudbase. Free functions with the control first (register convention), as simGuiHudBase_z1.cpp: hudBase_p.h declares no such members (REQUEST). Icon test: Icon::visible (+0x20) != 0.
#include "hudBase_p.h"

namespace SimGui
{

void collectIcons(HudMapView *map, Vector<HudMapIcon> &out);     // 0x50fec0 (GUESS 0.2)
void collectIconPtrs(HudMapView *map, Vector<HudMapIcon *> &out);   // 0x50ff34 (GUESS 0.2)

void collectIcons(HudMapView *map, Vector<HudMapIcon> &out)
{
   out.clear();
   for (int i = 0; i < map->icons.size(); i++)
   {
      if (map->icons[i].visible)
         out.push_back(map->icons[i]);
   }
}

void collectIconPtrs(HudMapView *map, Vector<HudMapIcon *> &out)
{
   out.clear();
   for (int i = 0; i < map->icons.size(); i++)
   {
      if (map->icons[i].visible)
         out.push_back(&map->icons[i]);
   }
}

}
