// Reconstruction (retail 1.000), Starsiege-only: part p3 of guiSlider.cpp, retail 0x4de48c-0x4de7b3 (GuiSlider::onRender only; no data).
// Bounds of the whole 1999 file and the layout evidence: see guiSlider.cpp and guiSlider_p.h. Names are GUESSES (0.3-0.4).
// Compiler notes (sliderfix 2026-12-03): the left, right and thumb bitmaps are fetched with `bma->getBitmap(...)` directly (a named array
// pointer local moves the `active` load behind the array load and changes the register choice for the whole function); the middle bitmap
// goes through a local `GFXBitmap *mid` before drawBitmap2d, which fixes the 4 byte frame difference and the thumb point order.
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiSlider_p.h"
#include "simCanvas.h"
#include "gOGLSfc.h"
#include "soundFX.h"
#include "simGame.h"
#include "redbook.h"

namespace SimGui
{

// 0x4de48c (slot 30)
void GuiSlider::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   bool focus = (static_cast<Responder *>(this) == root->getFirstResponder());
   GFXBitmap *left = bma->getBitmap(active ? (focus ? (stateDepressed ? 3 : 2) : 1) : 0);
   GFXBitmap *right = bma->getBitmap(active ? (focus ? (stateDepressed ? 7 : 6) : 5) : 4);
   Point2I at = offset;
   at.x += left->width - 1;
   Point2I stretch(extent.x - (left->width + right->width) + 2, left->height);
   GFXBitmap *mid = bma->getBitmap(active ? (focus ? 10 : 9) : 8);
   sfc->drawBitmap2d(mid, &at, &stretch, GFX_FLIP_NONE);
   at = offset;
   sfc->drawBitmap2d(left, &at, GFX_FLIP_NONE);
   at.x += extent.x - left->width;
   sfc->drawBitmap2d(right, &at, GFX_FLIP_NONE);

   int h2 = left->height - 2;
   Point2I a(extent.x >> 1, (h2 >> 1) + 1);
   Point2I b(a.x, h2 + 1);
   a += offset;
   b += offset;
   sfc->drawLine2d(&a, &b, tickColor);
   a.x -= extent.x >> 2;
   b.x = a.x;
   a.y += (h2 >> 2) + 2;
   sfc->drawLine2d(&a, &b, tickColor);
   a.x += extent.x >> 1;
   b.x = a.x;
   sfc->drawLine2d(&a, &b, tickColor);

   at.set(getThumbPos() + offset.x, offset.y + 1);
   GFXBitmapArray *ba4 = &*bma;
   sfc->drawBitmap2d(ba4->getBitmap(dragging ? 12 : 11), &at, GFX_FLIP_NONE);
}

}
