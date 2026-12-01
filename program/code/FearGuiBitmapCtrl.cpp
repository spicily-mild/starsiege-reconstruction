// Reconstruction (retail 1.000 0x4be084-0x4be44c code, 9 functions; class SimGui::GuiBitmapCtrl, RTTI 0x4be44c; file name FearGuiBitmapCtrl.cpp
// is the Tribes name, a GUESS 0.3 for the retail file). Starting point: tribes/program/code/FearGuiBitmapCtrl.cpp (FearGui::FGBitmapCtrl: alpha
// constant, onRender, inspect/read/write of one float). Retail 1.000 shares only the shape (read/write/inspect of the added members, a bitmap
// control subclass, DECLARE_PERSISTENT); the retail class has a palette colour range instead of the alpha and no onRender.
// Bounds: 0x4bdbdc-0x4be084 hold other classes (a Timer helper set 0x4bdbdc-0x4bdc3c, thunks 0x4bdcc4-0x4bdd3c, ~Control dtors of other
// classes 0x4bddb0 ..); 0x4be084 is this class's constructor (vtable 0x6cce48, first vtable user). The code ends at 0x4be44c, where the
// RTTI/type descriptors (name string "SimGui::GuiBitmapCtrl") and the 8-byte Responder thunks 0x4be4ac-0x4be4e4 (compiler made) follow;
// 0x4be558 is the next file's (simGuiBulletSimpleText.cpp). No literals of its own in _DATA (inspect ids only).
// Twin: 0x4be338 inspectWrite and 0x4be3a0 read are swapped as recon/twins/int/code/GuiBitmapCtrl_4be338.cpp (drop that line when this file's part takes them).
#include "fearGuiBitmapCtrl_p.h"
#include "simGame.h"
#include "simWorld.h"

namespace SimGui
{

// 0x4be084
GuiBitmapCtrl::GuiBitmapCtrl()
{
   palLo = 0;
   palHi = 0x100;
}

// 0x4be0b4 (slot 7)
GuiBitmapCtrl::~GuiBitmapCtrl()
{
}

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

// 0x4be2c8 (slot 11) inspectRead and 0x4be338 (slot 12) inspectWrite are NOT written here: retail reads/writes the colour range with
// Inspect::_read/_write (type 3, size 8, ids 0x62267/0x62268, a {0, value} pair each), and Inspect::_read/_write are private in
// tribes/darkstar/Sim/inc/inspect.h (HEADER REQUEST: a public range overload, or friend access). Shape, from retail (Ghidra 0x4be2c8):
//   inspectRead:  Parent::inspectRead(insp); _read(3, 0x62267, 8, lo); _read(3, 0x62268, 8, hi);
//                 if (lo[1] >= 0 && hi[0] <= 0x100 && hi[0] >= lo[1]) { palLo = lo[1]; palHi = hi[0]; }   (indices as the stack shows)
//   inspectWrite: Parent::inspectWrite(insp); _write(3, 0x62267, 8, {0, palLo}); _write(3, 0x62268, 8, {0, palHi});   (twin 0x4be338)
// The two virtuals are declared in the header and left undefined, so this object compiles with their vtable slots unresolved.

// 0x4be3a0 (slot 0)
Persistent::Base::Error GuiBitmapCtrl::read(StreamIO &sio, int a, int b)
{
   sio.read(4, &palLo);
   sio.read(4, &palHi);
   return Parent::read(sio, a, b);
}

// 0x4be3f0 (slot 1)
Persistent::Base::Error GuiBitmapCtrl::write(StreamIO &sio, int a, int b)
{
   Int32 v0 = palLo;
   sio.write(4, &v0);
   Int32 v1 = palHi;
   sio.write(4, &v1);
   return Parent::write(sio, a, b);
}

}
