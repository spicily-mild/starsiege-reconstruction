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

// 186th round: strict 71.1% -> 81.0% (this == root->getFirstResponder(); the two side rects as RectI locals filled with upperL(x,y)/lowerR(x,y), no
// 4-int constructor, whose argument temps cost 8 bytes). Left: the last point d (retail builds it through two int temps, 4 spellings of d tried, none moved it).
// 0x4ff944 (slot 30): while first responder, the focus frame (as GuiEncyEntry::drawFrame), then the text
void GuiTextWrap::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (this == root->getFirstResponder() && (bool) frame)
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
      RectI left;
      left.upperL(r.upperL.x, frame->height + r.upperL.y);
      left.lowerR(r.upperL.x + 1, r.lowerR.y - frame->height);
      sfc->drawRect2d(&left, 0xec);
      RectI right;
      right.upperL(r.lowerR.x - 1, frame->height + r.upperL.y);
      right.lowerR(r.lowerR.x - 2, r.lowerR.y - frame->height);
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

// 186th round: strict 82.0% -> SAME-SHAPE 100.0% (int zero and Int32 z locals; ten writes of Int32(zero), count as Int32(MAX_NUM_FONTS))
// 0x5000e4 write: exact since 2026-12-05 (186th swarm agent textfmt: two zero locals for the removed members), moved to fearGuiTextFormat_p2.cpp

};
