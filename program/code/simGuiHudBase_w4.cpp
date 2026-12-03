// Reconstruction (partial file w4 of the HudMapView file, Starsiege-only; retail 1.000 0x50fcdc-0x50fe6c: label position for one of eight directions around an icon, GUESS 0.2).
// Takes the control as first argument like the other label functions (see simGuiHudBase_w1.cpp); the control is not used.
#include "hudBase_p.h"

namespace SimGui
{

static inline Point2I &labelSizeOf(HudMapIcon *i) { return *(Point2I *)&i->labelW; }

// 0x50fcdc (GUESS 0.2): dir 0..7 = right-up, right, below, left-below, left, left-above, above, right-above; the result is the icon's
// screen position plus an offset from half the icon bitmap size and the label size (jump table 0x50fd25).
void labelPlace(HudMapView *, HudMapIcon *icon, int dir, Point2I *out)
{
   Point2I base = *(Point2I *)&icon->screenX;   // the icon screen position is a Point2I in retail (see the REQUEST in w2)
   GFXBitmap *bmp = (GFXBitmap *)icon->bmp54;
   int hw = bmp->width;
   int hh = bmp->height;
   Point2I ls = labelSizeOf(icon);
   base.y -= 2;
   hh >>= 1;
   hw >>= 1;
   switch (dir)
   {
      case 0:
         base += Point2I(hw + 3, -(ls.y >> 1));
         break;
      case 1:
         base += Point2I(hw + 3, hh);
         break;
      case 2:
         base += Point2I(-(ls.x >> 1), hh + 3);
         break;
      case 3:
         base += Point2I(-hw - 3 - ls.x, hh);
         break;
      case 4:
         base += Point2I(-hw - 3 - ls.x, -(ls.y >> 1));
         break;
      case 5:
         base += Point2I(-hw - 3 - ls.x, -hh - ls.y);
         break;
      case 6:
         base += Point2I(-(ls.x >> 1), -hh - 3 - ls.y);
         break;
      case 7:
         base += Point2I(hw + 3, -hh - ls.y);
         break;
   }
   *out = base;
}

}
