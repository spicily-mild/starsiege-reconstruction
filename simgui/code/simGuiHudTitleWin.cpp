// Reconstruction (retail 1.000 0x50ad94-0x50b31c, 23 functions, 1496 B; Starsiege-only; file name simGuiHudTitleWin.cpp is a GUESS 0.4).
// Bounds (lead's reading): 0x50acf4-0x50ad8c is a run of 8-byte Responder thunks = the end marker of the HudButton file (simGuiHudButton_p1.cpp), so
// the constructor 0x50ad94 is this file's first function; 0x50b2cc-0x50b314 are its own Responder thunks (compiler generated, not written);
// 0x50b31c is HudHintWin's constructor = the next file. Class HudTitleWin (RTTI 640 B, base HudSimpleText, vtable 0x6dcbe4) is in simGuiHud2.h.
// Names are GUESSES (0.3). sources.py (TextWrap, getMinYExtent, GuiTitleWin::layout in simGuiTicker_p1.cpp) showed slot 65 is the same
// idiom as the ticker's GuiTitleWin::layout (tag 0x231b9 title window, body 0x231ba TextWrap).
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include "simGuiCanvas.h"
#include "simGuiTextWrap.h"
#include "inspect.h"

namespace SimGui
{

// 0x50ad94
HudTitleWin::HudTitleWin()
{
   spacing[0] = 2;
   spacing[1] = 3;
   hudFlag1bc = false;
}

// 0x50adcc (slot 44)
void HudTitleWin::onWake()
{
   Control::onWake();
   hudFlag1bc = false;
   hudSlot63(hudScale);
}

// 0x50ae00 (slot 65)
void HudTitleWin::hudSlot65(int p)
{
   HudSimpleText::hudSlot65(p);
   if (tag != 0x231b9)
      return;
   TextWrap *body = dynamic_cast<TextWrap *>(findControlWithTag(0x231ba));
   if (!body)
      return;
   Int32 m = body->getMinYExtent();
   Int32 h;
   body->extent.y = h = m > 0x94 ? 0x94 : m;
   body->position.y = (0x94 - h >> 1) + 0x16;
}

// 0x50aee4 (slot 62)
bool HudTitleWin::hudSlot62(Point2I pt)
{
   bool r;
   GFXFont *font = sets[hudMode].font;
   if (!font)
      r = false;
   else if (HudBaseCtrl::hudSlot62(pt) && pt.y < font->getHeight() + spacing[hudMode] * 2)
      r = true;
   else
      r = false;
   return r;
}

// 0x50af64 (slot 30)
void HudTitleWin::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   GFXFont *font = sets[hudMode].font;
   if (!font)
      return;
   sfc->setHazeSource(GFX_HAZE_NONE);
   sfc->setShadeSource(GFX_SHADE_NONE);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   if (root->getNumDialogs() > 1 && hasDescendant(root->getTopDialog(), this))
      sfc->setAlphaSource(GFX_ALPHA_NONE);
   else
   {
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
   }
   RectI r(offset.x, offset.y, offset.x + extent.x - 1, (offset.y + extent.y - 1));   // the parentheses matter to bcc32 (permuter inline_var)

   sfc->drawRect2d_f(&r, 0xf7);
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   sfc->drawRect2d(&r, 0xf1);
   Int32 th = titleHeight(hudMode);
   Point2I a(0, th);
   Point2I b(extent.x - 1, a.y);
   a += offset;
   b += offset;
   sfc->drawLine2d(&a, &b, 0xf1);
   const char *str = text;
   Point2I at(extent.x - font->getStrWidth(str) >> 1, spacing[hudMode] + sets[hudMode].setInt);
   at += offset;
   if (str)
      sfc->drawText_p(font, &at, str);
   renderChildControls(sfc, offset, updateRect);
}

// 0x50b154 (GUESS 0.3): is target below parent in the control tree?
bool HudTitleWin::hasDescendant(Control *parent, Control *target)
{
   for (Control::iterator it = parent->begin(); it != parent->end(); it++)
   {
      Control *c = dynamic_cast<Control *>(*it);
      if (c == target)
         return true;
      if (hasDescendant(c, target))
         return true;
   }
   return false;
}

// 0x50b1c4 (slot 40)
Int32 HudTitleWin::getMouseCursorTag()
{
   Point2I mouse = root->getCursorPos();
   if (hudFlag1d0)
      return 0x224da;
   if (hudSlot62(globalToLocalCoord(mouse)))
      return 0x224dc;
   return 0;
}

// 0x50b230 (GUESS 0.3)
int HudTitleWin::titleHeight(int mode)
{
   GFXFont *font = sets[mode].font;
   if (!font)
      return 0;
   return font->getHeight() + spacing[mode] * 2;
}

// 0x50b274 (slot 1)
Persistent::Base::Error HudTitleWin::write(StreamIO &sio, int a, int b)
{
   return HudSimpleText::write(sio, a, b);
}

// 0x50b298 (slot 0)
Persistent::Base::Error HudTitleWin::read(StreamIO &sio, int a, int b)
{
   return HudSimpleText::read(sio, a, b);
}

// 0x50b2bc (slot 11)
void HudTitleWin::inspectRead(Inspect *insp)
{
   HudSimpleText::inspectRead(insp);
}

// 0x50b2c4 (slot 12)
void HudTitleWin::inspectWrite(Inspect *insp)
{
   HudSimpleText::inspectWrite(insp);
}

}
