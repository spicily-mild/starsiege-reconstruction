// Reconstruction (partial file of the Vehicle net/persist file, Starsiege-only; retail 1.000 0x48194c-0x481e10: write and the end block of the file). A contiguous run of the functions of
// vehicle_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see vehicle_p.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_p.h"
#include "bitstream.h"
#include "streamio.h"
#include <string.h>

// the registration object of the class: Persistent::TaggedClass<Vehicle> at retail 0x6c66d0 (tag 'VEHI'); its static initialiser and destructor,
// the type descriptor and the template functions create and dump are the end block 0x481d10-0x481e10
Persistent::TaggedClass<Vehicle> Vehicle::t(FOURCC('V','E','H','I'));

// 0x48194c (vtable slot 1, retail name Vehicle::write): version 6 of the persistent record (the read side still accepts 1..6)
Persistent::Base::Error Vehicle::write(StreamIO &sio, int version, int user)
{
   bool wasSet = netFlags.test(IsGhost);
   netFlags.clear(IsGhost);
   Persistent::Base::Error err = SimMovement::write(sio, version, user);
   if (err == Ok)
   {
      sio.write((Int8)6);
      sio.write((Int8)vehicleId);
      int n = findVehicleDefinition(vehicleId)->slotList.getCount();
      sio.write((Int8)n);
      int i;
      for (i = 0; i < n; i++)
         sio.write(slotCopy[i]);
      sio.write((bool)flags5d8.test(0x10));
      sio.write((bool)flags5d8.test(0x20));
      sio.write((bool)flags5d8.test(0x40));
      sio.write(unk428);
      sio.writeCharString(name338);
      weapons->writeSelection(&sio);
      sio.write(12, &xform.p);
      float heading = tmatHeading(&xform);
      sio.write(heading);
      sio.write((Int8)weapons->mounts.size());
      for (i = 0; i < weapons->mounts.size(); i++)
      {
         sio.write((Int8)weapons->getGroup(0)->isMember(i));
         sio.write((Int8)weapons->getGroup(1)->isMember(i));
         sio.write((Int8)weapons->getGroup(2)->isMember(i));
      }
      bool hasName = name59c || (obj594 && obj594->hasSkinTexture());
      sio.write(hasName);
      int len;
      if (hasName)
      {
         char buf[256];
         if (obj594 && obj594->hasSkinTexture())
            obj594->getSkinName(buf);
         else
            strcpy(buf, name59c);
         len = strlen(buf);
         sio.write(len);
         sio.write(len, buf);
      }
      sio.write(unk9bc);
      if (wasSet)
         netFlags.set(IsGhost);
      len = strB2c ? strlen(strB2c) : 0;
      sio.write(len);
      if (len != 0)
         sio.write(len, strB2c);
      err = sio.getStatus() == 0 ? Ok : WriteError;
   }
   return err;
}
