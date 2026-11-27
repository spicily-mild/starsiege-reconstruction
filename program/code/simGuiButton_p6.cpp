// Reconstruction (retail 1.000), Starsiege-only: part p6 of simGuiButton.cpp, retail 0x4d8db0-0x4d9ad8 (renderStyle5 .. Gui2ndCDButton::onAction, 12 functions; data: "$consoleWorld::appendedSearchPath" 0x6d5f9e-0x6d5fbf).
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.
#include <string.h>
#include "guiButton_p.h"
#include "redbook.h"
#include "simCanvas.h"
#include "netStats_p.h"
#include "simGuiTextWrap.h"

namespace SimGui
{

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
