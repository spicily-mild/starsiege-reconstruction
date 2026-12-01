// Reconstruction (partial file p1 of FearGuiBitmapCtrl.cpp, retail 1.000 0x4be0e8-0x4be2c8: remapPalette, setBitmap(), setBitmap(name); 480 B, no _DATA).
// Constructor 0x4be084 and destructor 0x4be0b4 wait for the whole class (C30, vtable); inspectRead 0x4be2c8 is not writable (private Inspect::_read, see FearGuiBitmapCtrl.cpp).
#include "fearGuiBitmapCtrl_p.h"
#include "simGame.h"
#include "simWorld.h"

namespace SimGui
{

// 0x4be0e8
void GuiBitmapCtrl::remapPalette(Resource<GFXBitmap> bmp)
{
   Resource<GFXPalette> pal;
   if (bmp->pPalette)
   {
      pal = SimGame::get()->getWorld(SimGame::CLIENT)->getPalette();
      bmp->paletteIndex = 0xFFFFFFFF;
      for (int i = palLo; i <= palHi; i++)
      {
         pal->palette[0].color[i].peRed = bmp->pPalette->palette[0].color[i].peRed;
         pal->palette[0].color[i].peGreen = bmp->pPalette->palette[0].color[i].peGreen;
         pal->palette[0].color[i].peBlue = bmp->pPalette->palette[0].color[i].peBlue;
      }
      SimGame::get()->getWorld(SimGame::CLIENT)->setPalette(pal, -1);
      pal->notePaletteChanged();
   }
}

// 0x4be1f0
void GuiBitmapCtrl::setBitmap()
{
   Parent::setBitmap();
   if ((bool) hBmp)
      remapPalette(hBmp);
}

// 0x4be240
void GuiBitmapCtrl::setBitmap(const char *name)
{
   Parent::setBitmap(name);
   Resource<GFXBitmap> b = SimResource::loadByName(manager, name, true);
   if ((bool) b)
   {
      remapPalette(b);
      b.unlock();
   }
}

}
