// Reconstruction (partial file of the tail of the third Tank file, Starsiege-only; retail 1.000 0x4369e8-0x436a84: slot 5 getClass, read). A contiguous run of the functions of
// tank_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4369e8 (slot 5, getClass): the macro IMPLEMENT_PERSISTENT_TAGS(Tank, ...) defines it and the object Tank::t; here the object is in the last part (tank_p3e.cpp)
Persistent::AbstractTaggedClass *Tank::getClass()
{
   return &Tank::t;
}

// 0x4369f0 (vtable slot 0, retail name Tank::read): the Vehicle data goes through an LZH stream, then one byte (a version) and the mass
Persistent::Base::Error Tank::read(StreamIO &sio, int version, int user)
{
   LZHRStream lzh(sio);
   Persistent::Base::Error err = Vehicle::read(lzh, version, user);
   if (err)
      return err;
   unsigned char v;
   ((StreamIO *)&lzh)->read(1, &v);   // retail calls the stream through its vtable
   switch (v)   // an empty switch on the version byte gives retail's `dec al` (an `if` gives `cmp al,1`; herc2 2026-11-21, C40)
   {
   case 1:
      break;
   }
   lzh.detach();
   recalcMass();
   return sio.getStatus() == 0 ? Ok : ReadError;
}
