// Reconstruction (partial file of the HudBaseCtrl / HudSimpleText file, retail 1.000 0x5128d4-0x5129b8: HudMapView::write). 153rd run wf_hudbase_b.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x5128d4 (slot 1): ten zero dwords written, then Control::write
Persistent::Base::Error HudMapView::write(StreamIO &sio, int a, int b)
{
   Int32 z = 0;
   Int32 v0 = z;
   sio.write(4, &v0);
   Int32 v1 = z;
   sio.write(4, &v1);
   Int32 v2 = z;
   sio.write(4, &v2);
   Int32 v3 = z;
   sio.write(4, &v3);
   Int32 v4 = z;
   sio.write(4, &v4);
   Int32 v5 = z;
   sio.write(4, &v5);
   Int32 v6 = z;
   sio.write(4, &v6);
   Int32 v7 = z;
   sio.write(4, &v7);
   Int32 v8 = z;
   sio.write(4, &v8);
   Int32 v9 = z;
   sio.write(4, &v9);
   return Parent::write(sio, a, b);
}

}
