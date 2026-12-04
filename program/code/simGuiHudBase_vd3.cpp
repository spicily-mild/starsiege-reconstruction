// Reconstruction (partial file vd3 of the HudMapView file, Starsiege-only; retail 1.000 0x51137c-0x51157c: draw one map icon; GUESS 0.2).
// 161st bf_hudbase_b. Free function with the control first (register convention, as simGuiHudBase_ui1.cpp). The icon bitmap (selected or hovered: bmp58, else bmp54)
// is drawn centred on the icon's screen position; a missing bitmap draws a small rectangle in the side colour 0xf0..0xf3 (0xf9 neutral). The label (string at icon+0x20) is
// drawn at the label position; the hovered icon's label gets a box (colour 0xf7) first and the box is outlined in the side colour.
#include "code/simGuiHudBase_vd_p.h"

namespace SimGui
{

unsigned char sub_4194f0(unsigned char team);   // 0x4194f0 (teamHost_p1.cpp)

void drawIcon(HudMapView *map, GFXSurface *sfc, HudMapIcon *icon, GFXFont *font, int ox, int oy);   // 0x51137c (GUESS 0.2)

void drawIcon(HudMapView *map, GFXSurface *sfc, HudMapIcon *icon, GFXFont *font, int ox, int oy)
{
   unsigned side = sub_4194f0((unsigned char)icon->kind);
   bool lit = (icon == map->selIcon || icon == map->hoverIcon);
   GFXBitmap *bmp = (GFXBitmap *)(lit ? icon->bmp58 : icon->bmp54);
   Point2I base = icon->screen;
   RectI r;
   if (bmp == 0)
   {
      r.upperL.x = base.x - 2 + ox;
      r.upperL.y = base.y - 2 + oy;
      r.lowerR.x = base.x + 2 + ox;
      r.lowerR.y = base.y + 2 + oy;
      sfc->drawRect2d_f(&r, 0xf9);
   }
   else
   {
      r.upperL.x = base.x - (bmp->width >> 1) + ox;
      r.upperL.y = base.y - (bmp->height >> 1) + oy;
      r.lowerR.x = r.upperL.x + bmp->width;
      r.lowerR.y = r.upperL.y + bmp->height;
      Point2I at = r.upperL;
      sfc->drawBitmap2d(bmp, &at, (GFXFlipFlag)icon->pad5c);
   }
   if (icon->visible)
   {
      Point2I p(icon->labelX + ox, icon->labelY + oy);
      if (icon == map->hoverIcon)
      {
         switch (icon->int28)
         {
            case 0:
            case 5:
            case 7:
               p.x += 2;
               break;
            default:
               p.x -= 2;
               break;
            case 2:
               p.y += 1;
               break;
            case 6:
               p.y -= 1;
         }
         RectI b;
         b.upperL.x = p.x - 2;
         b.upperL.y = p.y + 1;
         b.lowerR.x = p.x + icon->labelW + 2;
         b.lowerR.y = p.y + icon->labelH + 2;
         sfc->drawRect2d_f(&b, 0xf7);
         sfc->drawRect2d(&b, side);
      }
      sfc->drawText_p(font, &p, (const char *)&icon->visible);
   }
}

}
