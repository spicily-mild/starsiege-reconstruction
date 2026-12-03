// 152nd we_hudbase: drawAllIcons 0x5112b4 (GUESS 0.2), functional (REGISTERS-ONLY, strict 89.2%); drawIconLabel is a stand-in for the unwritten 0x51137c; hoverIcon is +0x248 (the header comment puts selIcon at 0x24c). Not swappable.
#include "hudBase_p.h"

namespace SimGui
{

void drawIconLabel(HudMapView *map, GFXSurface *sfc, HudMapIcon *icon, Point2I offset, GFXFont *font);   // 0x51137c (GUESS 0.2: stand-in, not written)
void drawAllIcons(HudMapView *map, GFXSurface *sfc, Point2I offset);   // 0x5112b4 (GUESS 0.2)

// 0x5112b4 (GUESS 0.2): draw every icon with the font chosen by the canvas size; the selected icon last, so it lies on top
void drawAllIcons(HudMapView *map, GFXSurface *sfc, Point2I offset)
{
   Resource<GFXFont> &font = hudCanvasLarge(map->getManager()) == 1 ? map->fontLarge : map->fontSmall;
   GFXFont *h = font;
   for (int i = 0; i < map->icons.size(); i++)
   {
      if (!map->hoverIcon || map->hoverIcon != &map->icons[i])
         drawIconLabel(map, sfc, &map->icons[i], offset, h);
   }
   if (map->hoverIcon)
      drawIconLabel(map, sfc, map->hoverIcon, offset, h);
}

}
