// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiLoadDisplay (RTTI 756 B, base SimpleText), functions 0x4f45c8-0x4f4914.
// Bounds (evidence, 2026-12-01): the file starts at 0x4f456c, the GuiLoadDisplay constructor (the only user of vtable 0x6d9768; the
// GuiTabCtrl file before it ends with its ten Responder thunks 0x4f451c-0x4f4564, see guiTabCtrl.cpp). It ends with the nine
// 8-byte Responder thunks 0x4f4914-0x4f4954 (this-0x6c jumps to ActiveCtrl's responder slots, "add eax,-0x6c"; the GUI file-end marker);
// 0x4f495c is the GuiBmaAnimate file. Data: vtable 0x6d9768 and the Responder vtable 0x6d9878. No literals.
// Run limits (brief): the run wrote 0x4f45c8-0x4f495c; the lead added the constructor 0x4f456c the same day (142nd), which emits the
// vtables and the nine thunks (C30): the file is now whole except the persist slots in the TaggedClass block (another file).
// Sources (scripts/sources.py GuiLoadDisplay, 2026-12-01): no Tribes/fork class of the name; the Starsiege-only class is used by
// waitRoomDelegate.cpp (tag 0x1fccd, a cast target) and its _p header stand-in; layout from the constructor and the functions below.
#include "guiLoadDisplay_p.h"

namespace SimGui
{

// 0x4f456c (lead, 2026-12-01): +0x1bc = SimpleText::fontNameTag, +0x1c8 = textTag (tribes simGuiSimpleText.h order: three font tags,
// then textTag), +0x1a4/+0x1a8 = extent; bar zeroed first by its Resource constructor.
GuiLoadDisplay::GuiLoadDisplay()
{
   fontNameTag = 0x24e02;
   textTag = 0x1fccd;
   extent.set(100, 30);
   blinkOn = true;
   phase = 0;
}

// 0x4f45c8 (slot 13)
bool GuiLoadDisplay::onAdd()
{
   if (!Parent::onAdd())
      return false;
   bar = SimResource::loadByTag(manager, 0x27133, true);
   startTime = manager->getCurrentTime();
   blinkTime = manager->getCurrentTime();
   return true;
}

// 0x4f462c (GUESS name 0.2)
void GuiLoadDisplay::setWaiting(bool waiting)
{
   if (waiting != isVisible())
   {
      setVisible(waiting);
      phase = 0;
      blinkOn = true;
      startTime = manager->getCurrentTime();
      blinkTime = manager->getCurrentTime();
   }
}

// 0x4f4684 (slot 43)
void GuiLoadDisplay::onPreRender()
{
   SimTime t;
   if (flags.test(Visible))
   {
      setUpdate();
      t = manager->getCurrentTime();
      t -= startTime;
      phase = 0.1L * t;
      phase -= (int)phase;
      t = manager->getCurrentTime();
      t -= blinkTime;
      if (t > 0.3f)
      {
         blinkOn = !blinkOn;
         blinkTime = manager->getCurrentTime();
      }
   }
}

// 0x4f474c (slot 30)
void GuiLoadDisplay::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (bool(hFont))
   {
      if (blinkOn)
         sfc->drawText_p(hFont, &offset, text);
      Point2I pt(offset.x, hFont->getHeight() + offset.y + 2);
      sfc->drawBitmap2d(bar, &pt, GFX_FLIP_X);
      pt.x += (extent.x - 1) - bar->getWidth();
      sfc->drawBitmap2d(bar, &pt, GFX_FLIP_NONE);
      Point2I b, a;
      b.x = bar->getWidth() + offset.x;
      a.x = pt.x;
      b.y = a.y = pt.y;
      sfc->drawLine2d(&b, &a, 0xf5);
      b.y = a.y = bar->getHeight() + pt.y - 1;
      sfc->drawLine2d(&b, &a, 0xf5);
      int ticks = (a.x - b.x + 1) / 6;
      int count = (int)(ticks * phase);
      RectI r(b.x, pt.y + 2, b.x + 4, a.y - 2);
      for (int i = 0; i < count; i++)
      {
         sfc->drawRect3d_f(&r, 1.0f, 0xf6);
         r.upperL.x += 6;
         r.lowerR.x += 6;
      }
   }
}

};
