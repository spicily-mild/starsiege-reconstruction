// Reconstruction (retail 1.000 0x50b31c-0x50b8a0, 10 functions + 9 compiler-made Responder thunks 0x50b858-0x50b898; Starsiege-only
// class SimGui::HudBitmapCtrl, RTTI 508 B; file name hudBitmapCtrl.cpp is a GUESS 0.3). Names GUESSES, see include/hudBitmapCtrl_p.h.
// Bounds: before 0x50b31c the HudTitleWin file ends with its own Responder thunks 0x50b2cc-0x50b314 (simGuiHudTitleWin.cpp); 0x50b31c is this
// class's constructor (vtable 0x6dcd68). The 8-byte thunks 0x50b858-0x50b898 (this+-0x6c, base Responder methods) are the end marker; 0x50b8a0 is
// the constructor of the next class (vtable 0x6dcec8; brief: HudCloseBox) = the next file. _DATA 0x6dcd40ish: ".sae .dtb .dtf" (C38), "IDBMP_*" x2, ends 0x6dcd5b.
// Tribes relative: BitmapCtrl::setBitmap/inspectWrite (simGuiBitmapCtrl.cpp).
#include "simAction.h"         // for their literals only: retail _DATA starts with ".sae .dtb .dtf" (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "hudBitmapCtrl_p.h"
#include <g_surfac.h>
#include <string.h>

namespace SimGui
{

// 0x50b31c
HudBitmapCtrl::HudBitmapCtrl()
{
   shown = true;
   bmpTag[0] = 0;
   bmpTag[1] = 0;
}

// 0x50b36c (slot 13)
bool HudBitmapCtrl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadBitmaps();
   return true;
}

// 0x50b38c
void HudBitmapCtrl::setBitmapTag(Int32 tag, Int32 i)
{
   bmpTag[i] = tag;
   loadBitmaps();
}

// 0x50b39c
void HudBitmapCtrl::loadBitmaps()
{
   ResourceManager *rm = SimResource::get(manager);
   if (bmpTag[0])
   {
      const char *name = SimTagDictionary::getString(manager, bmpTag[0]);
      Resource<GFXBitmap> *r = &bmp[0];
      *r = rm->load(name, true);
      if ((bool) bmp[0])
         bmp[0]->attribute |= 1;
   }
   if (bmpTag[1])
   {
      const char *name = SimTagDictionary::getString(manager, bmpTag[1]);
      Resource<GFXBitmap> &r = bmp[1];
      r = rm->load(name, true);
      if ((bool) r)
         bmp[1]->attribute |= 1;
   }
   hudSlot65(hudMode);
   hudSlot63(hudScale);
}

// 0x50b4c4 (slot 65)
void HudBitmapCtrl::hudSlot65(int p)
{
   HudBaseCtrl::hudSlot65(p);
   if ((bool) bmp[hudMode])
   {
      extent.set(bmp[hudMode]->width, bmp[hudMode]->height);
   }
}

// 0x50b524 (slot 30)
void HudBitmapCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (shown)
   {
      if ((bool) bmp[hudMode])
      {
         sfc->setHazeSource(GFX_HAZE_NONE);
         sfc->setShadeSource(GFX_SHADE_NONE);
         sfc->setAlphaSource(GFX_ALPHA_NONE);
         sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
         sfc->setConstantAlpha(0.7f);
         sfc->drawBitmap2d(bmp[hudMode], &offset, GFX_FLIP_NONE);
      }
   }
}

// 0x50b5d8 (slot 12)
void HudBitmapCtrl::inspectWrite(Inspect *insp)
{
   HudBaseCtrl::inspectWrite(insp);
   insp->write(400032, true, "IDBMP_*", bmpTag[0]);
   insp->write(400033, true, "IDBMP_*", bmpTag[1]);
   insp->write(400034, hudScale);
}

// 0x50b6b8 (slot 11)
void HudBitmapCtrl::inspectRead(Inspect *insp)
{
   HudBaseCtrl::inspectRead(insp);
   insp->read(400032, NULL, NULL, bmpTag[0]);
   insp->read(400033, NULL, NULL, bmpTag[1]);
   insp->read(400034, hudScale);
   loadBitmaps();
}

// 0x50b754 (slot 1)
Persistent::Base::Error HudBitmapCtrl::write(StreamIO &sio, int a, int b)
{
   Int32 v0 = *(Int32 *) &hudScale.x;
   sio.write(4, &v0);
   Int32 v1 = *(Int32 *) &hudScale.y;
   sio.write(4, &v1);
   Int32 v2 = bmpTag[0];
   sio.write(4, &v2);
   Int32 v3 = bmpTag[1];
   sio.write(4, &v3);
   return HudBaseCtrl::write(sio, a, b);
}

// 0x50b7e0 (slot 0)
Persistent::Base::Error HudBitmapCtrl::read(StreamIO &sio, int a, int b)
{
   float *p0 = &hudScale.x;
   sio.read(4, p0);
   float *p1 = &hudScale.y;
   sio.read(4, p1);
   Int32 *p2 = &bmpTag[0];
   sio.read(4, p2);
   Int32 *p3 = &bmpTag[1];
   sio.read(4, p3);
   return HudBaseCtrl::read(sio, a, b);
}

}
