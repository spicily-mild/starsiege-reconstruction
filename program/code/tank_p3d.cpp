// Reconstruction (partial file of the tail of the third Tank file, Starsiege-only; retail 1.000 0x436a84-0x436c48: slot 1 write, slot 64 setVehicleType). A contiguous run of the functions of
// tank_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x436a84 (vtable slot 1, retail name Tank::write)
Persistent::Base::Error Tank::write(StreamIO &sio, int version, int user)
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

// 0x436b10 (vtable slot 64, retail name Tank::setVehicleType): picks the vehicle definition, loads its shape and builds the shape instance
void Tank::setVehicleType(int id)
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

