// Reconstruction (partial file p2 of the HudMapView render group, Starsiege-only; retail 1.000 0x510df4-0x510fb8: HudMapView::renderLayer4, FIRST DRAFT, GUESS 0.1;
// run hudbw15). Bounds (evidence): 0x510840-0x510df4 is renderLayer2 (p3 of this run), 0x510fb8 starts renderLayer3. Reading: look up the local player's object
// (id 0x27c, dynamic_cast to PlayerPacketStreamClient; its +0x68 is the controlled Vehicle), take the vehicle's navigation marker (0x4690b8) and, for the first
// icon whose int4c is 0 (the nav icon of the map; GUESS), draw a line from the icon's screen position to the marker's world position scaled to the map
// (0.125 * ppu, y flipped about mapViewOffset 0x6b76c0), colour 0xff.
#include "hudBase_w15_p.h"
#include "vehicle_p.h"
#include "playerPacketStream_p.h"

namespace SimGui
{

// retail passes both points by value and reads them back (GUESS 0.1: a 1999 inline helper; the y axis is flipped)
static inline Point2F mapDelta(Point2F p, Point2F o)
{
   Point2F r;
   r.x = p.x - o.x;
   r.y = o.y - p.y;
   return r;
}

void HudMapView::renderLayer4(GFXSurface *sfc, Point2I offset)
{
   PlayerPacketStreamClient *pps = dynamic_cast<PlayerPacketStreamClient *>(manager->findObject(0x27c));
   HudNavMarkerView *nav = reinterpret_cast<HudNavMarkerView *>(pps->vehicle()->sub_4690b8());
   if (nav)
   {
      for (int i = 0; i < icons.size(); i++)
      {
         if (icons[i].int4c == 0)
         {
            Point3F wp = nav->pos;
            Point2F a(wp.x, wp.y);
            Point2F d = mapDelta(a, mapViewOffset);
            d.x = 0.125f * d.x;
            d.y = 0.125f * d.y;
            Point2I e((int)(d.x * pixelsPerUnit), (int)(d.y * pixelsPerUnit));
            Point2I from(icons[i].screen.x + offset.x, icons[i].screen.y + offset.y);
            Point2I to(e.x + offset.x, e.y + offset.y);
            sfc->drawLine2d(&from, &to, 0xff);
            return;
         }
      }
   }
}

}
