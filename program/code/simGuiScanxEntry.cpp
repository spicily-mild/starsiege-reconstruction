// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScanxEntry (one scan-list entry box). Layout and names (all GUESSES 0.3): guiScanxEntry_p.h.
// BOUNDS (evidence, scanxentry 2026-11-27): ONE 1999 file with the constructor 0x5011fc (first user of vtable 0x6db348; xref labels it GuiEncyEntry, a
// table clash, RTTI of the vtable says GuiScanxEntry) as its head. The code of this part is 0x5012e4-0x501cf0 (17 functions, in address order; read 0x501ca0 is
// the swapped twin recon/twins/int/code/GuiScanxEntry_501ca0.cpp, copied here). 0x501cf0-0x501d38 are nine 8-byte Responder thunks (add eax,-0x6c / jmp), and
// 0x501d38-0x501e34 is the compiler's 252 B inline block (last thunk + the Control inline virtuals incl. the Timer helpers), as in guiScanXList.cpp
// (0x507de4-0x507f20): both belong to the vtable-emitting head (C30), not to this part. 0x501e34 is the next file's constructor (GuiHeadAnimate, vtable
// 0x6db4e8, its literals start at 0x6db49f). This part owns no data (the jump table of setEntry is in code).
#include "SaveGame.h"
#include "guiScanXList.h"
#include "guiScanxEntry_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"
#include <string.h>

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

// 0x501638 drawTitle: exact since 2026-12-05 (186th swarm agent scanx), moved to simGuiScanxEntry_p1.cpp

// 0x5016f0
void GuiScanxEntry::drawLines(GFXSurface *sfc, Point2I &offset)
{
   if (((bool) font && text) || lineStart.size())
   {
      Int32 h = font->getHeight();
      Point2I pt;
      pt.x = offset.x + inset.x + inset.x + 0x32;
      pt.y = offset.y + inset.y + lineSpacing;
      pt.y -= textDelta - font->fi.baseline;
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

// 186th round: strict 89.7% (729 vs 725 B; was 4.8%, 696 B). p2-p4 by fields as GuiEncyEntry::drawFrame; left/right by fields (71%) or a swapped addend (same) tried; retail has no ebp (reloads frame per coordinate).
// 0x501814: the frame while pressed (four flipped corner bitmaps and four edges, as GuiScanXList::drawSelection)
void GuiScanxEntry::drawFrame(GFXSurface *sfc, Point2I &offset)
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

// 0x501aec (slot 13)
bool GuiScanxEntry::onAdd()
{
   if (!Parent::onAdd())
      return false;
   setFont(fontTag);
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   return true;
}

// 0x501b3c (slot 52)
void GuiScanxEntry::onAction()
{
   pressed = true;
   messageSiblings(0x1fbdd);
   Parent::onAction();
}

// 0x501b5c (slot 11)
void GuiScanxEntry::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, fontTag);
   insp->read(IDITG_LINE_SPACING, lineSpacing);
   setFont(fontTag);
}

// 0x501bcc (slot 12)
void GuiScanxEntry::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_FONTNAME_TAG, true, IDRES_BEG_GUI_FNT, IDRES_END_GUI_FNT, (Int32) fontTag);
   insp->write(IDITG_LINE_SPACING, lineSpacing);
}

// 0x501c44 (slot 1)
Persistent::Base::Error GuiScanxEntry::write( StreamIO &sio, int version, int user )
{
   sio.write(fontTag);
   sio.write(lineSpacing);
   return Parent::write(sio, version, user);
}

// 0x501ca0 (slot 0), twin recon/twins/int/code/GuiScanxEntry_501ca0.cpp
Persistent::Base::Error GuiScanxEntry::read( StreamIO &sio, int version, int user )
{
   sio.read(&fontTag);
   sio.read(&lineSpacing);
   return Parent::read(sio, version, user);
}

};
