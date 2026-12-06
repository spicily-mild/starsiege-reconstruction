// Reconstruction (partial file of the HudMapView file, Starsiege-only; retail 1.000 0x5121bc-0x512340: HudMapView::onMouseDown, slot 51, GUESS 0.2).
// Bounds: 0x512190 isBigger ends at 0x5121bc (simGuiHudBase_m5.cpp, swapped); 0x512348 selectById (draft, not this run's) follows after the 4-byte float literal 0x512344 (8.0f).
// A click: with no map drag allowed (flag204) the base responder gets it; otherwise the hover is refreshed at the click, and with nothing selected the hovered icon
// becomes the selection (kind 5 plays the refusal sound 0x706e1 instead), with a selection the click point is converted from map pixels to world units
// (divide by pixelsPerUnit, times 8, relative to mapViewOffset) and issueOrder acts on it. The literal 0x512344 = 8.0f lies in this function's range (its own data).
#include "hudBase_w14_p.h"

namespace SimGui
{

static inline Point2F mapToWorld(Point2F m, Point2F o)
{
   m.x *= 8.0f;
   m.y *= 8.0f;
   m.x += o.x;
   m.y = o.y - m.y;
   return m;
}

static inline Point2F mapToWorld2(Point2F m, Point2F o)
{
   return mapToWorld(m, o);
}

static inline Point2F toUnits(Point2I p, float ppu)
{
   Point2F r((float)p.x / ppu, (float)p.y / ppu);
   return r;
}

void HudMapView::onMouseDown(const Event &event)
{
   dragging = false;
   if (flag204)
   {
      Responder::onMouseDown(event);
      return;
   }
   Point2I pt = globalToLocalCoord(event.ptMouse);
   updateHover(false, pt);
   if (selIcon)
   {
      Point2I s = pt;
      Point2F f((float)s.x / pixelsPerUnit, (float)s.y / pixelsPerUnit);
      Point2F w = mapToWorld2(f, mapViewOffset);
      issueOrder(w.x, w.y);
   }
   else if (hoverIcon)
   {
      if (hoverIcon->int4c == 5)
      {
         SimManager *m = manager;
         Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
         if (sfx)
            sfx->play(0x706e1);
      }
      else
      {
         selIcon = hoverIcon;
         setUpdate();
      }
   }
}

}
