// Reconstruction (partial file of the HudMapView file, Starsiege-only; retail 1.000 0x50d6b8-0x50d9b8 drawIconPlain, 0x50d9b8-0x50dc4c drawIconBitmap; names GUESS 0.1).
// File bounds (hudbw14): 0x50d6a4-0x50d6b8 is the dispatcher (simGuiHudBase_z2.cpp, swapped), 0x50dc4c begins SimExplosionTable_50dc4c.cpp (another class): these two
// functions are the HudMapView file's piece between them. Free functions, map first (hudBase_p.h declares no members for them: REQUEST).
// drawIconPlain: pick the two bitmaps (+0x54 normal, +0x58 highlighted) of an icon from the bitmap arrays by the flag bits and the side index.
#include "hudBase_w14_p.h"
#include <g_barray.h>

namespace SimGui
{

void drawIconPlain(HudMapView *map, HudMapIcon *icon);   // 0x50d6b8 (GUESS 0.1)

void drawIconPlain(HudMapView *map, HudMapIcon *icon)
{
   int side;
   if (icon->kind == 0)
      side = 4;
   else
      side = sub_4194c4((char)icon->kind);
   if (icon->flags & 0x8000)
   {
      icon->bmp54 = map->iconBma[1]->getBitmap(side);
      icon->bmp58 = map->iconBma[7]->getBitmap(side);
   }
   else if (icon->flags & 0x200000)
   {
      icon->bmp54 = map->iconBma[2]->getBitmap(side);
      icon->bmp58 = map->iconBma[8]->getBitmap(side);
   }
   else if (icon->flags & 0x2000000)
   {
      icon->bmp54 = map->iconBma[4]->getBitmap(side);
      icon->bmp58 = map->iconBma[10]->getBitmap(side);
   }
   else if (icon->flags & 0x800000)
   {
      icon->bmp54 = map->iconBma[3]->getBitmap(side);
      icon->bmp58 = icon->bmp54;
   }
   else if (icon->flag48)
   {
      icon->bmp54 = map->iconBma[5]->getBitmap(side);
      icon->bmp58 = icon->bmp54;
   }
   else if (icon->flags & 0x80000)
   {
      icon->bmp54 = map->iconBma[0]->getBitmap(side);
      icon->bmp58 = icon->bmp54;
   }
}

}
