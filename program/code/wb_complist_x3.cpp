// Reconstruction (retail 1.000): SimGui::GuiCompList::onRenderCell (agent wb_complist; GUESS name 0.3, slot 67)
// DIFF draft 76.8% (try_func.py strict). Left: drawLine2d inline arg temps (retail copies the colour only for the 2nd line), Point2I b built as retail (y before x, no temp), frame size 0xe4 vs mine, text/stock tail unchecked. Guessed: hFont/hFontDisabled/textVPosDelta member names (0.3), frame index 0/1/2 (0.4).
#include "guiCompList_p.h"
#include <stdio.h>

CompRec *findComponent(int id);   // 0x4192a8 (was the stand-in findComponentDefinition, 2026-12-04)
WeaponData *findWeaponData(int id);         // 0x49839c

namespace SimGui
{

static inline bool resOk(Resource<GFXBitmap> &r)
{
   return (bool)r;
}

static inline GFXBitmap *resPtr(Resource<GFXBitmap> &r)
{
   return r;
}

void GuiCompList::onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset)
{
   Point2I at(offset.x + 2, offset.y + 1);
   if (skinMode)
   {
      Point2I stretch(cellSize.x - 3, cellSize.y - 3);
      if (components[index]->unavailable)
      {
         if ((bool)components[index]->smallDis)
            sfc->drawBitmap2d((GFXBitmap *)components[index]->smallDis, &at, &stretch, GFX_FLIP_NONE);
      }
      else
      {
         if ((bool)components[index]->small)
            sfc->drawBitmap2d((GFXBitmap *)components[index]->small, &at, &stretch, GFX_FLIP_NONE);
      }
   }
   else
   {
      if (components[index]->unavailable)
      {
         if ((bool)components[index]->smallDis)
            sfc->drawBitmap2d((GFXBitmap *)components[index]->smallDis, &at, GFX_FLIP_NONE);
      }
      else
      {
         if ((bool)components[index]->small)
            sfc->drawBitmap2d((GFXBitmap *)components[index]->small, &at, GFX_FLIP_NONE);
      }
   }
   bool dis = components[index]->unavailable;
   RectI fill(offset.x + 1, offset.y, offset.x + cellSize.x - 3, offset.y + cellSize.y - 2);
   DWORD color = index == selected ? 0xec : (dis ? 0xf3 : 0xee);
   sfc->drawRect2d(&fill, color);
   Point2I a(offset.x, offset.y + 3);
   Point2I b(offset.x, offset.y + cellSize.y - 3);
   sfc->drawLine2d(&a, &b, color);
   b.x = offset.x + cellSize.x - 2;
   a.x = b.x;
   sfc->drawLine2d(&a, &b, color);
   GFXBitmapArray *arr = frame;
   GFXBitmap *corner = index == selected ? arr->getBitmap(2) : arr->getBitmap(dis ? 0 : 1);
   Point2I p(offset.x, offset.y);
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_NONE);
   p.x = offset.x + cellSize.x - 1 - corner->width;
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_X);
   p.x = offset.x;
   p.y = offset.y + cellSize.y - 1 - corner->height;
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_Y);
   p.x = offset.x + cellSize.x - 1 - corner->width;
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_X | GFX_FLIP_Y);
   const char *label = components[index]->label;
   GFXFont *font = dis ? (GFXFont *)hFontDisabled : (GFXFont *)hFont;
   if (label && *label && font)
   {
      Point2I tp((cellSize.x - font->getStrWidth(label) >> 1) + offset.x,
                 offset.y + cellSize.y - (font->getHeight() >> 0) - textVPosDelta);
      sfc->drawText_p(font, &tp, label);
   }
   if (inventory && index > 0)
   {
      int id = components[index]->id;
      int stock = -1;
      if (kind < 8)
         stock = getComponentStock(findComponent(id));
      else if (kind - 8 < 6)
         stock = getVehicleStock(findWeaponData(id));
      if (stock > 0)
      {
         char buf[12];
         sprintf(buf, "%d", stock);
         Point2I sp(offset.x + cellSize.x - 6 - font->getStrWidth(buf), offset.y);
         sfc->drawText_p(font, &sp, buf);
      }
   }
}

};
