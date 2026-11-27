// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyEntry, part 1 of simGuiEncyEntry.cpp: retail 0x500744-0x500bdc (setEntry .. drawLines,
// 10 functions; no literals). File bounds, layout and names (all GUESSES 0.3): simGuiEncyEntry.cpp, guiEncyEntry_p.h.
#include "guiEncyEntry_p.h"
#include <string.h>

namespace SimGui
{

// 0x500744 (20 B, a function start the brief's listing missed; GUESS 0.3): set the entry's id and text, then wrap
void GuiEncyEntry::setEntry(Int32 id, const char *txt)
{
   entryId = id;
   text = txt;
   layoutText();
}

// inline in the class (no code of its own in retail): height of the box from the wrapped lines
inline Int32 GuiEncyEntry::measureHeight()
{
   Int32 n = lineStart.size();
   if (!(n && (bool) font))
      return 0;
   return font->getHeight() * n + (n - 1) * lineSpacing + inset.y + inset.y + frameInset.y + frameInset.y;
}

// 0x500758: wrap the text to the box width and size the box to the lines
void GuiEncyEntry::layoutText()
{
   setUpdate();
   wrapText(font, (char *) text, extent.x - 0x50 - inset.x - inset.x, lineStart, lineLen);
   extent.y = measureHeight();
}

// 0x500820 (slot 31)
void GuiEncyEntry::editResized()
{
   Parent::editResized();
   layoutText();
}

// 0x500834
void GuiEncyEntry::setFont(Int32 tag)
{
   fontTag = tag;
   font = SimResource::loadByTag(manager, fontTag, true);
   layoutText();
}

// 0x500874 (slot 32)
void GuiEncyEntry::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Parent::resize(newPosition, newExtent);
   layoutText();
}

// 0x500888 (slot 62)
DWORD GuiEncyEntry::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fbdd:
         pressed = false;
         layoutText();
         return true;
   }
   return Parent::onMessage(sender, msg);
}

// 0x5008b0 (slot 30)
void GuiEncyEntry::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   drawBox(sfc, offset);
   drawTitle(sfc, offset);
   drawLines(sfc, offset);
   drawFrame(sfc, offset);
}

// 0x5008f0: the outline of the box: top, bottom and two vertical lines 0x4f / 0x51 from the left edge
void GuiEncyEntry::drawBox(GFXSurface *sfc, Point2I &offset)
{
   RectI r(offset.x, offset.y, offset.x + extent.x, offset.y + extent.y);
   Point2I a(r.upperL.x, r.upperL.y), b(r.lowerR.x, r.upperL.y);
   sfc->drawLine2d(&a, &b, 0xee);
   Point2I c(r.upperL.x + 0x4f, r.upperL.y), d(r.upperL.x + 0x4f, r.lowerR.y);
   sfc->drawLine2d(&c, &d, 0xee);
   c.set(r.upperL.x + 0x51, r.upperL.y);
   d.set(r.upperL.x + 0x51, r.lowerR.y);
   sfc->drawLine2d(&c, &d, 0xee);
   Point2I g(r.upperL.x, r.lowerR.y - 1), h(r.lowerR.x, r.lowerR.y - 1);
   sfc->drawLine2d(&g, &h, 0xee);
}

// 0x500a08
void GuiEncyEntry::drawTitle(GFXSurface *sfc, Point2I &offset)
{
   if (!(bool) font)
      return;
   Point2I pt(offset.x + inset.x, offset.y + inset.y);
   pt.y -= font->getHeight() - font->fi.baseline + textDelta;
   char buf[32];
   makeFileName(entryId, buf);
   sfc->drawText_p(font, &pt, buf);
}

// 0x500ab4
void GuiEncyEntry::drawLines(GFXSurface *sfc, Point2I &offset)
{
   if ((bool) font && text && lineStart.size())
   {
      Int32 h = font->getHeight();
      Point2I pt;
      pt.x = offset.x + inset.x + 0x51;
      pt.y = offset.y + inset.y;
      pt.y -= h - font->fi.baseline + textDelta;
      char buf[256];
      for (int i = 0; i < lineStart.size(); i++)
      {
         strncpy(buf, &text[lineStart[i]], lineLen[i]);
         buf[lineLen[i]] = 0;
         sfc->drawText_p(font, &pt, buf);
         pt.y += h + lineSpacing;
      }
   }
}

// inline helpers (GUESS 0.2): corner bitmap size; the retail code reloads frame each time
inline Int32 GuiEncyEntry::fw() { return frame->width; }
inline Int32 GuiEncyEntry::fh() { return frame->height; }

};
