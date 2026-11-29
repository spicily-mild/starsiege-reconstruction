// Reconstruction (draft of the net/persist file of the Vehicle sources, Starsiege-only; retail 1.000 0x47f204-0x481e10). All names are GUESSES (see vehicle_p.h).
// Bounds and evidence: the previous Vehicle file ends with its type-descriptor block 0x47f0c4-0x47f110 (data inside the code segment; "Vehicle::..." records) and
// an inline virtual 0x47f110-0x47f128; this file then starts with a copy of the helper set: Axis::clear 0x47f128, Axis::get 0x47f130 (calls 0x484010), the two
// inline pairs 0x47f140/0x47f168 and 0x47f184/0x47f1ac (a probe with `flag && p14->f > 0` and `q10 ? q10->f : 0`; two copies, one per object at Vehicle +0x3e4 and
// +0x3fc), a second Axis::get 0x47f1c8, Timer::reset 0x47f1dc and Timer::getElapsed 0x47f1e8. 0x47efd4 and 0x47efe8 have callers in other Vehicle files (not here).
// The functions written here start at 0x47f204 (the helper copies are not written: nothing in this file needs them out of line except the two `isOn` copies,
// which packUpdate calls at their retail addresses as ProbeA::sub_47f140 / ToggledSystem::sub_47f184). The file ends with the end block 0x481d10-0x481e10 (static
// initialiser and destructor of Vehicle::t, a Persistent::TaggedClass<Vehicle> at 0x6c66d0 with the tag 'VEHI', the type descriptors 0x481d68, create 0x481dd4, dump 0x481df4);
// 0x481e10 is VehicleRenderImage (the next class). Order in retail: sub_47f204, sub_47f2f4, packUpdate 0x47f4b0, unpackUpdate 0x47fd5c (NOT WRITTEN, see below), getClass
// 0x481380, read 0x481388, write 0x48194c, end block.
// Parts: vehicle_p3a (the two control-axis packet functions, exact), vehicle_p3c (getClass, exact, found by hand: a 6-byte function occurs 760 times), vehicle_p3b (write, exact, with
// the end block and Vehicle::t: its data 0x6c66d0.. occurs whole). Not swappable (stop rule): packUpdate (-S 99.1%: retail loads `type` through an inline copy, `lea eax,[ebx+0x48];
// mov edx,[eax]; mov eax,esi; test edx,0x4000000; setne cl; and ecx,1; mov [ebp-0x24],edx; mov edx,ecx` with the bool passed on unchanged, ours converts the UInt32 once more and
// reads the team bits `(type >> 27) & 3` through edx, retail through eax; variants: BitSet32 copy, getType(), reference, bool local, inline helpers; permuter: no gain), read (-S 86%:
// retail keeps `this` in [ebp-4] and only `sio` and the slot-loop index in registers, ours keeps `this`, `sio` and `version` in registers (BORLAND_QUIRKS C25 weights); loop variable
// scopes, `>=` condition forms, `delete []`/`new` removal tried).
// unpackUpdate 0x47fd5c (5,668 B, slot 26) is NOT written: it is an esp-frame function (this in esi, the stream in ebx) whose nesting Ghidra gets wrong (the block after the
// second flag read tests `flags5d8 & 1` and calls virtual slot 57 with the second flag, setPowered(f2), in the branch that Ghidra prints as the else part); it needs a hand reading of the asm.
// What the decompilation does show: initial branch (manager == 0): flags5d8 bit 1, byte 0x20d, controlType, vehicleId, ten-bit slot values, count + three flags per weapon (setMember), a string into
// +0x9c0, an optional list (5-bit count, 7-bit base, 5-bit deltas) into a new int[] at +0x66c; update branch: flags5d4 bits 0x10 and 0x2 and setCloaked(bool) for the third flag (0x20);
// common: the shape name block (4 bits into +0x428, flag, readString, ESShapeInstance::setSkinPattern/loadSkin/useCurrentMats, `name59c = strnew(name)`), flags5d4 0x800 and 0x40, readIds, ToggledSystem::setActive,
// the mode/damage-list part (Vector<int> and Vector<char> with 5-element blocks), readFloat(3) into +0x3a8, the team bits through sub_478d0c, the 5-bit part index and the six scaled signed ints.
#include "vehicle_p.h"
#include "bitstream.h"
#include "streamio.h"
#include <m_mat3.h>
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include <math.h>
#include <string.h>

// 0x47f204 (GUESS name 0.3: writes the three control axes: for each, a flag "|axis| >= 0.5" and, when set, the sign)
void Vehicle::sub_47f204(BitStream *stream)
{
   if (stream->writeFlag(fabs(v648.x) >= 0.5f))
      stream->writeFlag(v648.x > 0.0f);
   if (stream->writeFlag(fabs(v648.y) >= 0.5f))
      stream->writeFlag(v648.y > 0.0f);
   if (stream->writeFlag(fabs(v648.z) >= 0.5f))
      stream->writeFlag(v648.z > 0.0f);
}

// 0x47f2f4 (GUESS name 0.3: the reader of the packet above; each axis is 0, 1 or -1)
void Vehicle::sub_47f2f4(BitStream *stream)
{
   v648.set(0, 0, 0);
   if (stream->readFlag())
      v648.x = (float)(stream->readFlag() ? 1 : -1);
   if (stream->readFlag())
      v648.y = (float)(stream->readFlag() ? 1 : -1);
   if (stream->readFlag())
      v648.z = (float)(stream->readFlag() ? 1 : -1);
}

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
   if (stream->writeFlag(t.test(0x4000000)))
      stream->writeInt((type >> 27) & 3, 2);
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

// 0x481380 (vtable slot 5, retail name Vehicle::getClass) and the object Vehicle::t: IMPLEMENT_PERSISTENT_TAG(Vehicle, 'VEHI')
IMPLEMENT_PERSISTENT_TAG(Vehicle, FOURCC('V','E','H','I'));

// 0x481388 (vtable slot 0, retail name Vehicle::read): reads versions 1 to 6 of the record Vehicle::write below produces
Persistent::Base::Error Vehicle::read(StreamIO &sio, int version, int user)
{
   Persistent::Base::Error err = SimMovement::read(sio, version, user);
   if (err == Ok)
   {
      int i;
      int j;
      Int8 ver;
      sio.read(&ver);
      Int8 count = 0;
      if (ver >= 1)
      {
         UInt8 b;
         sio.read(&b);
         vehicleId = b;
         sio.read(&count);
         for (i = 0; i < count; i++)
            sio.read(&slotCopy[i]);
         sio.read(&b);
         flags5d8.set(0x10, b != 0);
         sio.read(&b);
         flags5d8.set(0x20, b != 0);
         sio.read(&b);
         flags5d8.set(0x40, b != 0);
         sio.read(&unk428);
         sio.readCharString(&name338);
         if (ver < 4)
         {
            Int32 dummy;
            sio.read(&dummy);
            sio.read(&dummy);
            sio.read(&dummy);
            sio.read(&dummy);
            sio.read(&dummy);
            sio.read(&dummy);
            sio.read(&dummy);
            sio.read(&dummy);
         }
         weapons->readSelection(&sio);
         Point3F pos;
         sio.read(12, &pos);
         RealF heading;
         sio.read(&heading);
         SimObjectTransformEvent ev(TMat3F(EulerF(0, 0, heading), pos));
         processEvent(&ev);
      }
      if (ver >= 2)
      {
         if (ver < 6)
         {
            for (i = 0; i < count; i++)
            {
               Int8 m = 0;
               sio.read(&m);
               weapons->getGroup(0)->setMember(i, m != 0);
               m = 0;
               sio.read(&m);
               weapons->getGroup(1)->setMember(i, m != 0);
               m = 0;
               sio.read(&m);
               weapons->getGroup(2)->setMember(i, m != 0);
            }
         }
         else
         {
            Int8 n;
            sio.read(&n);
            for (j = 0; j < n; j++)
            {
               Int8 m = 0;
               sio.read(&m);
               weapons->getGroup(0)->setMember(j, m != 0);
               m = 0;
               sio.read(&m);
               weapons->getGroup(1)->setMember(j, m != 0);
               m = 0;
               sio.read(&m);
               weapons->getGroup(2)->setMember(j, m != 0);
            }
         }
         Int8 hasName = 0;
         sio.read(&hasName);
         int len;
         if (hasName && (sio.read(&len), len != 0))
         {
            delete [] name59c;
            name59c = new char[len + 1];
            sio.read(len, (char *)name59c);
            ((char *)name59c)[len] = 0;
         }
      }
      if (ver < 4 && ver >= 3)
      {
         Int32 dummy;
         sio.read(&dummy);
      }
      if (ver >= 4)
         sio.read(&unk9bc);
      else
         unk9bc = 0;
      if (ver >= 5)
      {
         delete [] strB2c;
         strB2c = 0;
         int len;
         sio.read(&len);
         if (len != 0)
         {
            strB2c = new char[len + 1];
            sio.read(len, strB2c);
            strB2c[len] = 0;
         }
      }
      err = sio.getStatus() == 0 ? Ok : ReadError;
   }
   return err;
}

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
