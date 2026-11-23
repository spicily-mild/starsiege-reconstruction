// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a47f8, 0x4a4800, 0x4a4894, 0x4a4920). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a47f8 (slot 5, getClass): the macro IMPLEMENT_PERSISTENT_TAGS(Herc, ...) defines it and the object Herc::t; here the object is in the last
// part (the block 0x4a4a58-t below)
Persistent::AbstractTaggedClass *Herc::getClass()
{
   return &Herc::t;
}

// 0x4a4800 (vtable slot 0, retail name Herc::read; Tank twin 0x4369f0): the Vehicle data goes through an LZH stream, then one byte (a version)
// and the mass
Persistent::Base::Error Herc::read(StreamIO &sio, int version, int user)
{
   LZHRStream lzh(sio);
   Persistent::Base::Error err = Vehicle::read(lzh, version, user);
   if (err)
      return err;
   unsigned char v;
   ((StreamIO *)&lzh)->read(1, &v);
   switch (v)   // an empty switch on the version byte: retail has `dec al` here (an `if` gives `cmp al,1`)
   {
   case 1:
      break;
   }
   lzh.detach();
   recalcMass();
   return sio.getStatus() == 0 ? Ok : ReadError;
}

// 0x4a4894 (vtable slot 1, retail name Herc::write; Tank twin 0x436a84)
Persistent::Base::Error Herc::write(StreamIO &sio, int version, int user)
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

// the manager's resource manager (the same inline helper as in SaveGame.cpp: retail shows a copy of the manager pointer in a register)
inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x4a4920 (vtable slot 64, retail name Herc::setVehicleType; Tank twin 0x436b10): picks the vehicle definition, loads its shape and builds the
// shape instance
void Herc::setVehicleType(int id)
{
   vehicleId = id;
   def = findDef(id);
   ResourceManager *rm = getResourceManager(manager);
   hdr590 = rm->load(def->shapeName, true);
   obj594 = new ESShapeInstance(*(const Resource<TS::Shape> *)&hdr590, *rm);   // hdr590 keeps its stand-in type (GUESS layout); the retail ctor takes a Resource<TS::Shape> const &
   if (image)
      image->unk234 = obj594;
   flag20a = true;
   weapons->sub_4964f4(&def->numBytes);
   obj234.sub_462f20(0, obj594);
   obj234.sub_463b08(SimGame::get()->getManager(SimGame::SERVER) == manager, flags5d8.test(1), def->list138, def->list148);
   sub_477cc0();
   initialize();
}
