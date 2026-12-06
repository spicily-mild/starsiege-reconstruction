// Reconstruction (partial file p1 of the HudMapView render group, Starsiege-only; retail 1.000 0x50ff94-0x5102fc: HudMapView::onPreRender (slot 43) and
// HudMapView::onRender (slot 30); run hudbw15, FIRST DRAFT, names GUESS 0.2).
// Bounds (evidence): 0x50fec0-0x50ff94 is simGuiHudBase_z1q.cpp (swapped); 0x5102fc-0x510840 is the next body (renderLayer1, p2). The group 0x50ff94-0x51157c is
// one run of the HudMapView file; the data it touches (flags 0x6dd774/0x6dd820, tile table 0x6dd778, last position 0x722bdc/e0) is declared extern here (precedent
// simGuiHudBase_vc1.cpp mapCheat): the file-statics have no owner among the swapped parts yet. The float constants follow each function in retail's code stream.
// onPreRender: animate the zoom (step pixelsPerUnit toward float214 every 0.05 s), resize to 1024 map units, refresh the icon list every 0.33 s or when
// 0x6dd774 is set, keep the hover state at the cursor. onRender: tile the 4x4 background bitmaps over a 256 x ppu square, then the five layers.
#include "hudBase_w15_p.h"
#include "simGuiCanvas.h"

namespace SimGui
{

extern bool mapRefresh;            // 0x6dd774 (GUESS 0.2: an icon rebuild is wanted)
extern GFXBitmap *mapTile[4][4];   // 0x6dd778 (GUESS 0.2: the 16 background tiles, loaded at run time)
extern char mapSeen;               // 0x6dd820 (GUESS 0.1)
extern Point2I lastPos;            // 0x722bdc (GUESS 0.1: position at the last pre-render)

void HudMapView::onPreRender()
{
   if (flag204 && manager->getCurrentTime() - time208 > 0.05f)
   {
      time208 = manager->getCurrentTime();
      pixelsPerUnit += zoomStep;
      bool done = false;
      if (zoomStep > 0 && pixelsPerUnit >= float214)
         done = true;
      if (zoomStep < 0 && pixelsPerUnit <= float214)
         done = true;
      if (done)
      {
         pixelsPerUnit = float214;
         flag204 = false;
      }
      Point2I oldExtent = extent;
      extent.set((int)(1024.0f * pixelsPerUnit), (int)(1024.0f * pixelsPerUnit));
      projectAndPlace();
      centerMap();
      centerInParent();
      dirty = false;
   }
   if (!mapSeen)
      mapSeen++;
   if (dirty || lastPos != position)
      centerInParent();
   lastPos = position;
   dirty = false;
   if (mapRefresh || manager->getCurrentTime() - time20c > 0.33f)
   {
      time20c = manager->getCurrentTime();
      rebuildIcons();
      updateHover(true, globalToLocalCoord(root->getCursorPos()));
      setUpdate();
      mapRefresh = false;
   }
   setUpdate();
}

void HudMapView::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   Point2I at = offset;
   Point2I step((int)(256.0f * pixelsPerUnit), (int)(256.0f * pixelsPerUnit));
   for (int row = 0; row < 4; row++)
   {
      at.x = offset.x;
      for (int col = 0; col < 4; col++)
      {
         GFXBitmap *bm = mapTile[row][col];
         Point2I stretch(step.x + 1, step.y + 1);
         sfc->drawBitmap2d(bm, &at, &stretch, GFX_FLIP_NONE);
         at.x += step.x;
      }
      at.y += step.y;
   }
   renderLayer1(sfc, offset);
   renderLayer2(sfc, offset);
   renderLayer3(sfc, offset);
   renderLayer4(sfc, offset);
   drawAllIcons(sfc, offset);
}

}
