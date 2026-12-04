// Reconstruction (retail 1.000), Starsiege-only: part p9 of simGuiCombo.cpp, retail 0x4dca3c-0x4dd3b7 (GuiComboBox constructor, onMouseEnter,
// onRender, onAdd, setFont, setFontHL, openPopUpCtrl, closePopUpCtrl, getArrayCtrl) = the parts p8 + p4 + x1 in one object (163rd, 2026-12-04):
// the blocker of p5 (tables/blockers.csv) was the GuiComboBox vtable block 0x6d68e8 after p5's literals while the ctor part p8 came earlier in
// link order; one part holding the ctor, the literals and the vtable user lays them out as retail. Bodies copied unchanged from p8, p4 and x1.
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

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
      edge = frameBma->getBitmap(static_cast<Responder *>(this) == root->getFirstResponder() ? (stateDepressed ? 3 : 2) : 1);
      button = frameBma->getBitmap(static_cast<Responder *>(this) == root->getFirstResponder() ? (stateDepressed ? 7 : 6) : 5);
   }
   else
   {
      edge = frameBma->getBitmap(0);
      button = frameBma->getBitmap(4);
   }

   RectI r(edge->getWidth() + offset.x - 1, offset.y,
           offset.x + extent.x - edge->getWidth() - button->getWidth() + 1, offset.y + extent.y - 1);
   Int32 lineColor;
   if (active)
   {
      if (root->getFirstResponder() == this)
         lineColor = activeLineColor;
      else
         lineColor = hotLineColor;
   }
   else
      lineColor = idleLineColor;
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

   if (strlen(text) != 0)
   {
      Resource<GFXFont> *fontRes = active ? (stateDepressed ? &hFontHL : &hFont) : &hFontDisabled;
      GFXFont *font = *fontRes;
      if (font)
      {
         Int32 w = font->getStrWidth(text);
         Point2I at((extent.x - edge->getWidth() - edge->getWidth() - button->getWidth() - w) >> 1, textVPosDelta);
         at += offset;
         at.x += edge->getWidth();
         Int32 left = offset.x + edge->getWidth();
         if (at.x < left)
            at.x = left;
         RectI clip;
         clip.upperL = updateRect.fMin;
         clip.lowerR = updateRect.fMax;
         clip.lowerR.x -= 1;
         clip.lowerR.y -= 1;
         RectI box(left, offset.y, offset.x + extent.x - edge->getWidth() - button->getWidth() - 1, offset.y + extent.y);
         if (rectClip(&box, &clip))
            *sfc->getClipRect() = box;
         sfc->drawText_p(font, &at, text);
      }
   }
   else
   {
      if (bool(hFontEmpty) && helpTag != 0)
      {
         const char *hint = SimTagDictionary::getString(manager, helpTag);
         if (hint)
         {
            Int32 w = hFontEmpty->getStrWidth(hint);
            Point2I at((extent.x - edge->getWidth() - edge->getWidth() - button->getWidth() - w) >> 1, textVPosDelta);
            at += offset;
            at.x += edge->getWidth();
            sfc->drawText_p(hFontEmpty, &at, hint);
         }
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

}; // namespace SimGui
