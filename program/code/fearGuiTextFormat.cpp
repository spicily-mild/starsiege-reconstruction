// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextWrap, the draft of file A without the constructor 0x4ff88c (outside this run's limits): onRender 0x4ff944 is the one DIFF function of the file; the exact ones are the parts _p1 and _p3. Layout and names (GUESSES): fearGuiTextFormat_p.h.
// BOUNDS (evidence, textformat 2026-11-27): the Tribes file fearGuiTextFormat.cpp (FGTextFormat) has no retail counterpart; the retail range is THREE
// 1999 files. File A = GuiTextWrap: constructor 0x4ff88c (the only user of vtables 0x6db0a4 / 0x6db1a4; 0x4ff88b ends the swapped guiScoreList.cpp),
// then these eight functions and the nine 8-byte Responder thunks 0x4ffef4-0x4fff34 (vtable-emitting head, C30: not in a part). File B = GuiTextFormat
// 0x4fff3c-0x50037f (fearGuiTextFormat_p2.cpp; its constructor is inline in the IRC file 0x4c28e0). 0x500380 is GuiHiddenButton's (file C).
#include "fearGuiTextFormat_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x4ff944 (slot 30): while first responder, the focus frame (as GuiEncyEntry::drawFrame), then the text
void GuiTextWrap::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (root->getFirstResponder() == this && (bool) frame)
   {
      RectI r(offset.x, offset.y, offset.x + extent.x, offset.y + extent.y);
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
   Parent::onRender(sfc, offset, updateRect);
}

// 0x5000e4 (slot 1): twelve zero dwords (removed members), the font count, then the ten tags
Persistent::Base::Error GuiTextFormat::write( StreamIO &sio, int version, int user )
{
   Int32 z = 0;
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   Int32 count = MAX_NUM_FONTS;
   sio.write(count);
   for (int i = 0; i < MAX_NUM_FONTS; i++)
      sio.write(fontArray[i].tag);
   return Parent::write(sio, version, user);
}

};
