// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiStatusDisp (0x4f27cc-0x4f2f58 plus the nine Responder thunks
// 0x4f2f10-0x4f2f50). Layout and names: guiStatusDisp_p.h (all names GUESSES, confidence 0.3-0.4).
// Bounds (evidence): the file starts at 0x4f27cc, the GuiStatusDisp constructor (the only writer of vtable 0x6d948c); it ends with the
// nine 8-byte Responder thunks 0x4f2f10-0x4f2f50 (the GUI file-end marker); 0x4f2f58 is the GuiTabCtrl constructor (guiTabCtrl.cpp).
// 0x4f2838 (onAdd) was a twin (J11B4f2838) called "BitmapBox": it is the label setter's caller, not a bitmap array.

#include "simAction.h"          // the literals ".sae", ".dtb", ".dtf" of these three headers open the data (retail order .sae .dtb .dtf; C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiStatusDisp_p.h"
#include "inspect.h"
#include <m_base.h>

#define IDITG_TEXT_TAG     1100020   // 0x10c8f4

namespace SimGui
{

// 0x4f27cc
GuiStatusDisp::GuiStatusDisp()
{
   normal = true;
   intMode = false;
   mode = 1;
   values[0] = 0;
   values[1] = 0;
   label = NULL;
   labelTag = 0;
   shown = true;
   valueX = 0;
   rightAlign = false;
}

// 0x4f2838 (slot 13)
bool GuiStatusDisp::onAdd()
{
   if (!Parent::onAdd())
      return false;
   setLabel(labelTag);
   return true;
}

// 0x4f285c (slot 14)
void GuiStatusDisp::onRemove()
{
   delete [] label;
   Parent::onRemove();
}

// 0x4f2878
void GuiStatusDisp::setIntValue(int which, int value)
{
   setValue(which, (float)value);
   intMode = true;
}

// 0x4f289c
void GuiStatusDisp::setValue(int which, float value)
{
   if (which)
      mode = 2;
   intMode = false;
   values[which] = value >= 0.0f ? 0.1L * (int)((value + 0.05f) * 10.0f) : (long double)value;
   setUpdate();
}

// 0x4f2920
void GuiStatusDisp::setLabel(Int32 tag)
{
   labelTag = tag;
   delete [] label;
   if (labelTag)
   {
      const char *s = SimTagDictionary::getString(manager, tag);
      label = new char[strlen(s) + 1];
      strcpy(label, s);
   }
}

// 0x4f2994
void GuiStatusDisp::formatTenths(char *buf, float v)
{
   sprintf(buf, "%d", (int)(v * 10.0f));
   int len = strlen(buf);
   if (len > 2)
   {
      buf[len + 1] = 0;
      buf[len] = buf[len - 1];
      buf[len - 1] = '.';
   }
}

// 0x4f29e0 (slot 30)
void GuiStatusDisp::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   char buf[256];
   Int32 n;
   bool over;
   m_fpuSetControlState(0xf7f);
   if (shown)
   {
      GFXFont *font = normal ? hFont : hFontDisabled;
      n = 0;
      if (text[0])
      {
         n = font->getStrWidth(text) + 10;
         sfc->drawText_p(font, &offset, text);
      }
      Point2I pos;
      pos.set((valueX ? valueX : n) + offset.x, offset.y);
      if (values[0] != 0.0f)
      {
         if (intMode)
            sprintf(buf, "%.0f", values[0]);
         else
         {
            sprintf(buf, "%.2f", values[0] >= 0.0f ? values[0] + 0.005f : values[0]);
            n = strlen(buf);
            buf[n - 1] = 0;
         }
      }
      else
         strcpy(buf, "none");
      if (rightAlign)
         pos.x = offset.x + extent.x - 1 - font->getStrWidth(buf);
      GFXFont *f2;
      over = normal && mode == 2 && values[1] != 0.0f && values[0] > values[1];
      f2 = over ? (GFXFont *)hFontHL : font;
      sfc->drawText_p(f2, &pos, buf);
      pos.x += font->getStrWidth(buf);
      if (mode == 2 && values[1] != 0.0f)
      {
         if (intMode)
            sprintf(buf, " / %.0f", values[1]);
         else
         {
            sprintf(buf, " / %.2f", values[1] + 0.005f);
            n = strlen(buf);
            buf[n - 1] = 0;
         }
         sfc->drawText_p(font, &pos, buf);
      }
      if (label)
         sfc->drawText_p(font, &pos, label);
   }
}

// 0x4f2cb8 (slot 11)
void GuiStatusDisp::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_TEXT_TAG, NULL, NULL, NULL, labelTag);
   insp->read(IDITG_TEXT_TAG, valueX);
   insp->read(IDITG_TEXT_TAG, rightAlign);
   setLabel(labelTag);
}

// 0x4f2d44 (slot 12)
void GuiStatusDisp::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_TEXT_TAG, false, 130000, 139999, labelTag);
   insp->write(IDITG_TEXT_TAG, valueX);
   insp->write(IDITG_TEXT_TAG, rightAlign);
}

// 0x4f2ddc (slot 0)
Persistent::Base::Error GuiStatusDisp::read( StreamIO &sio, int version, int user )
{
   Int32 dummy, b;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&b);
   rightAlign = b != 0;
   sio.read(&valueX);
   sio.read(&labelTag);
   return Parent::read(sio, version, user);
}


// 0x4f2e6c (slot 1)
Persistent::Base::Error GuiStatusDisp::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   Int32 b = rightAlign;
   sio.write(b);
   sio.write(valueX);
   sio.write(labelTag);
   return Parent::write(sio, version, user);
}

};
