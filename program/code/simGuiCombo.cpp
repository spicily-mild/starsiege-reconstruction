// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiComboTextList, SimGui::GuiComboPopUp and SimGui::GuiComboBox, the Starsiege
// drop-down list (retail 0x4dc020-0x4dd7c3). Layout and names: guiCombo_p.h (names GUESSES 0.4, from the Tribes ComboBox / ComboPopUp of
// tribes/darkstar/SimGui/code/simGuiComboBox.cpp; the Starsiege version draws a bitmap frame and has no AssertFatal, no console variable).
// Bounds (evidence, recon/notes/reports/combo_2026-11-26.md):
//   start 0x4dc020: the first function is GuiComboTextList::onAdd (vtable slot 13); 0x4dbfd0-0x4dc01f are ten 8-byte Responder thunks of the
//     previous file (their targets lie before 0x4dbfd0), so the file starts right after them.
//   end 0x4dd7c3: the last 8-byte thunk of GuiComboPopUp's Responder vtable is 0x4dd7bc-0x4dd7c3; 0x4dd7c4 is the constructor of
//     SimGui::GuiSlider (vtable 0x6d6db8, a vtable user of its own, followed by GuiSlider's onAdd 0x4dd854 and its other functions): another file.
//   Inside: constructors of GuiComboPopUp (0x4dc22c) and GuiComboBox (0x4dca3c), their members, the three Responder thunk runs (0x4dd568-0x4dd5b7 ComboBox,
//     0x4dd6bc-0x4dd70b ComboTextList, 0x4dd7ac-0x4dd7c3 ComboPopUp), the type-descriptor blocks (0x4dd5b8, 0x4dd70c) and the destructors of
//     GuiComboTextList (0x4dd624) and GuiComboPopUp (0x4dd774). GuiComboBox's destructor is 0x4cde78 (another file).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dc020 (slot 13)
bool GuiComboTextList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   textVPosDelta = -2;
   return true;
}

// 0x4dc040 (slot 66)
void GuiComboTextList::vfunc_68(Entry &entry)
{
   Parent::vfunc_68(entry);
}

// 0x4dc048 (GUESS name)
void GuiComboTextList::setLastEntryData(void *data)
{
   if (getNumEntries() > 0)
   {
      int last = getNumEntries() - 1;
      textList[last].data = data;
   }
}

// 0x4dc074 (GUESS name)
void *GuiComboTextList::getSelectedData()
{
   if (selectedRow > 0)
      return textList[selectedRow].data;
   return 0;
}

// 0x4dc090 (slot 30): the list rows; the text starts 13 pixels in
void GuiComboTextList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (textList.size() != 0)
   {
      extent.y = getNumEntries() * cellHeight;
      int bottomEdge = updateRect.fMax.y - offset.y;
      int topEdge = updateRect.fMin.y - offset.y;
      int firstRow = topEdge / cellHeight;
      int lastRow = bottomEdge / cellHeight;
      if (textList.size() <= firstRow)
         firstRow = textList.size() - 1;
      if (textList.size() <= lastRow)
         lastRow = textList.size() - 1;

      Point2I cur = offset;
      cur.y += firstRow * cellHeight;

      for (int row = firstRow; row <= lastRow; row ++)
      {
         Point2I textPt(cur.x + 13, cur.y + textVPosDelta + 4);
         if (row == selectedRow)
         {
            if (bool(hFontHL) && textList[row].text)
               sfc->drawText_p(hFontHL, &textPt, textList[row].text);
         }
         else
         {
            if (bool(hFont) && textList[row].text)
               sfc->drawText_p(hFont, &textPt, textList[row].text);
         }
         cur.y += cellHeight;
      }
   }
}

// 0x4dc22c
GuiComboPopUp::GuiComboPopUp(GuiComboBox *_parentCb)
{
   parentCb = _parentCb;
   ac = NULL;
   sc = NULL;
   dropsDown = 1;
   pbaTag = 0x29811;
   bitmapTag = 0x27132;
   fillColor = 0xf0;
   lineColor = 0xef;
}

// 0x4dc2a0: the Tribes setDim with the list's row height, and the height cut to whole rows
void GuiComboPopUp::setDim(Int32 w, Int32 hMin, Int32 hMax)
{
   if (sc && ac)
   {
      Int32 rows = hMax / ac->scroll_Line_V();
      if (rows != 0)
         hMax = ac->scroll_Line_V() * rows + 2;
      sc->extent.set(w, hMax);
      dim.set(w, hMax);
      sc->onWake();

      RectI viewRect(0, 0, sc->getScrollContentCtrl()->extent.x - 1, sc->getScrollContentCtrl()->extent.y - 1);
      Int32 borderLen = hMax - viewRect.len_y() + 1;
      Int32 maxTlLen = ac->scroll_Line_V() * ac->getNumEntries() + borderLen;
      if (maxTlLen < hMin)
         maxTlLen = hMin;
      if (maxTlLen < hMax)
      {
         sc->extent.y = maxTlLen;
         sc->onWake();
         dim.y = maxTlLen;
      }
      ac->extent.x = viewRect.len_x();
   }
}

// 0x4dc3dc
void GuiComboPopUp::getDim(Point2I &p)
{
   p = dim;
}

// 0x4dc3f0 (twin ComboPopUp_g::setPos, job03, SAME-SHAPE)
void GuiComboPopUp::setPos(Int32 x, Int32 y)
{
   if (sc)
      sc->position.set(x, y);
   setUpdate();
}

// 0x4dc410 (slot 43; twin ComboPopUp_g::onPreRender, job03)
void GuiComboPopUp::onPreRender()
{
   if (sc)
   {
      Point2I pos = sc->position;
      pos.x -= 3;
      pos.y -= 3;
      Point2I ext = sc->extent;
      ext.x += 6;
      ext.y += 6;
      setUpdateRegion(pos, ext);
   }
}

// 0x4dc488 (slot 30): the frame round the list, drawn open downward (dropsDown) or upward, with the frame bitmap in two corners
void GuiComboPopUp::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (sc)
   {
      sfc->setFillMode(GFX_FILL_CONSTANT);
      sfc->setHazeSource(GFX_HAZE_NONE);
      sfc->setShadeSource(GFX_SHADE_NONE);
      sfc->setAlphaSource(GFX_ALPHA_NONE);

      RectI r;
      Int32 top = sc->position.y;
      r.upperL.x = sc->position.x;
      Int32 topOut = top - 3;
      r.lowerR.x = sc->position.x + sc->extent.x;
      Int32 rightOut = r.lowerR.x + 3;
      r.lowerR.y = sc->position.y + sc->extent.y;
      RectI *clip = sfc->getClipRect();
      clip->upperL.x = r.upperL.x - 3;
      clip->upperL.y = topOut;
      clip->lowerR.x = rightOut;
      clip->lowerR.y = r.lowerR.y + 2;
      r.upperL.x -= 2;
      r.upperL.y = top - 2;
      r.lowerR.x += 1;
      if (dropsDown == 1)
         r.upperL.y = top - 3;
      else
         r.lowerR.y += 1;
      sfc->drawRect2d_f(&r, fillColor);

      Point2I a, b, c, d, e, f;
      b.x = r.upperL.x - 1;
      f.x = r.lowerR.x + 1;
      if (dropsDown == 1)
      {
         Int32 bottom1 = r.lowerR.y + 1;
         a.y = r.upperL.y;
         b.y = r.lowerR.y - 1;
         c.x = r.upperL.x + 1;
         d.x = r.lowerR.x - 1;
         e.y = r.lowerR.y - 1;
         r.lowerR.y = bottom1;
         c.y = bottom1;
         d.y = bottom1;
      }
      else
      {
         c.y = r.upperL.y - 1;
         a.y = r.lowerR.y;
         e.y = r.upperL.y + 1;
         b.y = r.upperL.y + 1;
         r.upperL.y = c.y;
         d.y = c.y;
      }
      a.x = b.x;
      e.x = f.x;
      f.y = a.y;
      sfc->drawLine2d(&a, &b, lineColor);
      sfc->drawLine2d(&c, &d, lineColor);
      sfc->drawLine2d(&e, &f, lineColor);

      if (dropsDown == 1)
      {
         Point2I at(b.x, r.lowerR.y - frameBmp->getHeight() + 1);
         sfc->drawBitmap2d(frameBmp, &at);
         at.x = f.x - frameBmp->getWidth() + 1;
         sfc->drawBitmap2d(frameBmp, &at, GFX_FLIP_X);
      }
      else
      {
         Point2I at(b.x, r.upperL.y);
         sfc->drawBitmap2d(frameBmp, &at, GFX_FLIP_Y);
         at.x = f.x - frameBmp->getWidth() + 1;
         sfc->drawBitmap2d(frameBmp, &at, GFX_FLIP_XY);
      }
   }
   renderChildControls(sfc, offset, updateRect);
}

// 0x4dc884 (Responder; the retail slot is a Responder one, which of them is a GUESS)
void GuiComboPopUp::onMouseDown(const Event &)
{
   if (parentCb)
      parentCb->closePopUpCtrl();
}

// 0x4dc898 (Responder onMessage)
DWORD GuiComboPopUp::onMessage(SimObject *, DWORD msg)
{
   if (parentCb)
      parentCb->closePopUpCtrl();
   return msg;
}

// 0x4dc8b0 (slot 14)
void GuiComboPopUp::onRemove()
{
   parentCb = NULL;
   Parent::onRemove();
}

// 0x4dc8c0 (slot 18; twin ComboPopUp_4dc8c0.cpp in the relink, same code)
void GuiComboPopUp::onDeleteNotify(SimObject *object)
{
   if (object == parentCb)
      parentCb = NULL;
   if (object == ac)
      ac = NULL;
   if (object == sc)
      sc = NULL;
   Parent::onDeleteNotify(object);
}

// 0x4dc8fc (slot 13)
bool GuiComboPopUp::onAdd()
{
   if (!Parent::onAdd())
      return false;

   deleteNotify(parentCb);

   sc = new GuiScrollCtrl();
   sc->forceVScrollBar = ScrollCtrl::ScrollBarAlwaysOn;
   sc->forceHScrollBar = ScrollCtrl::ScrollBarAlwaysOff;
   sc->willFirstRespond = false;
   manager->addObject(sc);
   sc->pbaTag = pbaTag;
   sc->loadBitmapArray();
   addObject(sc);

   frameBmp = SimResource::loadByTag(manager, bitmapTag, true);
   frameBmp->attribute |= BMA_TRANSPARENT;

   ac = new GuiComboTextList();
   manager->addObject(ac);
   sc->addObject(ac);
   ac->message = 0x222de;
   ac->noDuplicates = true;
   return true;
}

// 0x4dca3c
GuiComboBox::GuiComboBox()
{
   onSelectedCursorTag = 0x224d6;
   frameTag = 0x29817;
   active = true;
   popUpActive = false;
   activeLineColor = 0xec;
   hotLineColor = 0xee;
   idleLineColor = 0xf2;
   activeFillColor = 0xf0;
   idleFillColor = 0xf4;
   fontNameTag = 0x251df;
   fontNameTagHL = 0x251de;
   textVPosDelta = 0;
   popUpCtrl = 0;
}

// 0x4dcae4 (slot 67; the Responder onMouseEnter): a click sound when the box is active
void GuiComboBox::onMouseEnter(const Event &event)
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

// 0x4dcb1c (slot 30)
void GuiComboBox::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   GFXBitmap *edge;
   GFXBitmap *button;
   if (active)
   {
      GFXBitmapArray *bma = frameBma.operator->();
      int idx;
      if (static_cast<Responder *>(this) == root->getFirstResponder())
      {
         idx = 3;
         if (!stateDepressed)
            idx = 2;
      }
      else
         idx = 1;
      edge = bma->getBitmap(idx);
      bma = frameBma.operator->();
      int idx2;
      if (static_cast<Responder *>(this) == root->getFirstResponder())
      {
         idx2 = 7;
         if (!stateDepressed)
            idx2 = 6;
      }
      else
         idx2 = 5;
      button = bma->getBitmap(idx2);
   }
   else
   {
      edge = frameBma->getBitmap(0);
      button = frameBma->getBitmap(4);
   }

   RectI r(edge->getWidth() + offset.x - 1, offset.y,
           offset.x + extent.x - edge->getWidth() - button->getWidth() + 1, offset.y + extent.y - 1);
   Int32 lineColor;
   if (!active)
      lineColor = idleLineColor;
   else if (root->getFirstResponder() == this)
      lineColor = activeLineColor;
   else
      lineColor = hotLineColor;
   sfc->drawRect2d(&r, lineColor);
   r.upperL.x += 1;
   r.upperL.y += 1;
   r.lowerR.x -= 1;
   r.lowerR.y -= 1;
   sfc->drawRect2d_f(&r, active ? activeFillColor : idleFillColor);

   sfc->drawBitmap2d(edge, &offset);
   Point2I pt(offset.x + extent.x - 1 - edge->getWidth(), offset.y);
   sfc->drawBitmap2d(edge, &pt, GFX_FLIP_X);
   pt.x -= button->getWidth();
   sfc->drawBitmap2d(button, &pt);

   if (strlen(text) == 0)
   {
      if (bool(hFontEmpty) && helpTag != 0)
      {
         const char *hint = SimTagDictionary::getString(manager, helpTag);
         if (hint)
         {
            Int32 w = hFontEmpty->getStrWidth(hint);
            Int32 x = (extent.x - edge->getWidth() - edge->getWidth() - button->getWidth() - w) >> 1;
            Point2I at(x + offset.x + edge->getWidth(), textVPosDelta + offset.y);
            sfc->drawText_p(hFontEmpty, &at, hint);
         }
      }
   }
   else
   {
      GFXFont *font;
      if (!active)
         font = hFontDisabled;
      else if (!stateDepressed)
         font = hFont;
      else
         font = hFontHL;
      if (font)
      {
         Int32 w = font->getStrWidth(text);
         Int32 x = (extent.x - edge->getWidth() - edge->getWidth() - button->getWidth() - w) >> 1;
         Point2I at(x + offset.x + edge->getWidth(), textVPosDelta + offset.y);
         Int32 left = offset.x + edge->getWidth();
         if (at.x < left)
            at.x = left;
         RectI clip(&updateRect.fMin, &updateRect.fMax);
         clip.lowerR.x -= 1;
         clip.lowerR.y -= 1;
         RectI box(left, offset.y, offset.x + extent.x - edge->getWidth() - button->getWidth() - 1, offset.y + extent.y);
         if (rectClip(&box, &clip))
            *sfc->getClipRect() = box;
         sfc->drawText_p(font, &at, text);
      }
   }
}

// 0x4dd05c (slot 13)
bool GuiComboBox::onAdd()
{
   if (!Parent::onAdd())
      return false;
   popUpCtrl = createPopUp();
   popUpCtrl->flags.clear(DeleteOnLoseContent);
   manager->addObject(popUpCtrl);
   deleteNotify(popUpCtrl);
   alignment = CenterJustify;
   loadBitmaps(frameTag);
   if (bool(frameBma))
      extent.y = frameBma->getBitmap(0)->height;
   getArrayCtrl()->setFont(fontNameTag);
   getArrayCtrl()->setFontHL(fontNameTagHL);
   getArrayCtrl()->onWake();
   hFontEmpty = SimResource::loadByTag(manager, 0x251e2, true);
   return true;
}

// 0x4dd180 (slot 62)
void GuiComboBox::setFont(Int32 tag)
{
   Parent::setFont(tag);
   if (popUpCtrl)
      getArrayCtrl()->setFont(fontNameTag);
}

// 0x4dd1ac (slot 63)
void GuiComboBox::setFontHL(Int32 tag)
{
   Parent::setFontHL(tag);
   if (popUpCtrl)
      getArrayCtrl()->setFontHL(fontNameTag);
}

// 0x4dd1d8: the drop-down opens below the box, or above it when fewer than 128 pixels are left under it
void GuiComboBox::openPopUpCtrl()
{
   root->mouseUnlock();
   if (popUpCtrl)
   {
      GWCanvas *canvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
      Point2I size = canvas->getClientSize();
      bool fitsBelow = true;
      Point2I global = localToGlobalCoord(Point2I(0, 0));
      if (global.y + extent.y + 0x80 > size.y)
         fitsBelow = false;
      if (fitsBelow)
      {
         popUpCtrl->dropsDown = 1;
         popUpCtrl->setPos(global.x + 7, global.y + extent.y + 3);
         popUpCtrl->setDim(extent.x - 15, 100, size.y - 28 - global.y - extent.y);
      }
      else
      {
         popUpCtrl->dropsDown = 0;
         popUpCtrl->setDim(extent.x - 15, 100, global.y - 27);
         Point2I d;
         popUpCtrl->getDim(d);
         popUpCtrl->setPos(global.x + 7, global.y - d.y - 2);
      }
      root->pushDialogControl(popUpCtrl, 0);
      root->tabNext();
      popUpActive = true;
   }
}

// 0x4dd34c
void GuiComboBox::closePopUpCtrl()
{
   root->mouseUnlock();
   if (popUpCtrl == root->getTopDialog())
   {
      updateFromArrayCtrl();
      root->popDialogControl();
      root->makeFirstResponder(this);
      popUpActive = false;
      Responder::onMessage(this, message);
   }
}

// 0x4dd3a8
GuiComboTextList *GuiComboBox::getArrayCtrl()
{
   return popUpCtrl->ac;
}

// 0x4dd3b8 (twin ComboBox_g::updateFromArrayCtrl, job03, in the relink as ComboBox_g_4dd3b8.cpp)
void GuiComboBox::updateFromArrayCtrl()
{
   setText(popUpCtrl->ac->getSelectedText());
}

// 0x4dd3dc (same shape as GuiTextEdit::loadBitmaps 0x4e2b44)
void GuiComboBox::loadBitmaps(Int32 tag)
{
   if (manager)
   {
      ResourceManager *res = SimResource::get(manager);
      if (res)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         frameBma = res->load(name, true);
         for (int i = 0; i < 8; i++)
            frameBma->getBitmap(i)->attribute |= 1;
      }
   }
}

// 0x4dd49c (slot 14; in part p6 since 2026-12-02, was the twin ComboBox_4dd49c.cpp)
void GuiComboBox::onRemove()
{
   if (popUpCtrl)
      manager->deleteObject(popUpCtrl);
   Parent::onRemove();
}

// 0x4dd4bc (slot 18; in part p6 since 2026-12-02, was the twin ComboBox_4dd49c.cpp)
void GuiComboBox::onDeleteNotify(SimObject *object)
{
   if (object == popUpCtrl)
   {
      clearNotify(popUpCtrl);
      popUpCtrl = NULL;
   }
   Parent::onDeleteNotify(object);
}

// 0x4dd4ec (slot 52)
void GuiComboBox::onAction()
{
   openPopUpCtrl();
}

// 0x4dd4f4 (Responder onKeyDown): Escape and Up close the list through the box's message
void GuiComboPopUp::onKeyDown(const Event &event)
{
   switch (event.diKeyCode)
   {
      case DIK_UP:
         if ((event.modifier & 0x30) != 0)
         {
            static_cast<Responder *>(parentCb)->onMessage(this, 0x1adb1);
            return;
         }
      case DIK_ESCAPE:
         static_cast<Responder *>(parentCb)->onMessage(this, 0x1adb2);
         return;
      default:
         Responder::onKeyDown(event);
         return;
   }
}

// 0x4dd540 (slot 66)
GuiComboPopUp *GuiComboBox::createPopUp()
{
   return new GuiComboPopUp(this);
}

};
