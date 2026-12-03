#include "vehicle_p.h"
#include "bitstream.h"
#include "streamio.h"
#include <m_mat3.h>
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include <math.h>
#include <string.h>
#include "esShapeInstance.h"
// DRAFT (vehcunpack, 2026-12-03, time-boxed 15 min): Vehicle::unpackUpdate 0x47fd5c (5,668 B, slot 26), FIRST PART ONLY: the initial branch (manager == 0), the
// update branch, the shape-name block and flag 0x800. Written from the Ghidra decompile (esp frame, this in esi, stream in ebx); mirrors packUpdate in vehicle_p3.cpp.
// NOT WRITTEN (decompile lines ~330-811): the 0x40 / controlled-vehicle branch (readIds, ToggledSystem::setActive, 0x4646f0, mount bits), the else part (0x4843b0, 0x4965f8
// chain, 0x54cf98), then the mode/damage-list part, readFloat into +0x3a8, team bits, the 5-bit part index and six scaled signed ints. The function ends here with
// a return so it compiles; it is not a match.
void Vehicle::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   if (!manager)
   {
      flags5d8.set(1, stream->readFlag());
      bool f20d = stream->readFlag();
      flag20d = f20d;
      ((StreamIO *)stream)->read(4, &controlType);
      ((StreamIO *)stream)->read(4, &vehicleId);
      int n = findVehicleDefinition(vehicleId)->slotList.getCount();
      for (int i = 0; i < n; i++)
         slotCopy[i] = stream->readInt(10);
      int count = stream->readInt(4);
      for (int i = 0; i < count; i++)
      {
         weapons->getGroup(0)->setMember(i, stream->readFlag());
         weapons->getGroup(1)->setMember(i, stream->readFlag());
         weapons->getGroup(2)->setMember(i, stream->readFlag());
      }
      int len;
      ((StreamIO *)stream)->read(4, &len);
      if (len > 0)
      {
         str9c0 = new char[len + 1];
         ((StreamIO *)stream)->read(len, str9c0);
         str9c0[len] = 0;
      }
      if (stream->readFlag())
      {
         int n2 = stream->readInt(5);
         int base = stream->readInt(7);
         list66c = new int[n2 + 1];
         list66c[0] = n2;
         for (int i = 0; i < n2; i++)
            list66c[i + 1] = stream->readInt(5) + base;
      }
   }
   else
   {
      flags5d4.set(0x10, stream->readFlag());
      setCloaked(stream->readFlag());
      flags5d4.set(2, stream->readFlag());
   }
   if (stream->readFlag())
   {
      unk428 = stream->readInt(4);
      char buf[32];
      buf[0] = 0;
      if (stream->readFlag())
         stream->readString(buf);
      if (obj594)
      {
         obj594->setSkinPattern(buf);
         ResHolder *rh = (ResHolder *)manager->findObject(2);
         obj594->loadSkin(buf, *rh->rm);
         obj594->useCurrentMats();
      }
      name59c = strnew(buf);
   }
   flags5d4.set(0x800, stream->readFlag());
   bool f40 = stream->readFlag();
   (void)f40;
}
