// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiButton, the multi-style button / check box of the game's dialogs, and the
// SimGui::Gui2ndCDButton::onAction handler at the end. Layout and names: guiButton_p.h (names GUESSES, confidence 0.2-0.4).
// Bounds (evidence): the file starts at the GuiButton constructor 0x4d6fb8 (the only user of vtable 0x6d5fcc); the eleven 8-byte Responder thunks
// 0x4d6f60-0x4d6fb0 before it end the previous GUI file (GuiProfilePack, 0x4d6444). It ends with the eleven 8-byte Responder thunks
// 0x4d9b2c-0x4d9b7c (the GUI file-end marker: add eax,-0x6c / jmp ActiveCtrl or GuiButton handlers), after the three out-of-line
// Resource<T>::unlock instances 0x4d9ad8-0x4d9b2b (28 B each; other files call them: they are communal copies of this TU). The code at 0x4d9b84 and
// after is another file (the brief's "may reach 0x4d9c78" lists a Timer function there). Gui2ndCDButton (RTTI 1052 B, base GuiButton, vtable 0x6d5b40)
// has no constructor in this file (0x4cfaa4 holds its TaggedClass code, another file): only its onAction is here.
// Data: "bad tag" 0x6d5f7f, "mount_size.pba" 0x6d5f8f, "$consoleWorld::appendedSearchPath" 0x6d5f9e, then the vtables 0x6d5fcc (GuiButton)
// and 0x6d60e4 (its Responder vtable).
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

// 0x4d6fb8
GuiButton::GuiButton()
{
   bmpTag = 0x27130;
   onSelectedCursorTag = 0x224d6;
   lastActive = false;
   active = true;
   style = 0;
   textLeft = 0x13;
   textShift = 0x32;
   value = 0;
   field414 = 0;
   labelFont = 0x270fe;
   labelFontHL = 0x270fe;
   labelFontDis = 0x270fe;
   labelTextTag = 0;
   labelVDelta = 0;
   labelText[0] = '\0';
   keyFont = 0x270fe;
   keyFontDis = 0x270fe;
   keyTextTag = 0;
   keyVDelta = 0;
   keyText[0] = '\0';
   checked = false;
   pbaTag = 0;
   bmpSize.x = 0;
   bmpSize.y = 0;
   backLeft = 0;
   backTop = 0;
   backRight = 0;
   backBottom = 0;
   flag418 = false;
   bitmap = 0;
}

// 0x4d7154 (slot 52): the check styles toggle; styles 4 and 8 with flag418 behave as radio buttons
void GuiButton::onAction()
{
   checked = !checked;
   if (flag418 && (style == 4 || style == 8))
   {
      checked = true;
      messageSiblings(3);
   }
   Parent::onAction();
}

// 0x4d71a4 (Responder vtable slot 1): message 3 from the siblings clears the radio button
DWORD GuiButton::onMessage(SimObject *sender, DWORD msg)
{
   if (msg == 3 && (style == 4 || style == 8))
   {
      setUpdate();
      checked = false;
      return 0;
   }
   return Parent::onMessage(sender, msg);
}

// 0x4d71d8 (GUESS 0.3): the picture of the button, loaded by file name, and the control size around it
void GuiButton::setBitmap(const char *name, Int32 w, Int32 h)
{
   bitmap = SimResource::loadByName(manager, name, true);
   if (bool(bitmap) && w > 0 && h > 0)
   {
      extent.x = w + 3;
      extent.y = h + 3;
      bmpSize.set(w, h);
   }
   setUpdate();
}

// 0x4d7270 (GUESS 0.3): the back picture of style 7 and its four margins
void GuiButton::setBack(const char *name, Int32 unused, Int32 top, Int32 left, Int32 bottom, Int32 right)
{
   back = SimResource::loadByName(manager, name, true);
   backLeft = left;
   backTop = top;
   backRight = right;
   backBottom = bottom;
   setUpdate();
}

// 0x4d72d0 (GUESS 0.3): as setBitmap, by tag
void GuiButton::setBitmapTag(Int32 tag, Int32 w, Int32 h)
{
   bmpTag = tag;
   bitmap = SimResource::loadByTag(manager, tag, true);
   if (bool(bitmap) && w > 0 && h > 0)
   {
      extent.x = w + 3;
      extent.y = h + 3;
      bmpSize.set(w, h);
   }
   setUpdate();
}

// 0x4d7370 (GUESS 0.3): the file name of the picture (ResourceObject +0x28)
const char *GuiButton::getBitmapName()
{
   if (bool(bitmap))
      return bitmap.getFileName();
   return 0;
}

// 0x4d73ac, 0x4d73e0, 0x4d7414 (twin recon/twins/int/code/GuiButton_4d73ac.cpp, same shape)
void GuiButton::setLabelFont(Int32 tag)
{
   labelFont = tag;
   hLabelFont = SimResource::loadByTag(manager, labelFont, true);
}

void GuiButton::setLabelFontHL(Int32 tag)
{
   labelFontHL = tag;
   hLabelFontHL = SimResource::loadByTag(manager, labelFontHL, true);
}

void GuiButton::setLabelFontDis(Int32 tag)
{
   labelFontDis = tag;
   hLabelFontDis = SimResource::loadByTag(manager, labelFontDis, true);
}

// 0x4d7448 (GUESS 0.3)
void GuiButton::setLabelTextTag(Int32 tag)
{
   labelTextTag = tag;
   setLabelText(0);
}

// 0x4d7458 (GUESS 0.3): as SimpleText::setText for the second line
void GuiButton::setLabelText(const char *txt)
{
   if (txt)
   {
      strncpy(labelText, txt, 0x4f);
      labelTextTag = 0;
   }
   else if (labelTextTag)
   {
      const char *s = SimTagDictionary::getString(manager, labelTextTag);
      if (!s)
         strncpy(labelText, "bad tag", 0x4f);
      else
         strncpy(labelText, s, 0x4f);
   }
   labelText[0x4f] = '\0';
}

// 0x4d74c8, 0x4d74fc (GUESS 0.3)
void GuiButton::setKeyFont(Int32 tag)
{
   keyFont = tag;
   hKeyFont = SimResource::loadByTag(manager, keyFont, true);
}

void GuiButton::setKeyFontDis(Int32 tag)
{
   keyFontDis = tag;
   hKeyFontHL = SimResource::loadByTag(manager, keyFontDis, true);
}

// 0x4d7530 (GUESS 0.3)
void GuiButton::setKeyTextTag(Int32 tag)
{
   keyTextTag = tag;
   setKeyText(0);
}

// 0x4d7540 (GUESS 0.3)
void GuiButton::setKeyText(const char *txt)
{
   if (txt)
   {
      strncpy(keyText, txt, 0x4f);
      keyTextTag = 0;
   }
   else if (keyTextTag)
   {
      const char *s = SimTagDictionary::getString(manager, keyTextTag);
      if (!s)
         strncpy(keyText, "bad tag", 0x4f);
      else
         strncpy(keyText, s, 0x4f);
   }
   keyText[0x4f] = '\0';
}

// 0x4d75b0 (Responder onMouseEnter): the click sound of an active button
void GuiButton::onMouseEnter(const Event &event)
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

// 0x4d75e8 (Responder onMouseLeave)
void GuiButton::onMouseLeave(const Event &event)
{
   Parent::onMouseLeave(event);
}

// 0x4d75f0 (slot 43)
void GuiButton::onPreRender()
{
   if (active != lastActive)
   {
      lastActive = active;
      setUpdate();
   }
}

// 0x4d760c (slot 30)
void GuiButton::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   switch (style)
   {
      case 0:
      case 1:
      case 2:
         renderPlain(sfc, offset);
         break;
      case 4:
      case 8:
         renderCheck(sfc, offset);
         break;
      case 5:
         renderStyle5(sfc, offset);
         break;
      case 6:
         renderStyle6(sfc, offset);
         break;
      case 7:
         renderStyle7(sfc, offset);
         break;
      default:
         renderDefault(sfc, offset);
         break;
   }
}

// 0x4d76d8 (GUESS 0.2): style 6, a bitmap-array button (4 states) with an optional back picture
void GuiButton::renderStyle6(GFXSurface *sfc, Point2I offset)
{
   if (bool(pba))
   {
      GFXBitmap *bm;
      if (active)
      {
         if (stateDepressed)
            bm = pba->getBitmap(1);
         else
            bm = pba->getBitmap(this == root->getFirstResponder() ? 2 : 0);
      }
      else
      {
         if (pba->getCount() == 4)
            bm = pba->getBitmap(3);
         else
            bm = pba->getBitmap(0);
      }
      sfc->drawBitmap2d(bm, &offset);
      if (bool(back))
      {
         Point2I stretch;
         stretch.set((extent.x - backLeft) - backRight, (extent.y - backTop) - backBottom);
         Point2I at;
         at.set(offset.x + backLeft, offset.y + backTop);
         sfc->drawBitmap2d(back, &at, &stretch);
      }
   }
}

// 0x4d78d0 (GUESS 0.2): style 7, a picture button (the bitmap, or the wrapped text of the control's tag) in a frame of the bitmap array pba
void GuiButton::renderStyle7(GFXSurface *sfc, Point2I offset)
{
   if (bool(pba))
   {
      if (bool(bitmap))
      {
         Point2I at;
         at.set(offset.x + 2, offset.y + 1);
         if (bmpSize.x != 0 && bmpSize.y != 0)
            sfc->drawBitmap2d(bitmap, &at, &bmpSize);
         else
            sfc->drawBitmap2d(bitmap, &at);
      }
      else if (tag != 0)
      {
         if (bool(multiFont))
         {
            Vector<Int32> starts(5);
            Vector<Int32> lens(5);
            const char *txt = SimTagDictionary::getString(tag);
            wrapText(multiFont, txt, extent.x - 10, starts, lens);
            Int32 lineH = multiFont->getHeight();
            Point2I tp;
            tp.y = (extent.y - lineH * starts.size()) / 2 + offset.y - 5;
            for (int i = 0; i < starts.size(); i++)
            {
               tp.x = offset.x;
               char buf[256];
               strncpy(buf, txt + starts[i], lens[i]);
               buf[lens[i]] = 0;
               tp.x += (extent.x - multiFont->getStrWidth(buf)) >> 1;
               sfc->drawText_p(multiFont, &tp, buf);
               tp.y += lineH;
            }
         }
      }
      DWORD col;
      GFXBitmap *bm;
      if (root->getFirstResponder() == this)
      {
         col = 0xec;
         bm = pba->getBitmap(2);
      }
      else
      {
         col = 0xee;
         bm = pba->getBitmap(1);
      }
      RectI r;
      r.upperL.x = offset.x + 1;
      r.upperL.y = offset.y;
      r.lowerR.x = offset.x + extent.x - 3;
      r.lowerR.y = offset.y + extent.y - 2;
      sfc->drawRect2d(&r, col);
      Point2I a1, b1;
      a1.set(offset.x, offset.y + 3);
      b1.set(offset.x, offset.y + extent.y - 4);
      sfc->drawLine2d(&a1, &b1, col);
      Point2I a2, b2;
      a2.set(offset.x + extent.x - 2, offset.y + 4);
      b2.set(offset.x + extent.x - 2, offset.y + extent.y - 4);
      sfc->drawLine2d(&a2, &b2, col);
      sfc->drawBitmap2d(bm, &offset);
      Point2I at1;
      at1.set((offset.x + extent.x - 1) - bm->width, offset.y);
      sfc->drawBitmap2d(bm, &at1, GFX_FLIP_X);
      Point2I at2;
      at2.set(offset.x, (offset.y + extent.y - 1) - bm->height);
      sfc->drawBitmap2d(bm, &at2, GFX_FLIP_Y);
      Point2I at3;
      at3.set((offset.x + extent.x - 1) - bm->width, (offset.y + extent.y - 1) - bm->height);
      sfc->drawBitmap2d(bm, &at3, GFX_FLIP_XY);
   }
}

// 0x4d7e4c (GUESS 0.2): the default look (styles 3, 5.. and unknown ones): left and right cap, a line on top and bottom, a mark ("mount_size.pba")
// for the hotkey letters l / m / x, and the two text lines
void GuiButton::renderDefault(GFXSurface *sfc, Point2I offset)
{
   if (!bool(mountBma))
   {
      mountBma = SimResource::loadByName(manager, "mount_size.pba", true);
      for (int i = 0; i < mountBma->getCount(); i++)
         mountBma->getBitmap(i)->attribute |= 1;
   }
   bool focus = root->getFirstResponder() == this;
   DWORD col;
   GFXBitmap *bmL, *bmR;
   if (!active)
   {
      col = 0xf2;
      bmL = frames->getBitmap(12);
      bmR = frames->getBitmap(15);
   }
   else
   {
      col = 0xec;
      if (!focus)
         col = 0xef;
      int li = 14;
      if (!focus)
         li = 13;
      bmL = frames->getBitmap(li);
      int ri = 17;
      if (!focus)
         ri = 16;
      bmR = frames->getBitmap(ri);
   }
   sfc->drawBitmap2d(bmL, &offset);
   Point2I a, b;
   a.x = bmL->width + offset.x;
   a.y = offset.y;
   b.y = offset.y;
   b.x = ((offset.x + extent.x) - bmR->width) - 1;
   sfc->drawLine2d(&a, &b, col);
   a.y = a.y + extent.y - 1;
   b.y = b.y + extent.y - 1;
   sfc->drawLine2d(&a, &b, col);
   b.y = offset.y;
   sfc->drawBitmap2d(bmR, &b);
   if (keyText[0] != 0)
   {
      int k = 0;
      char c = keyText[0];
      if (c < 'm')
      {
         if (c == 'l' || c == 'L')
            k = 2;
         else if (c == 'M')
            k = 1;
         else if (c == 'X')
            k = 3;
      }
      else if (c == 'm')
         k = 1;
      else if (c == 'x')
         k = 3;
      GFXBitmap *mb = mountBma->getBitmap(k);
      Point2I at;
      at.x = bmL->width + offset.x + 2;
      at.y = ((bmL->height - mb->height) >> 1) + offset.y;
      sfc->drawBitmap2d(mb, &at);
      textLeft = 0x13;
      a.x = offset.x + textLeft - 4;
      a.y = offset.y + 1;
      b.x = offset.x + textLeft - 4;
      b.y = offset.y + extent.y - 2;
      if (col != 0xf2)
         col = 0xed;
      sfc->drawLine2d(&a, &b, col);
   }
   Resource<GFXFont> *rf;
   if (!active)
      rf = &hFontDisabled;
   else if (stateDepressed)
      rf = &hFontHL;
   else
      rf = &hFont;
   GFXFont *font = *rf;
   if (font)
   {
      if (keyText[0] == 0)
         textLeft = bmL->width * 2;
      Point2I tp;
      tp.x = offset.x + textLeft;
      tp.y = ((bmL->height - font->getHeight()) >> 1) + offset.y + textVPosDelta;
      sfc->drawText_p(font, &tp, text);
   }
   Resource<GFXFont> *rf2;
   if (!active)
      rf2 = &hLabelFontDis;
   else if (stateDepressed)
      rf2 = &hLabelFontHL;
   else
      rf2 = &hLabelFont;
   GFXFont *font2 = *rf2;
   if (font2 && labelText[0] != 0)
   {
      Point2I tp;
      tp.x = offset.x + textShift + bmL->width * 2 + bmL->width;
      tp.y = ((bmL->height - font2->getHeight()) >> 1) + offset.y + labelVDelta;
      sfc->drawText_p(font2, &tp, labelText);
   }
}

// 0x4d8410 (GUESS 0.2): styles 0, 1 and 2: a two-cap bitmap button with a frame, the text centred
void GuiButton::renderPlain(GFXSurface *sfc, Point2I offset)
{
   GFXBitmap *bm;
   switch (style)
   {
      case 2:
         if (!active)
            bm = frames->getBitmap(0);
         else
            bm = frames->getBitmap(this == root->getFirstResponder() ? (stateDepressed ? 3 : 2) : 1);
         break;
      case 0:
         if (!active)
            bm = frames->getBitmap(4);
         else
            bm = frames->getBitmap(this == root->getFirstResponder() ? (stateDepressed ? 7 : 6) : 5);
         break;
      default:
         if (!active)
            bm = frames->getBitmap(8);
         else
            bm = frames->getBitmap(this == root->getFirstResponder() ? (stateDepressed ? 11 : 10) : 9);
   }
   RectI r;
   r.lowerR.y = offset.y + extent.y - 1;
   r.upperL.x = bm->width + offset.x - 1;
   r.upperL.y = offset.y;
   r.lowerR.x = ((offset.x + extent.x) - bm->width) + 1;
   DWORD col;
   if (!active)
      col = 0xf3;
   else
   {
      col = 0xec;
      if (root->getFirstResponder() != this)
         col = 0xef;
   }
   sfc->drawRect2d(&r, col);
   r.upperL.x = r.upperL.x + 1;
   r.upperL.y = r.upperL.y + 1;
   r.lowerR.x = r.lowerR.x - 1;
   r.lowerR.y = r.lowerR.y - 1;
   sfc->drawRect2d_f(&r, 0xf4);
   sfc->drawBitmap2d(bm, &offset);
   Point2I at;
   at.x = (offset.x + extent.x - 1) - bm->width;
   at.y = offset.y;
   sfc->drawBitmap2d(bm, &at, GFX_FLIP_X);
   GFXFont *font;
   if (!active)
      font = hFontDisabled;
   else
   {
      Resource<GFXFont> *rf;
      if (stateDepressed)
         rf = &hFontHL;
      else
         rf = &hFont;
      font = *rf;
   }
   if (font)
   {
      Int32 w = font->getStrWidth(text);
      at.x = ((extent.x - w) >> 1) + offset.x;
      at.y = ((extent.y - font->getHeight()) >> 1) + offset.y + textVPosDelta;
      sfc->drawText_p(font, &at, text);
   }
}

// 0x4d87d0 (GUESS 0.3): the width the button wants: the text plus a check box (styles 4 and 8)
Int32 GuiButton::getTextWidth()
{
   switch (style)
   {
      case 4:
      case 8:
      {
         GFXBitmap *bm = frames->getBitmap(19);
         if (bm)
         {
            if (bool(hFont) && text != 0)
               return hFont->getStrWidth(text) + bm->width + 15;
         }
      }
   }
   return extent.x;
}

// 0x4d8878 (GUESS 0.3): the look of the button: size, fonts and (for some) the bitmaps
void GuiButton::setStyle(Int32 newStyle)
{
   style = newStyle;
   switch (newStyle)
   {
      case 8:
         textVPosDelta = -5;
         extent.y = frames->getBitmap(20)->height + 2;
         setFont(0x251df);
         setFontHL(0x251df);
         setFontDisabled(0x251e2);
         break;
      case 4:
         extent.y = frames->getBitmap(20)->height;
         setFont(0x24e15);
         setFontHL(0x24e15);
         setFontDisabled(0x24e18);
         break;
      case 3:
         extent.y = frames->getBitmap(12)->height;
         textVPosDelta = -3;
         setFont(0x24e15);
         setFontHL(0x24e14);
         setFontDisabled(0x24e18);
         labelVDelta = -5;
         setLabelFont(0x251df);
         setLabelFontHL(0x251de);
         setLabelFontDis(0x251e2);
         break;
      case 2:
         extent.y = frames->getBitmap(0)->height;
         textVPosDelta = -3;
         setFont(0x24e01);
         setFontHL(0x24e00);
         setFontDisabled(0x24e04);
         break;
      case 0:
         extent.y = frames->getBitmap(4)->height;
         textVPosDelta = -3;
         setFont(0x24e1f);
         setFontHL(0x24e1e);
         setFontDisabled(0x24e22);
         break;
      case 5:
         extent.x = frames->getBitmap(29)->width;
         extent.y = frames->getBitmap(29)->height;
         break;
      case 6:
         setPbaTag(pbaTag);
         if (bool(pba))
         {
            extent.x = pba->getBitmap(1)->width;
            extent.y = pba->getBitmap(1)->height;
         }
         break;
      case 7:
      {
         setBitmapTag(bmpTag, 0, 0);
         setPbaTag(0x29827);
         for (int i = 0; i < pba->getCount(); i++)
            pba->getBitmap(i)->attribute |= 1;
         if (bool(bitmap))
            bmpSize.set(extent.x - 3, extent.y - 3);
         break;
      }
      default:
         extent.y = frames->getBitmap(8)->height;
         textVPosDelta = -3;
         setFont(0x24e3d);
         setFontHL(0x24e3c);
         setFontDisabled(0x24e40);
         break;
   }
}

// 0x4d8db0 (GUESS 0.2): style 5, a plain checked / unchecked picture
void GuiButton::renderStyle5(GFXSurface *sfc, Point2I offset)
{
   GFXBitmap *bm;
   if (checked)
      bm = frames->getBitmap(this == root->getFirstResponder() ? 29 : 28);
   else
      bm = frames->getBitmap(this == root->getFirstResponder() ? 27 : 26);
   sfc->drawBitmap2d(bm, &offset);
}

// 0x4d8e80 (GUESS 0.2): styles 4 and 8, a check box with the text beside it
void GuiButton::renderCheck(GFXSurface *sfc, Point2I offset)
{
   GFXBitmap *bm;
   if (!active)
      bm = frames->getBitmap(checked ? 19 : 18);
   else if (checked)
      bm = frames->getBitmap(this == root->getFirstResponder() ? (stateDepressed ? 24 : 25) : 23);
   else
      bm = frames->getBitmap(this == root->getFirstResponder() ? (stateDepressed ? 21 : 22) : 20);
   sfc->drawBitmap2d(bm, &offset);
   GFXFont *font;
   if (!active)
      font = hFontDisabled;
   else
   {
      Resource<GFXFont> *rf;
      if (stateDepressed)
         rf = &hFontHL;
      else
         rf = &hFont;
      font = *rf;
   }
   if (font)
   {
      Point2I tp;
      tp.x = bm->width + offset.x + 10;
      tp.y = ((extent.y - font->getHeight()) >> 1) + offset.y + textVPosDelta;
      sfc->drawText_p(font, &tp, text);
   }
}

// 0x4d9068 (GUESS 0.3): the frame bitmaps (tag from the 2D pba pack of the manager's object 2); bit 1 of every attribute word is set
void GuiButton::loadFrames(Int32 tag)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(tag);
         frames = rm->load(name, true);
         if (bool(frames))
         {
            for (int i = 0; i < frames->getCount(); i++)
               frames->getBitmap(i)->attribute |= 1;
         }
      }
   }
}

// 0x4d914c (GUESS 0.3)
void GuiButton::setPbaTag(Int32 tag)
{
   if (manager)
   {
      pbaTag = tag;
      if (tag)
         loadPba(SimTagDictionary::getString(tag));
   }
}

// 0x4d9178 (GUESS 0.3)
void GuiButton::loadPba(const char *name)
{
   if (manager)
      pba = SimResource::loadByName(manager, name, true);
}

// 0x4d91a8 (slot 13)
bool GuiButton::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadFrames(0x29818);
   setStyle(style);
   multiFont = SimResource::loadByTag(manager, 0x251ec, true);
   return true;
}

// 0x4d9204 (slot 1)
Persistent::Base::Error GuiButton::write( StreamIO &sio, int version, int user )
{
   sio.write(textShift);
   if (style == 6)
      sio.write(pbaTag);
   else if (style == 7)
      sio.write(bmpTag);
   else
      sio.write(labelFont);
   sio.write(labelFontHL);
   sio.write(labelVDelta);
   sio.write(style);
   return Parent::write(sio, version, user);
}

// 0x4d92f0 (slot 0)
Persistent::Base::Error GuiButton::read( StreamIO &sio, int version, int user )
{
   sio.read(&textShift);
   sio.read(&labelFont);
   sio.read(&labelFontHL);
   sio.read(&labelVDelta);
   Int32 s;
   sio.read(&s);
   style = s;
   if (style == 6)
   {
      pbaTag = labelFont;
      labelFont = 0;
   }
   else if (style == 7)
   {
      bmpTag = labelFont;
      labelFont = 0;
   }
   return Parent::read(sio, version, user);
}

// 0x4d93bc (slot 11)
void GuiButton::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Int32 s;
   insp->readSimTagPairList(0x6225a, s);
   style = s;
   insp->read(0x10c8f2, NULL, NULL, NULL, labelFont);
   insp->read(0x10c8f3, NULL, NULL, NULL, labelFontHL);
   insp->read(0x10c919, NULL, NULL, NULL, labelFontDis);
   insp->read(0x10c8f4, NULL, NULL, NULL, labelTextTag);
   insp->read(0x10c8f5, labelText);
   insp->read(0x10c8f7, labelVDelta);
   insp->read(0x10c8f2, NULL, NULL, NULL, keyFont);
   insp->read(0x10c919, NULL, NULL, NULL, keyFontDis);
   insp->read(0x10c8f5, keyText);
   insp->read(0x10c8f7, keyVDelta);
   insp->read(0x10c8f2, textLeft);
   insp->read(0x10c8f2, textShift);
   insp->read(0x61a8b, NULL, NULL, NULL, pbaTag);
   insp->read(0x10c8ee, NULL, NULL, NULL, bmpTag);
   setLabelText(0);
   setLabelFont(labelFont);
   setLabelFontHL(labelFontHL);
   setLabelFontDis(labelFontDis);
   setKeyText(0);
   setKeyFont(keyFont);
   setKeyFontDis(keyFontDis);
   setStyle(style);
}

// 0x4d96b8 (slot 12)
void GuiButton::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   Int32 st = style;
   insp->writeSimTagPairList(0x6225a, st, 8, 0x6225b, 2, 0x6225c, 0, 0x6225d, 1, 0x62260, 3, 0x62261, 4, 0x62262, 5, 0x62263, 6, 0x62264, 7);
   insp->write(0x10c8f2, true, 150000, 159999, labelFont);
   insp->write(0x10c8f3, true, 150000, 159999, labelFontHL);
   insp->write(0x10c919, true, 150000, 159999, labelFontDis);
   insp->write(0x10c8f4, false, 130000, 139999, labelTextTag);
   insp->write(0x10c8f5, labelText);
   insp->write(0x10c8f7, labelVDelta);
   insp->write(0x10c8f2, true, 150000, 159999, keyFont);
   insp->write(0x10c919, true, 150000, 159999, keyFontDis);
   insp->write(0x10c8f5, keyText);
   insp->write(0x10c8f7, keyVDelta);
   insp->write(0x10c8f2, textLeft);
   insp->write(0x10c8f2, textShift);
   insp->write(0x61a8b, true, 170000, 179999, pbaTag);
   insp->write(0x10c8ee, true, 160000, 169999, bmpTag);
}

// 0x4d9a5c: the "2nd CD" button of the CD-check dialog
void Gui2ndCDButton::onAction()
{
   cdInfo.findCD(manager);
   if (message == 0x1adb1)
   {
      if ((cdInfo.f0 & cdInfo.type) == 0)
         return;
   }
   else
      cdInfo.f0 = 0;
   Redbook *rb = getRedbookObj();
   if (rb)
      rb->open((SimCanvas *)root);
   cdInfo.flag = false;
   flushSearchPath(Console->getVariable("$consoleWorld::appendedSearchPath"));
   onMessage(0, 0x1adb2);
}

};
