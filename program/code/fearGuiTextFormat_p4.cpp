// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextFormat::read, part 4: retail 0x50023c-0x500380 (one function, no literals). Bounds, layout: fearGuiTextFormat_p1.cpp / _p.h.
#include "fearGuiTextFormat_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x50023c (slot 0): the first two dwords land in the first two tags (retail 1.000 reads them there), ten more are dropped
Persistent::Base::Error GuiTextFormat::read( StreamIO &sio, int version, int user )
{
   Int32 unused;
   Int32 t0, t1;
   Int32 count;
   sio.read(&t0);
   fontArray[0].tag = t0;
   sio.read(&t1);
   fontArray[1].tag = t1;
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&count);
   if (count > MAX_NUM_FONTS)
      count = MAX_NUM_FONTS;
   for (int i = 0; i < count; i++)
      sio.read(&fontArray[i].tag);
   return Parent::read(sio, version, user);
}

};
