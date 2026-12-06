// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextFormat, the 1999 file B: retail 0x4fff3c-0x50023a (onRender, inspectRead, inspectWrite; no literals). write 0x5000e4 is DIFF (fearGuiTextFormat.cpp), read 0x50023c is part 4. Bounds: see fearGuiTextFormat_p1.cpp (0x4fff34 is the last Responder thunk of file A; 0x500380 is GuiHiddenButton's).
// Layout and names (GUESSES): fearGuiTextFormat_p.h; the class is declared in the swapped IRC file (guiIRCView.h / fearGuiIRCActiveFormat.cpp) as
// well, which lists these five as "another file".
#include "fearGuiTextFormat_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x4fff3c (slot 30)
void GuiTextFormat::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (mbOpaque)
   {
      RectI r(offset.x, offset.y, offset.x + extent.x, offset.y + extent.y);
      sfc->drawRect2d_f(&r, fillColor);
   }
   if (mbBoarder)
   {
      RectI r(offset.x, offset.y, offset.x + extent.x, offset.y + extent.y);
      sfc->drawRect2d(&r, boarderColor);
      r.upperL.x++;
      r.upperL.y++;
      r.lowerR.x--;
      r.lowerR.y--;
      sfc->drawRect2d(&r, boarderColor);
   }
   Parent::onRender(sfc, offset, updateRect);
}

// 0x50001c (slot 11): the ten fonts of the base's table, each by its tag
void GuiTextFormat::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   for (int i = 0; i < MAX_NUM_FONTS; i++)
   {
      insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, fontArray[i].tag);
      if (fontArray[i].tag)
         setFont(i, fontArray[i].tag);
   }
}

// 0x500084 (slot 12)
void GuiTextFormat::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   for (int i = 0; i < MAX_NUM_FONTS; i++)
      insp->write(IDITG_FONTNAME_TAG, true, IDRES_BEG_GUI_FNT, IDRES_END_GUI_FNT, (Int32) fontArray[i].tag);
}

// 0x5000e4 (slot 1): twelve zero dwords (removed members), the font count, then the ten tags
Persistent::Base::Error GuiTextFormat::write( StreamIO &sio, int version, int user )
{
   int zero = 0;
   Int32 z = 0;
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(zero));
   sio.write(Int32(MAX_NUM_FONTS));
   for (int i = 0; i < MAX_NUM_FONTS; i++)
      sio.write(fontArray[i].tag);
   return Parent::write(sio, version, user);
}

};