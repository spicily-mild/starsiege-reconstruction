// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiListLabel, 0x4e1480-0x4e15d4 (5 functions, no data of its own). Layout and names
// (GUESSES): recon/include/simGuiListLabel.h.
#include "simGuiListLabel.h"

namespace SimGui
{

// 0x4e1480 (slot 66, Responder override): the click sound of an active label (as GuiButton 0x4d75b0)
void GuiListLabel::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}

// 0x4e14b8 (slot 13)
bool GuiListLabel::onAdd()
{
   fontNameTag = 0x24e03;
   fontNameTagHL = 0x24e02;
   textVPosDelta = -3;
   if (!Parent::onAdd())
      return false;
   return true;
}

// 0x4e14ec (slot 30): a framed row, the text vertically centred
void GuiListLabel::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   Resource<GFXFont> &rf = stateDepressed ? hFontHL : hFont;
   GFXFont *font = rf;
   if (font)
   {
      RectI r(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
      sfc->drawRect2d_f(&r, 0xf0);
      sfc->drawRect2d(&r, 0xee);
      Point2I tp;
      tp.x = offset.x + 3;
      tp.y = ((extent.y - font->getHeight()) / 2) + offset.y + textVPosDelta;
      sfc->drawText_p(font, &tp, text);
   }
}

// 0x4e15cc (slot 46)
bool GuiListLabel::wantsTabListMembership()
{
   return false;
}

// 0x4e15d0 (slot 61)
bool GuiListLabel::becomeFirstResponder()
{
   return false;
}

};
