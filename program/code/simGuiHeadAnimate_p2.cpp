// Reconstruction (partial file p2 of simGuiHeadAnimate.cpp, retail 1.000 0x502624-0x5029bc: 0x502624, 0x50262c, 0x5028c4, 0x5028fc). The constructor 0x501e34 (emits the vtable and thunks), onRender 0x502418 (DIFF, the inline getInt(max)) and inspectWrite 0x5029bc (its literals share a dword with p1) are not in a part.
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES 0.2-0.4): see simGuiHeadAnimate.cpp and guiHeadAnimate_p.h.
#include <string.h>
#include <stdlib.h>
#include "guiHeadAnimate_p.h"
#include "simGame.h"
#include "simWorld.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x502624
void GuiHeadAnimate::setForceEnd(bool f)
{
   forceEnd = f;
}

// 0x50262c (GUESS 0.3): the frame, as GuiVehIcon::drawFrame
void GuiHeadAnimate::drawFrame(GFXSurface *sfc, Point2I offset)
{
   if (bool(frames))
   {
      GFXBitmap *a = frames->getBitmap(active ? (pressed ? 2 : 1) : 0);
      GFXBitmap *b = frames->getBitmap(active ? (pressed ? 5 : 4) : 3);
      Point2I pt;
      pt = offset;
      sfc->drawBitmap2d(a, &pt, GFX_FLIP_NONE);
      pt.y += (extent.y - a->height) - 1;
      sfc->drawBitmap2d(a, &pt, GFX_FLIP_Y);
      pt.x += (extent.x - b->width) - 1;
      sfc->drawBitmap2d(b, &pt, GFX_FLIP_Y);
      pt.y = offset.y;
      sfc->drawBitmap2d(b, &pt, GFX_FLIP_NONE);
      int col = active ? (pressed ? 0xec : 0xee) : 0xf2;
      Point2I s;
      s = offset;
      s.x += a->width;
      Point2I e;
      e = offset;
      e.x += (extent.x - b->width) - 2;
      sfc->drawLine2d(&s, &e, col);
      s.y += extent.y - 2;
      e.y = s.y;
      sfc->drawLine2d(&s, &e, col);
      e.x = s.x = offset.x;
      s.y = a->height + offset.y;
      e.y = (offset.y + extent.y - 2) - a->height;
      sfc->drawLine2d(&s, &e, col);
      s.x++;
      e.x++;
      sfc->drawLine2d(&s, &e, col);
      e.x = s.x = offset.x + extent.x - 2;
      sfc->drawLine2d(&s, &e, col);
      s.x--;
      e.x--;
      sfc->drawLine2d(&s, &e, col);
   }
}

// 0x5028c4 (Responder onMouseEnter): the click sound of an active control (as GuiVehIcon)
void GuiHeadAnimate::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}

// 0x5028fc (slot 11)
void GuiHeadAnimate::inspectRead(Inspect *insp)
{
   Int32 smkTagRead;
   Parent::inspectRead(insp);
   insp->read(0x61a9a, NULL, NULL, smkTagRead);
   Int32 nf;
   insp->read(0x62265, nf);
   noFrame = nf;
   open(smkTagRead);
   insp->read(0x62266, NULL, NULL, bitmapTag);
   if (bitmapTag)
      picture = SimResource::loadByTag(manager, bitmapTag, true);
}

};
