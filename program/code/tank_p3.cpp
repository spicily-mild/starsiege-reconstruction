// Reconstruction (draft of the tail of the third Tank file, Starsiege-only; retail 1.000 0x435478-0x436f40). All names are GUESSES (see tank_p.h).
// Bounds and evidence: file C starts at 0x432be8 (tank2's report); this draft is its tail from 0x435478 (the first function that uses a literal of
// its pool: the "Seq04_FLASHLIGHT" run at 0x6b92a7) to the end, 0x436f40: the end block holds the static initialiser and destructor of
// Tank::t (0x436e3c, 0x436e84: a Persistent::TaggedClass<Tank> at 0x6b9324 with the tag 'TANK' and 0x10b), its type descriptor (0x436e94), and
// the template functions create (0x436efc), dump (0x436f1c: the literal "%8d %s\n") and initFields (0x436f38, 8 B: a jump to the base's
// initPersistFields). The next file starts at 0x436f40.
// Data (0x6b9298-0x6b9418): ".dtb .dtf .sae" (the simAction.h default arguments), the seven "Seq" literals (end 0x6b9324, dword aligned), the object
// Tank::t (0x6b9324, 0xa0 B) and the descriptor pair at 0x6b93bc, then a second ".dtb .dtf .sae", "Tank: one argment required (base tag)" and
// "%8d %s\n", then the TaggedClass<Tank> vtable (0x6b9410). The second copy of the default-argument strings and the position of Tank::t between
// the two literal runs say that IMPLEMENT_PERSISTENT_TAGS sits in the source after readPacketControlled (getClass 0x4369e8 is its function) and
// that the compiler starts a new literal run after a data definition.
//
// Parts swapped: tank_p3a (sub_43579c), tank_p3b (writePacketControlled), tank_p3c (getClass), tank_p3d (write, setVehicleType), tank_p3e (processArguments,
// the recorded controls and the end block with Tank::t; its data 0x6b9324-0x6b9418 occurs whole, so it needs `.dtb .dtf .sae` from grdBlock.h, grdFile.h and
// simAction.h in that include order). Not swappable (stop rule reached): sub_435478 (retail keeps each new thread pointer in esi/edi and reloads eax
// from it for the call; ours reuses eax: 540 B against 560; variants tried: register, reference, volatile, one variable at the top, a second variable for
// the first branch), packUpdate (96.8% under -S: the flag of `nav->unkA4` is built with `xor edx,edx / test / je / inc edx` before the nav load, ours with
// setne; and `writeFlag(isFlag10())` goes through edx, ours through ecx), readPacketControlled (retail keeps each readInt result in edi before the fild;
// ours stores eax directly), read (one instruction: retail `mov al, v; dec al`, ours `cmp al, 1`; ten spellings of the unused comparison).
// Not written: unpackUpdate 0x435e5c (2,472 B, slot 26; it builds a SimEvent of type 0x405 on the stack and calls processEvent).
// The functions at 0x4356a8-0x43579c are the second copy of the file's helper set (the same bodies as tank2's 0x430bd0 set); not written.
#include "tank_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x435478 (GUESS name, 0.4: called once, from the Tank set-up): starts the tread and flashlight animation sequences of the shape instance.
// Seven sequence names are looked up; "Seq04_Read_Tread" (sic, retail spelling) falls back to "Seq01_Tread". When the five tread sequences all exist
// both treads get a thread; otherwise, if any of left, right or rear exists, each existing one gets its own.
void Tank::sub_435478()
{
   TS::ShapeInstance::Thread *t;
   int idx = obj594->findSequence("Seq04_FLASHLIGHT");
   if (idx != -1)
   {
      unkC78 = obj594->CreateThread();
      unkC78->SetSequence(idx, 0.0f, true);
      unkC78->setTimeScale(1.0f);
   }
   treads.seqRight = obj594->findSequence("Seq02_Right_Tread");
   treads.seqLeft = obj594->findSequence("Seq03_Left_Tread");
   int rear = obj594->findSequence("Seq04_Read_Tread");
   treads.seqRightRev = obj594->findSequence("Seq04_Right_Rev");
   treads.seqLeftRev = obj594->findSequence("Seq05_Left_Rev");
   treads.seqStand = obj594->findSequence("Seq06_stand");
   if (rear == -1)
      rear = obj594->findSequence("Seq01_Tread");
   if (treads.seqRight != -1 && treads.seqLeft != -1 && treads.seqRightRev != -1 && treads.seqLeftRev != -1 && treads.seqStand != -1)
   {
      TS::ShapeInstance::Thread *u;
      treads.haveBoth = 1;
      treads.haveAny = 1;
      u = obj594->CreateThread();
      treads.left = u;
      u->SetSequence(treads.seqLeft, 0.0f, true);
      u = obj594->CreateThread();
      treads.right = u;
      u->SetSequence(treads.seqRight, 0.0f, true);
   }
   else
   {
      if (treads.seqRight != -1 || treads.seqLeft != -1 || rear != -1)
      {
         treads.haveAny = 1;
         if (treads.seqRight != -1)
         {
            t = obj594->CreateThread();
            treads.right = t;
            t->setTimeScale(1.0f);
            t->SetSequence(treads.seqRight, 0.0f, true);
         }
         if (treads.seqLeft != -1)
         {
            treads.haveAny = 1;
            t = obj594->CreateThread();
            treads.left = t;
            t->setTimeScale(1.0f);
            t->SetSequence(treads.seqLeft, 0.0f, true);
         }
         if (rear != -1)
         {
            treads.haveAny = 1;
            t = obj594->CreateThread();
            treads.rear = t;
            t->setTimeScale(1.0f);
            t->SetSequence(rear, 0.0f, true);
         }
      }
   }
}

// 0x43579c (GUESS name updateNetState, 0.4; called from the step functions): when the step time has moved on by 1/60 s the controlled values are
// quantised (the heading and the velocity z into 16 bits as fractions of a turn, the aim, the throttle, the velocity into a few bits) and compared with
// the values last sent; the changed groups are collected in a mask for the net layer. 0x20 aim (setMaskBits at once), 0x400/0x800 position code,
// 0x1000 heading, 0x2000 velocity, 0x8000 throttle, 0x10000 aim bits (the masks are read from packUpdate).
void Tank::sub_43579c()
{
   if (lastStep - emptyB68.v >= 0.0167f)
   {
      emptyB68.v = lastStep;
      DWORD mask = 0;
      curB94 = (int)(lastStep * 256.0f);
      float f1 = (tmatHeading(&xform) + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curB98 = (int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f);
      float f2 = (aVelocity.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      curB9c = (int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f);
      if (curB98 != sentB70 || curB9c != sentB74)
      {
         sentB70 = curB98;
         mask |= 0x1000;
         sentB74 = curB9c;
      }
      curBb0 = (int)((1.0f + unk4f4) * 0.5f * 62.0f + 0.5f);
      if (curBb0 != sentB88)
      {
         sentB88 = curBb0;
         mask |= 0x10000;
      }
      curBb4 = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 30.0f + 0.5f);
      curBb8 = (int)((unkC88 + 3.14159265358979323846) * (1.0L / 6.283185307179586) * 254.0f + 0.5f);
      if (curBb4 != sentB8c || curBb8 != sentB90)
      {
         sentB8c = curBb4;
         sentB90 = curBb8;
         setMaskBits(0x20);
      }
      char moved, zoneChanged;
      pos5dc.sub_49045c(&xform.p, &moved, &zoneChanged);
      if (moved)
      {
         mask |= 0x400;
         if (zoneChanged)
            mask |= 0x800;
      }
      curVel.x = (int)((lVelocity.x + 64.0f) * 32.0f);
      curVel.y = (int)((lVelocity.y + 64.0f) * 32.0f);
      curVel.z = (int)((lVelocity.z + 64.0f) * 32.0f);
      if (curVel != sentVel)
      {
         sentVel = curVel;
         mask |= 0x2000;
      }
      curBac = (int)((1.0f + unkC94) * 0.5f * 62.0f + 0.5f);
      if (curBac != sentB84)
      {
         sentB84 = curBac;
         mask |= 0x8000;
      }
      mask |= 0x8000;
      setMaskBits(mask);
   }
}

// 0x435b7c (vtable slot 25, retail name packUpdate)
DWORD Tank::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   DWORD ret = Vehicle::packUpdate(gm, mask, stream);
   if ((mask & 1) && isFlag4())
      stream->writeInt(curB98, 16);
   if (isFlag4())
   {
      if (stream->writeFlag(nav->unkA4))
      {
         if (stream->writeFlag((mask & 0x1000) != 0))
         {
            stream->writeInt(curB98, 16);
            stream->writeInt(curB9c, 16);
         }
         if (stream->writeFlag((mask & 0x10000) != 0))
            stream->writeInt(curBb0, 6);
      }
      if (stream->writeFlag(isFlag10()) && stream->writeFlag((mask & 0x20) != 0))
      {
         stream->writeInt(curBb4, 5);
         stream->writeInt(curBb8, 8);
      }
   }
   else
   {
      if (stream->writeFlag((mask & 0x20) != 0))
      {
         stream->writeInt(curBb4, 5);
         stream->writeInt(curBb8, 8);
      }
      if (stream->writeFlag((mask & 0x1000) != 0))
      {
         stream->writeInt(curB98, 16);
         stream->writeInt(curB9c, 16);
      }
      if (stream->writeFlag((mask & 0x10000) != 0))
         stream->writeInt(curBb0, 6);
   }
   if (stream->writeFlag((mask & 0x400) != 0))
      pos5dc.sub_490564(stream, (mask & 0x801) != 0);
   if (stream->writeFlag((mask & 0x2000) != 0))
   {
      stream->writeInt(curVel.x, 12);
      stream->writeInt(curVel.y, 12);
      stream->writeInt(curVel.z, 12);
   }
   stream->writeInt(curB94, 10);
   if (stream->writeFlag((mask & 0x8000) != 0))
      stream->writeInt(curBac, 6);
   stream->writeInt(mode, 2);
   flags5d8.clear(2);
   flags5d8.clear(4);
   return ret;
}

// 0x436804 (vtable slot 73, GUESS name 0.4: the twin of readPacketControlled): writes the controlled-vehicle packet data. After the Vehicle part,
// the aim (x) and turn (z) angles are quantised to 10 bits; a flag says whether they differ from the values sent last.
void Tank::writePacketControlled(BitStream *stream)
{
   Vehicle::writePacketControlled(stream);
   if (flags5d8.test(0x10))
      stream->writeFlag(false);
   else
   {
      IntPair p;
      p.x = (int)((aimVec.x + v450.x) / (2.0f * v450.x) * 1022.0f + 0.5f);
      p.y = (int)((unkC88 + 3.14159265358979323846) * (1.0L / 6.283185307179586) * 1022.0f + 0.5f);
      if (stream->writeFlag(!(p.x == ctl.lastAim.x && p.y == ctl.lastAim.y)))
      {
         ctl.lastAim = p;
         stream->writeInt(p.x, 10);
         stream->writeInt(p.y, 10);
      }
   }
}

// 0x436914 (vtable slot 74, retail name Tank::readPacketControlled): the reader of the packet above
// 181st, at the stop rule (95.8%): retail moves each readInt result into edi before the fild store (`mov edi,eax / mov [esp],edi`);
// ours stores eax. Tried: register int, two locals, unsigned, the local at the top, the flyer_vi4 operand order: no change.
void Tank::readPacketControlled(BitStream *stream)
{
   Vehicle::readPacketControlled(stream);
   if (stream->readFlag())
   {
      int i = stream->readInt(10);
      aimVec.x = (float)(i * (1.0L / 1022.0L) * 2.0f * v450.x - v450.x);
      i = stream->readInt(10);
      unkC88 = (float)((double)(i * (1.0L / 1022.0L)) * 6.283185307179586 - 3.14159265358979323846);
   }
}

// 0x4369e8 (slot 5, getClass) and the object Tank::t: IMPLEMENT_PERSISTENT_TAGS(Tank, 'TANK', 0x10b)
IMPLEMENT_PERSISTENT_TAGS(Tank, FOURCC('T','A','N','K'), 0x10b);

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
   obj594 = new ESShapeInstance(hdr590, *rm);   // W-008: the cast to Resource<TS::Shape> const & is gone (hdr590 retyped)
   if (image)
      image->unk234 = obj594;
   flag20a = true;
   weapons->sub_4964f4(&def->numBytes);
   obj234.addProfile(0, (DamageShapeOwner *)obj594);
   obj234.sub_463b08(SimGame::get()->getManager(SimGame::SERVER) == manager, flags5d8.test(1), def->list138, def->list148);
   sub_477cc0();
   initialize();
}

// 0x436c48 (retail name Tank::processArguments): one argument, the base tag (the vehicle id)
bool Tank::processArguments(int argc, const char **argv)
{
   if (argc != 1)
   {
      CMDConsole::getLocked()->printf("Tank: one argment required (base tag)");
      return false;
   }
   VehicleDef *d = findDef(atoi(argv[0]));
   WeaponList wl;
   wl.count = d->numBytes;
   unsigned char *dst = wl.ids;
   unsigned char *src = d->bytes;
   int i;
   for (i = 0; i < wl.count; i++, dst++, src++)
      *dst = *src;
   weapons->setSelection(&wl);
   short *sdst;
   short *ssrc;
   for (i = 0, sdst = slotCopy, ssrc = d->slots; i < d->numSlots; i++, sdst++, ssrc++)
      *sdst = *ssrc;
   setVehicleType(atoi(argv[0]));
   return true;
}

// 0x436d04 (vtable slot 75, retail name Tank::writeRecordedControls): the heading, the angular velocity, +0x4f4, the aim x and the turn angle
void Tank::writeRecordedControls()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char one = 1;
      s->write(1, &one);
      float heading = tmatHeading(&xform);
      s->write(4, &heading);
      float a = aVelocity.z;
      s->write(4, &a);
      float b = unk4f4;
      s->write(4, &b);
      float c = aimVec.x;
      s->write(4, &c);
      float d = unkC88;
      s->write(4, &d);
   }
}

// 0x436dc4 (vtable slot 76, retail name Tank::readRecordedControls): reads the five floats back and marks the controls as read
void Tank::readRecordedControls(StreamIO *s)
{
   s->read(&rec.heading);
   s->read(&rec.b3c);
   s->read(&rec.b5c);
   s->read(&rec.b60);
   s->read(&rec.b64);
   flagBed = true;
}
