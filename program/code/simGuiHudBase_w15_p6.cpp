// Reconstruction (partial file p6 of the HudMapView render group, Starsiege-only; retail 1.000 0x510840-0x510df4: HudMapView::renderLayer2, FIRST DRAFT, GUESS 0.1;
// run hudbw15). Bounds (evidence): 0x5102fc-0x510840 is renderLayer1 (p5), 0x510df4 starts renderLayer4 (p2); the constants 2*pi/31 (float), 0.1 (double) follow in code.
// Reading: the icon range circles. On first use it builds a table of 31 unit-circle points (0x722be4; cos, sin of 2*pi/31 steps, values below 0.1 in magnitude
// zeroed); then for every icon with a positive range (+0x3c) draws the range as a 31-point circle: kind 5 (cheat map only, flag 0x6dd775) as lines in the team's
// side colour (0x4194f0), the others as a filled projected polygon (fill colour 0xfc, or 0xfd when the flag byte at +0x40 is clear; 0x7b5 palette) through a
// TS::PointArray over the surface clip rectangle (surface +0xc..+0x18). Surface state calls are the function-table slots 0x7c, 0x48, 0x4c, 0x74, 0x50, 0x58
// (setFillMode, setShadeSource, setHazeSource, setTransparency, setAlphaSource, setFillColor). The enum values are the retail arguments; the names are guesses.
#include "hudBase_w15_p.h"
#include <ts_pointArray.h>
#include <math.h>
#include "vehicle_m5.h"

namespace SimGui
{

extern bool mapCircleReady;     // 0x6dd821 (GUESS 0.1)
extern bool mapCheat;           // 0x6dd775 ($Gui::MapCheat, set by 0x50e8ec; simGuiHudBase_vc1.cpp)
extern Point2F mapCircle[31];   // 0x722be4 (GUESS 0.1: unit circle, 31 points)

struct HudClipView { char pad0[0xc]; int x0, y0, x1, y1; };   // the surface's clip rectangle at +0xc (GUESS 0.2)

void HudMapView::renderLayer2(GFXSurface *sfc, Point2I offset)
{
   if (!mapCircleReady)
   {
      float a = 0.0f;
      for (int i = 0; i < 31; i++)
      {
         mapCircle[i].x = cos(a);
         mapCircle[i].y = sin(a);
         a = 0.20268f + a;
         if (fabs(mapCircle[i].x) < 0.1)
            mapCircle[i].x = 0.0f;
         if (fabs(mapCircle[i].y) < 0.1)
            mapCircle[i].y = 0.0f;
      }
      mapCircleReady = true;
   }
   sfc->setFillMode(GFXFillMode(0));
   sfc->setShadeSource(GFXShadeSource(1));
   sfc->setHazeSource(GFXHazeSource(8));
   sfc->setTransparency(0);
   HudClipView *clip = reinterpret_cast<HudClipView *>(sfc);
   RectF viewport;
   viewport.upperL.x = (float)clip->x0;
   viewport.upperL.y = (float)clip->y0;
   viewport.lowerR.x = (float)(clip->x1 + 1);
   viewport.lowerR.y = (float)(clip->y1 + 1);
   TS::PointArray points(sfc, viewport);
   points.reset();
   for (int i = 0; i < icons.size(); i++)
   {
      if (icons[i].range3c > 0.0f)
      {
         float r = icons[i].range3c * pixelsPerUnit;
         if (icons[i].int4c == 5)
         {
            if (mapCheat)
            {
               sfc->setAlphaSource(GFXAlphaSource(0));
               unsigned colour = sub_4194f0(icons[i].kind);
               Point2F centre(offset.x + icons[i].pos.x * pixelsPerUnit, offset.y + icons[i].pos.y * pixelsPerUnit);
               Point2I from((int)(centre.x + r * mapCircle[30].x), (int)(centre.y + r * mapCircle[30].y));
               for (int k = 0; k < 31; k++)
               {
                  Point2I to((int)(centre.x + r * mapCircle[k].x), (int)(centre.y + r * mapCircle[k].y));
                  sfc->drawLine2d(&from, &to, colour);
                  from = to;
               }
            }
         }
         else
         {
            sfc->setAlphaSource(GFXAlphaSource(4));
            int fill = 0xfc;
            if (icons[i].pad40 == 0)
               fill = 0xfd;
            sfc->setFillColor(fill, 0x7b5);
            TS::VertexIndexPair V[31];
            for (int k = 0; k < 31; k++)
            {
               Point3F p(offset.x + icons[i].pos.x * pixelsPerUnit + r * mapCircle[k].x,
                         offset.y + icons[i].pos.y * pixelsPerUnit + r * mapCircle[k].y, r * 0.0f + 1.0f);
               V[k].fVertexIndex = points.addProjectedPoint(p);
            }
            points.drawProjectedPoly(31, V, 0);
         }
      }
   }
   sfc->setFillMode(GFXFillMode(0));
   sfc->setShadeSource(GFXShadeSource(1));
   sfc->setHazeSource(GFXHazeSource(8));
   sfc->setAlphaSource(GFXAlphaSource(0));
}

}
