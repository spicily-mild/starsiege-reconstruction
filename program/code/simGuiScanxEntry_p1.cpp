// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScanxEntry, part 1 of simGuiScanxEntry.cpp: retail 0x5012e4-0x5016ed (setEntry .. drawIcon, 9 functions; no literals).
// File bounds and layout: simGuiScanxEntry.cpp, guiScanxEntry_p.h.
#include "guiScanxEntry_p.h"
extern void makeFileName(int id, char *out);  // 0x553650 (SaveGame_p1.cpp)

namespace SimGui
{

// 0x5012e4: pick the icon by the entry kind (the scan list's kind table), remember the file id and the text
void GuiScanxEntry::setEntry(Int32 kind, Int32 id, const char *txt)
{
   scanId = id;
   text = txt;
   Int32 tag = 0;
   switch (kind)
   {
      case 0x1fe2b: tag = 0x2713f; break;
      case 0x1fe2c: tag = 0x27141; break;
      case 0x1fe2d: tag = 0x2713d; break;
      case 0x1ffb8: tag = 0x27197; break;
      case 0x1ffb9: tag = 0x27199; break;
      case 0x1ffba: tag = 0x2719b; break;
      case 0x1ffbb: tag = 0x2719d; break;
      case 0x1ffbc: tag = 0x2719f; break;
      case 0x1ffbd: tag = 0x271a1; break;
      case 0x1ffbe: tag = 0x271a3; break;
      case 0x1fee3: tag = 0x271ab; break;
      case 0x1ffbf: tag = 0x271ad; break;
      case 0x1ffc0: tag = 0x271af; break;
      case 0x1ffc1: tag = 0x271b1; break;
   }
   if (tag)
      icon = SimResource::loadByTag(manager, tag, true);
   layoutText();
}

// 0x501404
void GuiScanxEntry::layoutText()
{
   setUpdate();
   wrapText(font, (char *) text, extent.x - 0x32 - inset.x - inset.x - inset.x, lineStart, lineLen);
   extent.y = measureHeight();
}

// 0x501460 (slot 31)
void GuiScanxEntry::editResized()
{
   Parent::editResized();
   layoutText();
}

// 0x501474
void GuiScanxEntry::setFont(Int32 tag)
{
   fontTag = tag;
   font = SimResource::loadByTag(manager, fontTag, true);
   layoutText();
}

// 0x5014b4 (slot 32)
void GuiScanxEntry::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Parent::resize(newPosition, newExtent);
   layoutText();
}

// 0x5014c8 (slot 62)
DWORD GuiScanxEntry::onMessage(SimObject *sender, DWORD msg)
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

// 0x5014f0: height of the box, at least 0x32 + the insets
Int32 GuiScanxEntry::measureHeight()
{
   Int32 n = lineStart.size();
   if (!(n && (bool) font))
      return 0;
   Int32 a = font->getHeight() * (n + 1) + n * lineSpacing + inset.y + inset.y;
   Int32 b = inset.y + inset.y + 0x32;
   Int32 *r = (b > a) ? &b : &a;
   a = *r;
   return a;
}

// 0x50158c (slot 30)
void GuiScanxEntry::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   drawIcon(sfc, offset);
   drawTitle(sfc, offset);
   drawLines(sfc, offset);
   drawFrame(sfc, offset);
}

// 0x5015cc
void GuiScanxEntry::drawIcon(GFXSurface *sfc, Point2I &offset)
{
   if ((bool) icon)
   {
      Point2I pt(offset.x + inset.x, offset.y + inset.y);
      sfc->drawBitmap2d(icon, &pt, GFX_FLIP_NONE);
   }
}

// 0x501638: 186th round: strict 100.0% SAME-SHAPE in the whole file (was 30.9%): the Point2I constructor with both coordinates and the early return, as GuiEncyEntry::drawTitle
void GuiScanxEntry::drawTitle(GFXSurface *sfc, Point2I &offset)
{
   if (!(bool) font)
      return;
   Point2I pt(offset.x + inset.x + inset.x + 0x32, offset.y + inset.y);
   pt.y -= font->getHeight() - font->fi.baseline + textDelta;
   char buf[32];
   makeFileName(scanId, buf);
   sfc->drawText_p(font, &pt, buf);
}

};