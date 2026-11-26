// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextEdit::onRender, retail 0x4e2800 (draft x3 of simGuiTextEdit.cpp, 736 B).
// Evidence: the frame is the 3-bitmap array frameBma (state 0 normal, 1 active, 2 has focus); the colour pair comes from +0x444/+0x448/+0x44c
// by the same state; text[0] is the first byte of SimpleText::text (+0x1d8, as in 0x4e278c), +0x188 is SimpleText::textTag.
// Names GUESSES (0.3) unless guiTextEdit_p.h says.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e2800 (slot 30)
void GuiTextEdit::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (bool(hFont))
   {
      int state = 0;
      int colour = colour444;
      if (active)
      {
         state++;
         colour = colour448;
         if (root->getFirstResponder() == (Responder *)this)
         {
            state++;
            colour = colour44c;
         }
      }
      GFXBitmap *bmp = frameBma->getBitmap(state);
      RectI box;
      box.upperL.x = bmp->width + offset.x - 1;
      box.upperL.y = offset.y;
      box.lowerR.x = offset.x + extent.x - bmp->width + 1;
      box.lowerR.y = offset.y + extent.y - 1;
      sfc->drawRect2d(&box, colour);
      box.upperL.x++;
      box.upperL.y++;
      box.lowerR.x--;
      box.lowerR.y--;
      sfc->drawRect2d_f(&box, colour450);
      sfc->drawBitmap2d(bmp, &offset, GFX_FLIP_NONE);
      Point2I right(offset.x + extent.x - 6, offset.y);
      sfc->drawBitmap2d(bmp, &right, GFX_FLIP_X);
      box.upperL.x++;
      box.upperL.y += 3;
      box.lowerR.x--;
      box.lowerR.y -= 3;
      setTextClipRect(box);
      if (text[0] == '\0' && textTag != 0)
      {
         if (bool(hFontEmpty) && root->getFirstResponder() != (Responder *)this)
         {
            Resource<GFXFont> saved = hFont;
            hFont = hFontEmpty;
            strcpy(text, SimTagDictionary::getString(textTag));
            DrawText(sfc);
            text[0] = '\0';
            hFont = saved;
            return;
         }
      }
      DrawText(sfc);
   }
}

};
