// Reconstruction (partial file m7 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x5129b8-0x512a78: HudMapView::read). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x5129b8 (slot 0): ten dwords read and dropped, then Control::read
Persistent::Base::Error HudMapView::read(StreamIO &sio, int a, int b)
{
   Int32 v;
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   return Parent::read(sio, a, b);
}

}
