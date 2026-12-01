// Reconstruction (retail 1.000), Starsiege-only: part of guiEnterTextEdit.cpp (the whole draft and its bounds/evidence: that file's
// head comment), retail 0x4bee64-0x4bf000: drawRoundRect, drawRoundRect_f (exact 2026-12-01). Layout and names: guiEnterTextEdit_p.h. File name GUESS (0.2).
#include "guiEnterTextEdit_p.h"

// 0x4bee64: a one-pixel outline whose corners are cut by two pixels, with a point set inside each corner
void drawRoundRect(GFXSurface *sfc, const RectI *rect, DWORD color)
{
   Point2I a, b;

   a.x = rect->upperL.x + 2;
   b.x = rect->lowerR.x - 2;
   a.y = b.y = rect->upperL.y;
   sfc->drawLine2d(&a, &b, color);
   a.y = b.y = rect->lowerR.y;
   sfc->drawLine2d(&a, &b, color);

   a.y = rect->upperL.y + 2;
   b.y = rect->lowerR.y - 2;
   a.x = b.x = rect->upperL.x;
   sfc->drawLine2d(&a, &b, color);
   a.x = b.x = rect->lowerR.x;
   sfc->drawLine2d(&a, &b, color);

   a.x = rect->upperL.x + 1;
   a.y = rect->upperL.y + 1;
   sfc->drawPoint2d(&a, color);
   a.x = rect->lowerR.x - 1;
   sfc->drawPoint2d(&a, color);
   a.x = rect->upperL.x + 1;
   a.y = rect->lowerR.y - 1;
   sfc->drawPoint2d(&a, color);
   a.x = rect->lowerR.x - 1;
   sfc->drawPoint2d(&a, color);
}

// 0x4bef88: a filled rectangle with its four corner pixels left out (the top and bottom rows one pixel shorter at each end)
void drawRoundRect_f(GFXSurface *sfc, DWORD color, RectI rect)
{
   Point2I a(rect.upperL.x + 1, rect.upperL.y);
   Point2I b(rect.lowerR.x - 1, rect.upperL.y);
   sfc->drawLine2d(&a, &b, color);
   a.y = b.y = rect.lowerR.y;
   sfc->drawLine2d(&a, &b, color);

   rect.upperL.y++;
   rect.lowerR.y--;
   sfc->drawRect2d_f(&rect, color);
}
