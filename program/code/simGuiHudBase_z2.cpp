// Reconstruction (partial file z2 of the HudMapView file, Starsiege-only; retail 1.000 0x50d6a4-0x50d6b8: dispatcher, GUESS 0.2).
// 0x50d6a4 (GUESS 0.2): icon int50 (+0x50) != 0 -> 0x50d9b8, else 0x50d6b8 (both 660-768 B, not swapped, names GUESSES 0.1).
// Free function with the control first (register convention), as in simGuiHudBase_w1.cpp: hudBase_p.h declares no such member (REQUEST to the lead).
#include "hudBase_p.h"

namespace SimGui
{

void drawIconPlain(HudMapView *map, HudMapIcon *icon);   // 0x50d6b8 (GUESS 0.1, not swapped)
void drawIconBitmap(HudMapView *map, HudMapIcon *icon);  // 0x50d9b8 (GUESS 0.1, not swapped)

void drawIcon(HudMapView *map, HudMapIcon *icon)         // 0x50d6a4 (GUESS 0.2)
{
   if (icon->int50)
      drawIconBitmap(map, icon);
   else
      drawIconPlain(map, icon);
}

}
