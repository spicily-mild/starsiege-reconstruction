// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyEntry (one encyclopedia entry box; the sibling of GuiScanxEntry without the icon).
// Layout and names (all GUESSES 0.3): guiEncyEntry_p.h.
// BOUNDS (evidence, encyentry 2026-11-27): ONE 1999 file whose head is the constructor 0x500664 (only user of vtable 0x6db1f4). 0x500570 (244 B, a
// Timer getElapsed/reset block) is the previous file's compiler inline tail, as 0x501100 (252 B) is this file's. The code of the file is
// 0x500664-0x501100: the nine 8-byte Responder thunks 0x5010b8-0x5010f8 and the inline block 0x501100-0x5011fc belong to the vtable-emitting head
// (C30). 0x5011fc is the next file's constructor (GuiScanxEntry). read 0x501068 is the swapped twin recon/twins/int/code/PaletteCtrl_501068.cpp.
// This file owns no literals.
#include "guiEncyEntry_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"
#include <string.h>

namespace SimGui
{

// 0x500664
GuiEncyEntry::GuiEncyEntry() : lineStart(5), lineLen(5)
{
   onSelectedCursorTag = 0x224d6;
   fontTag = 0x251df;
   lineSpacing = 0;
   textDelta = 1;
   entryId = 0;
   text = 0;
   extent.set(100, 0x19);
   inset.set(8, 4);
   frameInset.set(2, 3);
   frame = 0;
   pressed = false;
}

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

// 0x500bdc: the frame while pressed (as GuiScanxEntry::drawFrame); p2..p4 assigned field by field (a Point2I constructor made temps).
// DIFF at the stop rule (729 B vs retail 725, -S 89.3%): retail needs no ebp (it reloads frame for each of left/right's coordinates), and
// builds a, b, c in place and d through a temp (0x38); the field/ctor mixes tried (left/right by fields, a-c by fields, d = Point2I(...)) lost the
// frame size (0x68 vs 0x70) or the first-statement shape.
void GuiEncyEntry::drawFrame(GFXSurface *sfc, Point2I &offset)
{
   if (pressed && (bool) frame)
   {
      RectI r(offset.x + frameInset.x, offset.y + frameInset.y, offset.x + extent.x - frameInset.x, offset.y + extent.y - frameInset.y);
      sfc->drawBitmap2d(frame, &r.upperL, GFX_FLIP_NONE);
      Point2I p2;
      p2.x = r.upperL.x;
      p2.y = r.lowerR.y - frame->height;
      sfc->drawBitmap2d(frame, &p2, GFX_FLIP_Y);
      Point2I p3;
      p3.x = r.lowerR.x - frame->width;
      p3.y = r.upperL.y;
      sfc->drawBitmap2d(frame, &p3, GFX_FLIP_X);
      Point2I p4;
      p4.x = r.lowerR.x - frame->width;
      p4.y = r.lowerR.y - frame->height;
      sfc->drawBitmap2d(frame, &p4, GFX_FLIP_XY);
      RectI left(r.upperL.x, frame->height + r.upperL.y, r.upperL.x + 1, r.lowerR.y - frame->height);
      sfc->drawRect2d(&left, 0xec);
      RectI right(r.lowerR.x - 1, frame->height + r.upperL.y, r.lowerR.x - 2, r.lowerR.y - frame->height);
      sfc->drawRect2d(&right, 0xec);
      Point2I a(frame->width + r.upperL.x, r.upperL.y);
      Point2I b(r.lowerR.x - frame->width, r.upperL.y);
      sfc->drawLine2d(&a, &b, 0xec);
      Point2I c(frame->width + r.upperL.x, r.lowerR.y - 1);
      Point2I d(r.lowerR.x - frame->width, r.lowerR.y - 1);
      sfc->drawLine2d(&c, &d, 0xec);
   }
}

// 0x500eb4 (slot 13)
bool GuiEncyEntry::onAdd()
{
   if (!Parent::onAdd())
      return false;
   setFont(fontTag);
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   return true;
}

// 0x500f04 (slot 52)
void GuiEncyEntry::onAction()
{
   pressed = true;
   messageSiblings(0x1fbdd);
   Parent::onAction();
}

// 0x500f24 (slot 11)
void GuiEncyEntry::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, fontTag);
   insp->read(IDITG_LINE_SPACING, lineSpacing);
   setFont(fontTag);
}

// 0x500f94 (slot 12)
void GuiEncyEntry::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_FONTNAME_TAG, true, IDRES_BEG_GUI_FNT, IDRES_END_GUI_FNT, (Int32) fontTag);
   insp->write(IDITG_LINE_SPACING, lineSpacing);
}

// 0x50100c (slot 1)
Persistent::Base::Error GuiEncyEntry::write( StreamIO &sio, int version, int user )
{
   sio.write(fontTag);
   sio.write(lineSpacing);
   return Parent::write(sio, version, user);
}

// 0x501068 (slot 0), twin recon/twins/int/code/PaletteCtrl_501068.cpp
Persistent::Base::Error GuiEncyEntry::read( StreamIO &sio, int version, int user )
{
   sio.read(&fontTag);
   sio.read(&lineSpacing);
   return Parent::read(sio, version, user);
}

};
