// Reconstruction (retail 1.000), Starsiege-only: part p5 of simGuiCombo.cpp, retail 0x4dd05c-0x4dd3b7 (GuiComboBox::onAdd, setFont, setFontHL, openPopUpCtrl, closePopUpCtrl, getArrayCtrl).
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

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

};
