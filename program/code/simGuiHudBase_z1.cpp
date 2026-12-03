// Reconstruction (partial file z1 of the HudMapView file, Starsiege-only; retail 1.000 0x50fbbc-0x50fc7c: map icon list merge, GUESS 0.2).
// 0x50fbbc (GUESS 0.2): for every icon pointer of the control, find the entries of another icon list with the same id, copy that entry's
// int at +0x28 into the icon's int24/int28 and erase the entry (retail: Vector::erase inline, 0x6a66c8 moves the tail down; no break after erase).
// A free function with the control first (register convention), as in simGuiHudBase_w1.cpp: hudBase_p.h declares no such member (REQUEST to the lead).
#include "hudBase_p.h"

namespace SimGui
{

void mergeIcons(HudMapView *map, Vector<HudMapIcon> &list);   // 0x50fbbc (GUESS 0.2)

void mergeIcons(HudMapView *map, Vector<HudMapIcon> &list)
{
   for (int i = 0; i < map->iconPtrs.size(); i++)
   {
      for (int j = 0; j < list.size(); j++)
      {
         if (list[j].id == map->iconPtrs[i]->id)
         {
            map->iconPtrs[i]->int24 = list[j].int28;
            map->iconPtrs[i]->int28 = list[j].int28;
            list.erase(j);
         }
      }
   }
}

}
