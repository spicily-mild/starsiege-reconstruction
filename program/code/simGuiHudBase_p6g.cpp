// Reconstruction (partial file p6g of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50ccac-0x50d174: HudSimpleText::write, read, inspectRead, inspectWrite, onRender). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50ccac (slot 1)
Persistent::Base::Error HudSimpleText::write(StreamIO &sio, int a, int b)
{
   for (int i = 0; i < 2; i++)
   {
      Int32 v0 = sets[i].fontTag;
      sio.write(4, &v0);
      Int32 v1 = sets[i].bitmapTag;
      sio.write(4, &v1);
      Int32 v2 = sets[i].setInt;
      sio.write(4, &v2);
      sio.write(8, &sets[i].size);
   }
   Int32 t = titleTag;
   sio.write(4, &t);
   return HudBaseCtrl::write(sio, a, b);
}

// 0x50cd70 (slot 0)
Persistent::Base::Error HudSimpleText::read(StreamIO &sio, int a, int b)
{
   for (int i = 0; i < 2; i++)
   {
      sio.read(&sets[i].fontTag);
      sio.read(&sets[i].bitmapTag);
      sio.read(&sets[i].setInt);
      sio.read(8, &sets[i].size);
   }
   sio.read(&titleTag);
   return HudBaseCtrl::read(sio, a, b);
}

// 0x50ce3c (slot 11)
void HudSimpleText::inspectRead(Inspect *insp)
{
   HudBaseCtrl::inspectRead(insp);
   insp->read(IDITG_TEXT_TAG, NULL, NULL, NULL, titleTag);
   for (int i = 0; i < 2; i++)
   {
      insp->readDivider();
      int des = 400020;
      if (i == 0)
         des--;
      insp->read(des);
      insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, sets[i].fontTag);
      insp->read(IDITG_HL_FONTNAME_TAT, NULL, NULL, NULL, sets[i].bitmapTag);
      insp->read(IDITG_TEXT_V_POS_DELTA, sets[i].setInt);
      insp->read(IDITG_EXTENT_DIM, sets[i].size);
   }
   loadSets();
   setTitle(titleTag);
}

// 0x50cf88 (slot 12)
void HudSimpleText::inspectWrite(Inspect *insp)
{
   HudBaseCtrl::inspectWrite(insp);
   insp->write(IDITG_TEXT_TAG, false, 130000, 139999, titleTag);
   for (int i = 0; i < 2; i++)
   {
      insp->writeDivider();
      int des = 400020;
      if (i == 0)
         des--;
      insp->write(des);
      insp->write(IDITG_FONTNAME_TAG, true, 150000, 159999, sets[i].fontTag);
      insp->write(IDITG_HL_FONTNAME_TAT, true, 150000, 159999, sets[i].bitmapTag);
      insp->write(IDITG_TEXT_V_POS_DELTA, sets[i].setInt);
      insp->write(IDITG_EXTENT_DIM, sets[i].size);
   }
}

// 0x50d0dc (slot 30)
void HudSimpleText::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if ((bool) sets[0].font)
   {
      if ((bool) sets[1].font)
         sfc->drawText_p(sets[hudMode].font, &offset, text);
   }
}

}
