// Reconstruction (retail 1.000), Starsiege-only: part of guiEnterTextEdit.cpp (the whole draft and its bounds/evidence: that file's
// head comment), retail 0x4bf208-0x4bf698: drawDottedRect, the dotted-line helpers, validateSaveName and GuiEnterTextEdit (exact 2026-12-01; all literals and the vtable, data 0x6cd474-0x6cd608). Layout and names: guiEnterTextEdit_p.h. File name GUESS (0.2).
#include "guiEnterTextEdit_p.h"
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
