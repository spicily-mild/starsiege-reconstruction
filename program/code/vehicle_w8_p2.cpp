// Reconstruction (vehw8 part 2 of the Vehicle file A, Starsiege-only; retail 1.000 0x4766cc-0x47766c: Vehicle::readPacketControlled (vtable slot 74) with its literals
// "UseActiveRadar", "true", "false", "Cloak" (0x6c602f-0x6c605a); the reader twin of writePacketControlled 0x47621c (vehicle_p0d.cpp); file bounds and evidence: head of
// vehicle_p0.cpp / vehicle_p1.cpp; all names are GUESSES, see vehicle_p.h).
#include "vehicle_w8_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simAction.h"
#include "SaveGame.h"
#include "staticShape_p.h"

// 0x4766cc (vtable slot 74, GUESS name Vehicle::readPacketControlled, as Tank/Herc call it): reads what writePacketControlled wrote: the control and system flags (with the
// script announcements for the active radar and the cloak), the one-shot values at +0xb20, the fired mask, the target (a ghost index), the throttle, the heading, a second
// angle and the aim; the heading becomes the pose when the navigator has none; the shield record; the bookkeeping of the powered/remote bits; a ScanEvent for the target
void Vehicle::readPacketControlled(BitStream *stream)
{
   flags5d0.set(0x20, stream->readFlag());
   flags5d0.set(0x40, stream->readFlag());
   flags5d0.set(0x80, stream->readFlag());
   flags5d8.set(0x10, stream->readFlag());
   flags5d8.set(0x20, stream->readFlag());
   flags5d0.set(0x100, stream->readFlag());
   flags5d0.set(0x200, stream->readFlag());
   flags5d0.set(0x400, stream->readFlag());
   flags5d0.set(0x20000, stream->readFlag());
   flags5d0.set(0x40000, stream->readFlag());
   probe3e4.sub_40e5d0(stream->readFlag(), &obj9c8);
   probe3fc.setActive(stream->readFlag(), &obj9c8);
   flags5d0.set(0x8000, stream->readFlag());
   bool spotted = stream->readFlag();
   flagB20 = stream->readFlag();
   if (flagB20)
   {
      float *pa = &fB24;
      ((StreamIO *)stream)->read(4, pa);
      float *pb = &fB28;
      ((StreamIO *)stream)->read(4, pb);
   }
   if (flags5d0.test(0x40000) != flags5d4.test(0x800))
   {
      flags5d4.set(0x800, flags5d0.test(0x40000));
      if (gSaveGame.flag16f0)
         executeVehicleScript(this, 3, &scr370, "UseActiveRadar", flags5d0.test(0x40000) ? "true" : "false");
   }
   if (flags5d0.test(0x100) && part0ac0.rec)
      sub_46d0c0();
   if (flags5d0.test(0x200) && part0ab0.rec)
      sub_46d13c();
   if (flags5d0.test(0x400) && toggle0ad0.rec)
   {
      int ok;
      if (toggle0ad0.getFraction() <= 0.5f || toggle0ad0.def->destroyed)
         ok = 0;
      else
         ok = 1;
      if (ok)
         toggle0ad0.sub_40dacc(true);
      else
      {
         int v = 0xf;
         if (!flags714.test(0x10000))
            v = 0x10;
         sub_46d208(v);
      }
   }
   if (toggle0ad0.on)
   {
      BitSet32 *pa = &flags5d0;
      BitSet32 *pb = &flags5d0;
      pa->set(0x80, true);
      pb->clear(0x20);
   }
   bool cloak = false;
   if (flags5d0.test(0x40) && flags714.test(0x40))
   {
      int disabled;
      if (obj3ac.def == 0 || obj3ac.def->destroyed)
         disabled = 1;
      else
         disabled = 0;
      if (!disabled)
         cloak = true;
   }
   if (flags5d4.test(0x20) != cloak)
   {
      if (gSaveGame.flag16f0)
         executeVehicleScript(this, 3, &scr370, "Cloak", cloak ? "true" : "false");
      setCloaked(cloak);
   }
   weapons->readFiredMask(stream);
   if (stream->readFlag())
   {
      if (stream->readFlag())
      {
         int g = stream->readInt(10);
         SimObject *o = ((RecHostW8 *)recHost)->client->gm->resolveGhostParent(g);
         if (o == 0 || o->isRemoved())
            setTarget(0);
         else
            setTarget(o);
      }
      else
         setTarget(0);
   }
   int q = stream->readInt(6);
   axisB->sub_4843b0();
   unk4f0 = axisB->sub_466f3c() * axisB->scale;
   int i1 = stream->readInt(16);
   float heading = (float)(1.0L / 65535 * i1 * 6.283185307179586 - 3.141592653589793);
   int i2 = stream->readInt(16);
   float angle = (float)(1.0L / 65535 * i2 * 6.283185307179586 - 3.141592653589793);
   int i3 = stream->readInt(6);
   float aim = (float)(1.0L / 63 * i3 * 2.0f - 1.0f);
   if (nav->unkA4 == 0)
   {
      EulerF e;
      e.x = 0;
      e.y = 0;
      e.z = heading;
      TMat3F m;
      m.p = xform.p;
      e.makeMatrix(&m);
      m.flags |= 2;
      setPosition(m, true);
      aVelocity.z = angle;
      unk4f4 = aim;
      unk4f8 = 0;
   }
   PackBuf buf;
   shieldUpdateRead(&buf, stream, 4, 0, 5);
   if (((char *)&buf)[2] || ((char *)&buf)[3] || ((char *)&buf)[0] != sub0a04.f30)
      setMaskBits(0x200);
   shieldApplyRecord(&sub0a04, &buf, 4, 0, 5);
   if (flags5d0.test(0x80) == flags5d4.test(0x40))
   {
      if (flags5d0.test(0x80) && flags5d0.test(0x20) != flags5d4.test(0x10))
      {
         setMaskBits(0x40);
         flags5d4.set(0x10, flags5d0.test(0x20));
      }
   }
   else
   {
      setMaskBits(0x40);
      if (!flags5d0.test(0x80))
      {
         flags5d8.set(8, flags5d4.test(0x10));
         flags5d4 |= 0x10;
      }
      else
         flags5d4.set(0x10, flags5d8.test(8));
   }
   setPowered(flags5d0.test(0x80));
   if (flags5d0.test(0x8000) && unk604)
   {
      ScanEvent *ev = new ScanEvent;
      ev->type = 0x469;
      ev->address.set(0, unk604->getId());
      ev->scanner = this;
      manager->postCurrentEvent(ev);
   }
   if (flags5d0.test(0x20000))
   {
      sub_4693b8(true, !flagB20, Point2F(fB24, fB28));
      flagB20 = 0;
   }
   bool wasSpotted = !flags5d0.test(0x10000);
   if (((spotted && wasSpotted) || (!spotted && !wasSpotted)) && (!spotted || unk604))
   {
      flags5d0.set(0x10000, spotted);
      if (!spotted)
         executeVehicleScript(this, 3, &scr360, idString, "");
      else
      {
         char buf2[8];
         itoa(unk604->getId(), buf2, 10);
         executeVehicleScript(this, 3, &scr360, idString, buf2);
      }
   }
}
