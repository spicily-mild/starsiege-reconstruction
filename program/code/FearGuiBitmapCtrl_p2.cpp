// Reconstruction (partial file p2 of FearGuiBitmapCtrl.cpp, retail 1.000 0x4be3f0-0x4be44c: write, 92 B, no _DATA). See FearGuiBitmapCtrl.cpp for the bounds.
#include "fearGuiBitmapCtrl_p.h"
#include "simGame.h"
#include "simWorld.h"

namespace SimGui
{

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
