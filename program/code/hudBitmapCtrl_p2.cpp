// Reconstruction (partial file p2 of hudBitmapCtrl.cpp, retail 1.000 0x50b4c4-0x50b858: hudSlot65, onRender, inspectWrite, inspectRead, write, read). See hudBitmapCtrl.cpp for the bounds and evidence.
#include "simAction.h"         // for their literals only: retail _DATA starts with ".sae .dtb .dtf" (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "hudBitmapCtrl_p.h"
#include <g_surfac.h>
#include <string.h>

namespace SimGui
{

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
