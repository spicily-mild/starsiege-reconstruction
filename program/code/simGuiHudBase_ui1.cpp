// Reconstruction (partial file ui1 of the HudMapView file, Starsiege-only; retail 1.000 0x50fc7c-0x50fec0: placeAllLabels 0x50fc7c, labelPlace 0x50fcdc, measureLabel 0x50fe6c; GUESSES 0.2).
// STATE (160th): placeAllLabels 58.0% strict (-S 89.9%; retail evaluates iconPtrs data twice, extra edi, permuter 3 rounds no hit); measureLabel strict 74.6% (-S 98.5%; retail keeps the Resource pointer in esi, one extra mov eax,ebx); labelPlace 13.7% strict (jump table order adhfbegc matched by case order 0,4,7,1,5,3,6,2; retail has no spill of the unused first argument and keeps `out` in eax early, frame 0x50 vs 0x54). None exact: draft only, not swapped.
// 160th wg_hudbase_b. Free functions with the control first (register convention), as simGuiHudBase_w1/z1q.cpp: hudBase_p.h declares no such members (REQUEST).
// measureLabel: the label size of an icon = font->getStrWidth(string at icon+0x20) by fi.fontHeight * fi.scale.y >> 16 (GFXFont fi at 0x18: fontHeight 0x24, scale.y 0x3c).
#include "hudBase_p.h"

namespace SimGui
{

static inline Point2I &labelSizeOf(HudMapIcon *i) { return *(Point2I *)&i->labelW; }

void placeAllLabels(HudMapView *map);                              // 0x50fc7c (GUESS 0.2)
void labelPlace(HudMapView *map, HudMapIcon *icon, int dir, Point2I *out);      // 0x50fcdc (GUESS 0.2)
void measureLabel(HudMapView *map, HudMapIcon *icon);              // 0x50fe6c (GUESS 0.2)

// 0x50fc7c (GUESS 0.2): measure, place (the icon's chosen direction) and store the label position of every icon
void placeAllLabels(HudMapView *map)
{
   for (int i = 0; i < map->iconPtrs.size(); i++)
   {
      Point2I p;
      measureLabel(map, map->iconPtrs[i]);
      labelPlace(map, map->iconPtrs[i], map->iconPtrs[i]->int28, &p);
      map->iconPtrs[i]->labelX = p.x;
      map->iconPtrs[i]->labelY = p.y;
   }
}

// 0x50fcdc (GUESS 0.2): dir 0..7 = right-up, right, below, left-below, left, left-above, above, right-above; the result is the icon's
// screen position plus an offset from half the icon bitmap size and the label size (jump table 0x50fd25).
void labelPlace(HudMapView *, HudMapIcon *icon, int dir, Point2I *out)
{
   Point2I base = *(Point2I *)&icon->screenX;   // the icon screen position is a Point2I in retail (see the REQUEST in w2)
   GFXBitmap *bmp = (GFXBitmap *)icon->bmp54;
   int hh = bmp->height;
   int hw = bmp->width;
   Point2I ls = labelSizeOf(icon);
   base.y -= 2;
   hh >>= 1;
   hw >>= 1;
   switch (dir)
   {
      case 0:
         base += Point2I(hw + 3, -(ls.y >> 1));
         break;
      case 4:
         base += Point2I(-hw - 3 - ls.x, -(ls.y >> 1));
         break;
      case 7:
         base += Point2I(hw + 3, -hh - ls.y);
         break;
      case 1:
         base += Point2I(hw + 3, hh);
         break;
      case 5:
         base += Point2I(-hw - 3 - ls.x, -hh - ls.y);
         break;
      case 3:
         base += Point2I(-hw - 3 - ls.x, hh);
         break;
      case 6:
         base += Point2I(-(ls.x >> 1), -hh - 3 - ls.y);
         break;
      case 2:
         base += Point2I(-(ls.x >> 1), hh + 3);
         break;
   }
   *out = base;
}

// 0x50fe6c (GUESS 0.2): size of the icon's label text in the font chosen by the canvas size
void measureLabel(HudMapView *map, HudMapIcon *icon)
{
   Resource<GFXFont> &res = hudCanvasLarge(map->getManager()) == 1 ? map->fontLarge : map->fontSmall;
   GFXFont *font = res;
   Point2I &ls = labelSizeOf(icon);
   Int32 w = font->getStrWidth((const void *)icon->visible);
   Int32 h = (font->fi.fontHeight * font->fi.scale.y) >> 16;
   ls.x = w;
   ls.y = h;
}

}
