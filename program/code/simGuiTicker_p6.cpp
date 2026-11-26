// Reconstruction (partial file of simGuiTicker.cpp; ticker run 2026-11-26). Retail 1.000 0x4df370-0x4df568 (onRender slot 30, renderEntries). Functions cut from the draft simGuiTicker.cpp (evidence, bounds and names there and in tickerCtrl_p.h; all names GUESSES).
#include "tickerCtrl_p.h"
#include "SaveGame.h"
#include "guiScanXList.h"
#include "inspect.h"
#include <windows.h>

extern void makeFileName(int id, char *out);   // 0x553650 (SaveGame.cpp; here it formats the entry id)

namespace SimGui
{

// 0x4df370 (slot 30)
void GuiTickerControl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   renderEntries(sfc, offset);
   renderFrame(sfc, offset);
}

// 0x4df3b4
void GuiTickerControl::renderEntries(GFXSurface *sfc, Point2I offset)
{
   if (entries.empty())
      return;
   Int32 y = scrollY + 3;
   Int32 idx = 0;
   while (y < extent.y)
   {
      Point2I p(offset.x + 4, offset.y + y);
      TickerEntry *e = entries[idx];
      if (e->icon != 0)
         sfc->drawBitmap2d(icons[e->icon], &p, GFX_FLIP_NONE);
      p.x += 0x1b;
      p.y += -5;
      char buf[256];
      makeFileName(e->id, buf);
      sfc->drawText_p(font, &p, buf);
      p.y += font->getHeight();
      for (int i = 0; i < e->starts.size(); i++)
      {
         strncpy(buf, e->text + e->starts[i], e->lens[i]);
         buf[e->lens[i]] = 0;
         sfc->drawText_p(font, &p, buf);
         p.y += font->getHeight();
      }
      y += e->height;
      idx++;
      if (entries.size() <= idx)
         idx = 0;
   }
}

};
