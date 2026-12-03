// Reconstruction (partial file of the Vehicle net/persist file; retail 1.000 0x47f4b0: Vehicle::packUpdate). Function body from vehicle_p3.cpp, with the type team-bits block spelled as retail: BitSet32 copy, writeFlag(t & 0x4000000) (one bool conversion), the 2-bit team value in a local (loaded through eax). Names are GUESSES, see vehicle_p.h.
#include "vehicle_p.h"
#include "bitstream.h"
#include "streamio.h"
#include <m_mat3.h>
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include <math.h>
#include <string.h>

// 0x47f4b0 (vtable slot 25, retail name Vehicle::packUpdate). Bit 1 of the mask is the initial update (the vehicle's identity, the slot list, the
// weapon set and the shape name); the controlled-vehicle branch (flag 4 of flags5d8: this connection owns the vehicle) sends the control state,
// the other branch sends what a remote observer needs.
DWORD Vehicle::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   DWORD ret = 0;
   flags5d8.set(2, gm->getOwner()->getId() == controlType);
   flags5d8.set(4, flags5d8.test(2));
   if (mask & 1)
   {
      stream->writeFlag(flags5d8.test(4));
      stream->writeFlag(flag20d);
      ((StreamIO *)stream)->write(4, &controlType);
      ((StreamIO *)stream)->write(4, &vehicleId);
      mask &= ~0x2;
      mask &= ~0x4;
      mask &= ~0x8;
      mask &= ~0x10;
      mask &= ~0x80;
      mask &= ~0x100;
      mask &= ~0x200;
      mask &= ~0x40000;
      mask &= ~0x80000;
      mask &= ~0x100000;
      mask &= ~0x200000;
      mask &= ~0x400000;
      mask &= ~0x800000;
      mask &= ~0x1000000;
      mask &= ~0x2000000;
      mask &= ~0x4000000;
      mask &= ~0x10000000;
      ret |= 0x2;
      ret |= 0x4;
      ret |= 0x8;
      ret |= 0x80;
      ret |= 0x10000000;
      if (isFlag4())
      {
         ret |= 0x100;
         ret |= 0x200;
      }
      for (int i = 0; i < list718.size(); i++)
         stream->writeInt(list718[i].b, 10);
      int n = weapons->mounts.size();
      stream->writeInt(n, 4);
      for (int i = 0; i < n; i++)
      {
         if (weapons->getWeapon(i))
         {
            stream->writeFlag(weapons->getGroup(0)->isMember(i));
            stream->writeFlag(weapons->getGroup(1)->isMember(i));
            stream->writeFlag(weapons->getGroup(2)->isMember(i));
         }
         else
            stream->writeInt(0, 3);
      }
      if (obj9c4 && obj9c4->name)
      {
         int len = strlen(obj9c4->name);
         stream->write(len);
         if (len > 0)
            ((StreamIO *)stream)->write(len, obj9c4->name);
      }
      else
      {
         int zero = 0;
         ((StreamIO *)stream)->write(4, &zero);
      }
      Vector<int> list(5);
      obj234.collectIds(unk660, unk660 + unk664 - 1, &list);
      if (stream->writeFlag(list.size() != 0))
      {
         stream->writeInt(list.size(), 5);
         stream->writeInt(unk660, 7);
         for (int i = 0; i < list.size(); i++)
            stream->writeInt(list[i] - unk660, 5);
      }
   }
   else
   {
      stream->writeFlag(flags5d4.test(0x10));
      stream->writeFlag(flags5d4.test(0x20));
      stream->writeFlag(flags5d4.test(2));
   }
   if (stream->writeFlag((mask & 2) != 0))
   {
      stream->writeInt(unk428, 4);
      if (stream->writeFlag(name59c || (obj594 && obj594->hasSkinTexture())))
      {
         if (name59c)
            stream->writeString(name59c);
         else
         {
            char buf[256];
            obj594->getSkinName(buf);
            stream->writeString(buf);
         }
      }
   }
   stream->writeFlag(flags5d4.test(0x800));
   stream->writeFlag(flags5d4.test(0x40));
   if (stream->writeFlag((mask & 0x180) != 0))
      weapons->writeIds(stream);
   if (isFlag4())
   {
      obj9c8.sub_54cf3c(gm, mask, stream);
      if (stream->writeFlag((mask & 4) != 0))
         obj234.packUpdate(stream);
      if (stream->writeFlag((mask & 0x100) != 0))
         weapons->writeAmmo(stream);
      if (stream->writeFlag((mask & 0x20000) != 0))
         sub_47f204(stream);
      if (stream->writeFlag((mask & 0x40000) != 0))
         sub_469560(stream);
      if (mask & 0x200)
         sub0a04.markAll();
      if ((flags714 & 0x2000) || (mask & 1))
         sub0a04.sub_4662f8(stream, 4, 7, 5);
      else
         sub0a04.sub_4662f8(stream, 0, 7, 0);
      stream->writeFlag(toggle0ad0.on);
      stream->writeFloat(f3a8, 3);
      if (flag2fc)
         sub_47793c();
   }
   else
   {
      stream->writeFlag(probe3e4.sub_47f140());
      stream->writeFlag(probe3fc.sub_47f184());
      stream->writeFlag(sub0a04.sub_46565c() > 0.4f);
      bool w = ((mask & 8) && sub_46fc4c(gm->getOwner()->getId())) || (mask & 0x10);
      if (stream->writeFlag(w))
         obj234.writeStates(stream);
      if (stream->writeFlag((mask & 0x7f80000) != 0))
      {
         for (int i = 0; i < weapons->mounts.size(); i++)
            stream->writeFlag(((0x80000 << i) & mask) != 0);
      }
   }
   BitSet32 t = type;
   if (stream->writeFlag(t & 0x4000000))
   {
      int tm = (type >> 27) & 3;
      stream->writeInt(tm, 2);
   }
   if (stream->writeFlag(mode != 0))
   {
      if (stream->writeFlag(unk680 >= 0))
      {
         stream->writeInt(unk680 - unk660, 5);
         stream->writeSignedInt((int)(f684 * 0.1f), 10);
         stream->writeSignedInt((int)(f688 * 0.1f), 10);
         stream->writeSignedInt((int)(f68c * 0.1f), 10);
         stream->writeSignedInt((int)(f690 * 10.0f), 8);
         stream->writeSignedInt((int)(f694 * 10.0f), 8);
         stream->writeSignedInt((int)(f698 * 10.0f), 8);
         stream->writeFlag(flags5d8.test(0x800));
      }
   }
   if (stream->writeFlag((mask & 0x10000000) != 0))
   {
      stream->writeInt(list5a0.size(), 4);
      for (int i = 0; i < list5a0.size(); i++)
      {
         stream->writeInt(list5a0[i].id, 4);
         stream->writeFlag(list5a0[i].p->getTimeScale() > 0.0f);
      }
   }
   return ret;
}

