// Reconstruction (partial file 4a; retail 1.000 0x4420ac-0x4421d4: getClass, read, write). A GUESSED file split (bounds evidence: the Tank twin
// has the same tail layout, A sim/events, B eye/camera/shape nodes, C net and persist): file C of Flyer is taken to start at 0x43f948 or earlier (net
// functions packUpdate 0x4409dc, unpackUpdate 0x440d30, packets 0x44181c-0x441d04) and ends with the TaggedClass<Flyer> block at 0x44289c-0x44297c, after
// which 0x442998 is another class (Turret's Persistent::Base_vfunc_5 at 0x442abc follows). Names are GUESSES (see flyer_p.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "flyer_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4420ac (slot 5, getClass)
Persistent::AbstractTaggedClass *Flyer::getClass()
{
   return &Flyer::t;
}

// 0x4420b4 (slot 0, Flyer::read): as Tank::read
Persistent::Base::Error Flyer::read(StreamIO &sio, int version, int user)
{
   LZHRStream lzh(sio);
   Persistent::Base::Error err = Vehicle::read(lzh, version, user);
   if (err)
      return err;
   unsigned char v;
   ((StreamIO *)&lzh)->read(1, &v);
   switch (v)
   {
   case 1:
      break;
   }
   lzh.detach();
   recalcMass();
   return sio.getStatus() == 0 ? Ok : ReadError;
}

// 0x442148 (slot 1, Flyer::write)
Persistent::Base::Error Flyer::write(StreamIO &sio, int version, int user)
{
   LZHWStream lzh(sio);
   Persistent::Base::Error err = Vehicle::write(lzh, version, user);
   if (err)
      return err;
   char v = 1;
   ((StreamIO *)&lzh)->write(1, &v);
   lzh.detach();
   return sio.getStatus() == 0 ? Ok : WriteError;
}

