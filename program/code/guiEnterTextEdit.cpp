// Reconstruction (retail 1.000), Starsiege-only: the game GUI's drawing helpers, validateSaveName and SimGui::GuiEnterTextEdit (a text field that
// sends its own tag down the responder chain on Return). Layout and names: guiEnterTextEdit_p.h. File name GUESS (0.2).
// BOUNDS (evidence 2026-12-01): code 0x4bee64-0x4bf698, data 0x6cd474-0x6cd608 (one block: no second header literal inside it).
//  * Before 0x4bee64: guiCanvas.cpp (swapped; ends with the GuiCanvas type descriptor and nine Responder thunks to 0x4bee62).
//  * After the GuiEnterTextEdit thunks (11 x 8 B, 0x4bf640-0x4bf690) comes the constructor of fearGuiIRCAwayControl.cpp 0x4bf698 (swapped).
//  * Data: the header literal ".sae" (quirk O3b) at 0x6cd474, "Dlg::Error", the reserved characters \/:*?"<>|, "Dlg::Error" again (not
//    merged), the type-descriptor pointer and the vtable 0x6cd4a8 (Responder part 0x6cd5c4..0x6cd608).
//  * 0x4bf000 (676 B in the status table) is two functions: drawFrame 0x4bf000-0x4bf207 and drawDottedRect 0x4bf208 (no caller in retail,
//    like drawRoundRect 0x4bee64).
// The draw calls are the Tribes GFXSurface inlines (g_surfac.h: drawLine2d = function table +8, drawPoint2d = +4 with w 0, drawRect2d_f = +0x10
// with w 1.0f).
// The whole draft (address order). In the relink as the parts guiEnterTextEdit_p1.cpp and _p2.cpp; drawFrame 0x4bf000 is the gap.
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

// 0x4bf000: like drawRoundRect with three-pixel corner arcs. AT THE STOP RULE (2026-12-01, strict try_func 94.2%; three rounds,
// scripts/probes/drawframe_variants.py): retail spills the colour to a stack temp for the last TWO drawPoint2d calls (frame 0x18), this
// form for the last one only (0x14). `const Point2I *lr = &rect->lowerR; a = *lr;` (or a const reference) gives retail's frame and both
// spills (97.1%) but loads through lea/[eax] where retail reads [ebx+8]/[ebx+0xc]; set/ctor/declaration-order/pre-increment forms do
// not move it. Not in the relink: guiEnterTextEdit_p1.cpp (0x4bee64-0x4bf000) and _p2.cpp (0x4bf208-0x4bf698) hold the rest.
void drawFrame(GFXSurface *sfc, const RectI *rect, DWORD color)
{
   Point2I a, b;

   a.set(rect->upperL.x + 2, rect->upperL.y);
   b.set(rect->lowerR.x - 2, rect->upperL.y);
   sfc->drawLine2d(&a, &b, color);
   a.y = rect->lowerR.y;
   b.y = rect->lowerR.y;
   sfc->drawLine2d(&a, &b, color);

   a.set(rect->upperL.x, rect->upperL.y + 2);
   b.set(rect->upperL.x, rect->lowerR.y - 2);
   sfc->drawLine2d(&a, &b, color);
   a.x = rect->lowerR.x;
   b.x = rect->lowerR.x;
   sfc->drawLine2d(&a, &b, color);

   a = rect->upperL;
   a.x++;
   a.y++;
   sfc->drawPoint2d(&a, color);
   a.x++;
   sfc->drawPoint2d(&a, color);
   a.x--;
   a.y++;
   sfc->drawPoint2d(&a, color);

   a.set(rect->upperL.x + 1, rect->lowerR.y - 1);
   sfc->drawPoint2d(&a, color);
   a.x++;
   sfc->drawPoint2d(&a, color);
   a.x--;
   a.y--;
   sfc->drawPoint2d(&a, color);

   a.set(rect->lowerR.x - 1, rect->upperL.y + 1);
   sfc->drawPoint2d(&a, color);
   a.x--;
   sfc->drawPoint2d(&a, color);
   a.x++;
   a.y++;
   sfc->drawPoint2d(&a, color);

   a = rect->lowerR;
   a.x--;
   a.y--;
   sfc->drawPoint2d(&a, color);
   a.x--;
   sfc->drawPoint2d(&a, color);
   a.x++;
   a.y--;
   sfc->drawPoint2d(&a, color);
}

// 0x4bf208: the outline of drawRoundRect as dotted lines (every third pixel)
void drawDottedRect(GFXSurface *sfc, const RectI *rect, DWORD color)
{
   Point2I a, b;

   a.x = rect->upperL.x + 2;
   b.x = rect->lowerR.x - 1;
   a.y = b.y = rect->upperL.y;
   drawDottedLineH(sfc, &a, &b, color);
   a.y = b.y = rect->lowerR.y;
   drawDottedLineH(sfc, &a, &b, color);

   a.y = rect->upperL.y + 1;
   b.y = rect->lowerR.y - 1;
   a.x = b.x = rect->upperL.x;
   drawDottedLineV(sfc, &a, &b, color);
   a.x = b.x = rect->lowerR.x;
   drawDottedLineV(sfc, &a, &b, color);
}

// 0x4bf2a4: every third pixel from the left end to the right end (both ends included)
void drawDottedLineH(GFXSurface *sfc, const Point2I *a, const Point2I *b, DWORD color)
{
   Point2I pt = (b->x > a->x) ? *a : *b;
   Point2I end = (pt == *a) ? *b : *a;
   for (; pt.x <= end.x; pt.x += 3)
      sfc->drawPoint2d(&pt, color);
}

// 0x4bf320: every third pixel from the top end down to (not including) the bottom end
void drawDottedLineV(GFXSurface *sfc, const Point2I *a, const Point2I *b, DWORD color)
{
   Point2I pt = (b->y > a->y) ? *a : *b;
   Point2I end = (pt == *a) ? *b : *a;
   for (; pt.y < end.y; pt.y += 3)
      sfc->drawPoint2d(&pt, color);
}

// 0x4bf3a0: a save name needs one character that is not white space and none of \/:*?"<>| (tags 0x1fe82 / 0x1fe52: the two error texts,
// 0x1adb4 the error dialog)
bool validateSaveName(const char *name, SimGui::Canvas *canvas)
{
   bool ok = (name != NULL);
   if (ok)
   {
      int len = strlen(name);
      ok = false;
      for (int i = 0; i < len; i++)
         if (!isspace(name[i]))
         {
            ok = true;
            break;
         }
   }

   if (!ok)
   {
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fe82));
      canvas->onMessage(NULL, 0x1adb4);
      return false;
   }

   const char *reserved = "\\/:*?\"<>|\0";   // retail 0x6cd484: two zero bytes end the literal (an explicit \0 in the 1999 string, GUESS)
   if (name && canvas)
   {
      while (*reserved && ok)
         ok = strchr(name, *reserved++) == NULL;
      if (!ok)
      {
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fe52));
         canvas->onMessage(NULL, 0x1adb4);
      }
   }
   return ok;
}

namespace SimGui
{

// 0x4bf47c
GuiEnterTextEdit::GuiEnterTextEdit()
{
}

// 0x4bf498 (slot 13): the field takes at most 20 characters
bool GuiEnterTextEdit::onAdd()
{
   if (!Parent::onAdd())
      return false;
   maxStrLen = 20;
   return true;
}

// 0x4bf4b8 (slot 59): Return (DirectInput 0x1c) sends the control's tag down the responder chain
void GuiEnterTextEdit::onKeyDown(const Event &event)
{
   Parent::onKeyDown(event);
   if (event.diKeyCode == 0x1c)
      onMessage(this, getTag());
}

};
