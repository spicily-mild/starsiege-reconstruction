// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTitleWin, 0x4dfb6c-0x4e081c (the title bar window of the shell/briefing
// screens: a bitmap frame with caps, styles 0..7). Layout and names: tickerCtrl_p.h (all member and helper names GUESSES).
// Bounds (evidence): the file starts at the GuiTitleWin constructor 0x4dfb6c (the only user of vtable 0x6d7214); the previous GUI file
// (simGuiTicker.cpp) ends with its nine Responder thunks 0x4dfb24-0x4dfb64. It ends with its own nine 8-byte Responder thunks
// 0x4e07d4-0x4e0814 (the GUI file-end marker); 0x4e081c is a Control::setUpdate thunk of the next file. The file owns no string literal
// (the vtable 0x6d7214 follows the previous file's data). The slot 7 destructor is not here (a shared GuiXxx destructor elsewhere).
#include "tickerCtrl_p.h"
#include "inspect.h"

namespace SimGui
{

// retail RTTI 0x4c950c: SimGui::GuiPriorityDlgCtrl, 428 B, base Control (another file); the second cast of layout() names it. Local
// stand-in with the base only (GUESS: the 0x231bb child is the priority dialog's button bar).
class GuiPriorityDlgCtrl : public Control
{
};

// 0x4dfb6c
GuiTitleWin::GuiTitleWin()
{
   barColor = 0xf7;
   capGap = 0x1e;
   showCaps = true;
   style = 2;
   bmaTag = 0x2981a;
   topDelta = 0;
}

// 0x4dfbc8 (slot 30)
void GuiTitleWin::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   switch (style)
   {
      case 0:
      case 1:
      case 2:
      case 3:
         renderLarge(sfc, offset);
         break;
      default:
         renderSmall(sfc, offset);
         break;
   }
   renderChildControls(sfc, offset, updateRect);
}

// 0x4dfc38
void GuiTitleWin::renderSmall(GFXSurface *sfc, Point2I offset)
{
   RectI r(offset.x, offset.y, offset.x + extent.x + -2, offset.y + extent.y + -2);
   sfc->drawRect2d(&r, 0xfb);
   Int32 st = style;
   if (st == 4 || st == 5)
   {
      {
         Int32 idx = 5;
         if (st != 4)
            idx = 6;
         GFXBitmap *bmp = frameBma->getBitmap(idx);
         sfc->drawBitmap2d(bmp, &offset, GFX_FLIP_NONE);
         Point2I p(offset.x + extent.x - 1 - bmp->getWidth(), offset.y);
         sfc->drawBitmap2d(bmp, &p, GFX_FLIP_X);
         p.y = offset.y + extent.y - 1 - bmp->getHeight();
         p.x = offset.x;
         sfc->drawBitmap2d(bmp, &p, GFX_FLIP_Y);
         p.x = offset.x + extent.x - 1 - bmp->getWidth();
         sfc->drawBitmap2d(bmp, &p, GFX_FLIP_XY);
      }
   }
}

// 0x4dfd7c
void GuiTitleWin::renderLarge(GFXSurface *sfc, Point2I offset)
{
   Int32 y0 = offset.y + topDelta;
   Int32 x0 = offset.x;
   Int32 w = extent.x;
   Int32 h = extent.y - topDelta;
   RectI r(x0 + 2, y0 + 7, x0 + w - 4, y0 + h - 9);
   sfc->drawRect2d(&r, 0xfb);
   r.upperL.x += 1;
   r.upperL.y += 1;
   r.lowerR.x += -1;
   r.lowerR.y += -1;
   sfc->drawRect2d_f(&r, barColor);
   r.upperL.x += -2;
   r.upperL.y += 5;
   r.lowerR.y += -5;
   r.lowerR.x = r.upperL.x;
   sfc->drawLine2d(&r.upperL, &r.lowerR, 0xfb);
   r.upperL.x = x0 + w - 3;
   r.upperL.y += 5;
   r.lowerR.y += -5;
   r.lowerR.x = r.upperL.x;
   sfc->drawLine2d(&r.upperL, &r.lowerR, 0xfb);
   GFXBitmap *corner = frameBma->getBitmap(0);
   Point2I p(x0, y0);
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_NONE);
   p.x = (x0 + w - 1) - corner->getWidth();
   p.y = y0;
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_X);
   p.y = (y0 + h - 1) - corner->getHeight();
   p.x = x0;
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_Y);
   p.x = (x0 + w - 1) - corner->getWidth();
   sfc->drawBitmap2d(corner, &p, GFX_FLIP_XY);
   if (showCaps)
   {
      Int32 ci = 1;
      if (barColor != 0xf7)
         ci = 3;
      GFXBitmap *cap = frameBma->getBitmap(ci);
      Int32 mi = 2;
      if (barColor != 0xf7)
         mi = 4;
      GFXBitmap *mid = frameBma->getBitmap(mi);
      Int32 n = w + (cap->getWidth() + capGap) * -2 + -1;
      if (0 < n)
      {
         n = n / mid->getWidth() + 1;
         p.x = cap->getWidth() + capGap + x0;
         p.y = y0;
      }
      for (Int32 k = 0; k < n; k++)
      {
         sfc->drawBitmap2d(mid, &p, GFX_FLIP_NONE);
         p.x += mid->getWidth();
      }
      p.x = x0 + capGap;
      p.y = y0;
      sfc->drawBitmap2d(cap, &p, GFX_FLIP_NONE);
      p.x = ((x0 + w - 1) - capGap) - cap->getWidth();
      p.y = y0;
      sfc->drawBitmap2d(cap, &p, GFX_FLIP_X);
      if (bool(hFont))
      {
         Int32 tw = hFont->getStrWidth(text);
         Point2I tp((w - tw >> 1) + x0, y0 + textVPosDelta);
         sfc->drawText_p(hFont, &tp, text);
      }
   }
}

// 0x4e01d8
void GuiTitleWin::setStyle(Int32 s)
{
   Int32 v = s;
   style = v;
   switch (v)
   {
      case 0:
      case 2:
      case 4:
      case 6:
         barColor = 0xf7;
         break;
      default:
         barColor = 0xf9;
         break;
   }
   switch (style)
   {
      case 2:
      case 3:
         setFont(0x24e02);
         textVPosDelta = -4;
         showCaps = true;
         return;
   }
   showCaps = false;
}

// 0x4e0248
void GuiTitleWin::loadBitmaps(Int32 tag)
{
   // retail 4e0248 (190 B) is not matched: it spills both arguments at entry (more live locals); best 44.0%, four spellings tried
   if (manager)
   {
      ResourceManager *res = SimResource::get(manager);
      if (res)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         frameBma = res->load(name, true);
         for (int i = 0; i < 7; i++)
            frameBma->getBitmap(i)->attribute |= 1;
      }
   }
}

// 0x4e0308 (slot 13); twin job10 J10F4e0308::onAdd has the same body
bool GuiTitleWin::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadBitmaps(bmaTag);
   setStyle(style);
   return true;
}

// 0x4e0338 (slot 44)
void GuiTitleWin::onWake()
{
   layout();
}

// 0x4e0340
void GuiTitleWin::layout()
{
   if (tag != 0x231b9)
      return;
   TextWrap *body = dynamic_cast<TextWrap *>(findControlWithTag(0x231ba));
   GuiPriorityDlgCtrl *bar = dynamic_cast<GuiPriorityDlgCtrl *>(findControlWithTag(0x231bb));
   if (!body || !bar)
      return;
   Int32 h = body->getMinYExtent();
   body->extent.y = h;
   Int32 total = bar->extent.y + h + 0x28;
   if (total > 0xaa)
   {
      extent.y = total;
      body->position.y = 0x14;
   }
   else
   {
      extent.y = 0xaa;
      body->position.y = (((0xaa - bar->extent.y) - 0x28) - h >> 1) + 0x14;
   }
   bar->position.y = (extent.y - bar->extent.y) + -10;
   position.y = parent->extent.y - extent.y >> 1;
}

// 0x4e04b8 (slot 35)
bool GuiTitleWin::pointInControl(Point2I &pt)
{
   switch (style)
   {
      case 4:
      case 5:
      case 6:
      case 7:
         if (!root->inEditMode())
            return false;
   }
   return Parent::pointInControl(pt);
}

// 0x4e04e4 (slot 1)
Persistent::Base::Error GuiTitleWin::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(topDelta);
   sio.write(capGap);
   sio.write(style);
   return Parent::write(sio, version, user);
}

// 0x4e059c (slot 0)
Persistent::Base::Error GuiTitleWin::read( StreamIO &sio, int version, int user )
{
   Int32 dummy, s;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&topDelta);
   sio.read(&capGap);
   sio.read(&s);
   style = s;
   return Parent::read(sio, version, user);
}

// 0x4e0634 (slot 11)
void GuiTitleWin::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x62251, capGap);
   Int32 s;
   insp->readSimTagPairList(0x62250, s);
   insp->read(0x62251, topDelta);
   setStyle(s);
}

// 0x4e071c (slot 12)
void GuiTitleWin::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x62251, capGap);
   Int32 st = style;
   insp->writeSimTagPairList(0x62250, st, 8, 0x62252, 0, 0x62253, 1, 0x62254, 2, 0x62255, 3, 0x62256, 4, 0x62257, 5, 0x62258, 6, 0x62259, 7);
   insp->write(0x62251, topDelta);
}

// IMPLEMENT_PERSISTENT(GuiTitleWin);   // retail 1.000: emitted by guiPersTags.cpp (IMPLEMENT_PERSISTENT_TAG, 0x4c598c..), not here (166th)

};
