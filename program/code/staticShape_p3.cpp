// Reconstruction (Starsiege-only; draft of the tail of a 1999 StaticShape source, retail 1.000 0x454b74-0x457720). All names are GUESSES, see staticShape_p.h.
// Parts 1 and 2 (0x44ff74-0x454b74) are staticShape_p1*.cpp and staticShape_p2*.cpp. This draft is cut into partial files by recon/program/tools_sshape3/mkpart.py.
//
// Bounds (evidence): 0x454b74 = vtable slot 25 (packUpdate, 2108 B), 0x4553b0 = slot 26 (the brief calls it read; it takes a BitStream and reads the flags and values packUpdate
// wrote: unpackUpdate, 4124 B), 0x4563cc = slot 0 (read, 1756 B: the persist read, "Old static shape version"), 0x456aa8 = slot 1 (write), 0x457074 = slot 10 (processArguments:
// the arguments "true"/"false" set and clear the type flag 0x10000), 0x4570e8 = slot 2 (version: returns the static 0x6ba1fc, 7), 0x4570f0 = slot 66 (stores the byte at 0x360, mask 0x80000).
// 0x457104 = the object-lighting probe (a line down from the shape's centre finds terrain or interior; the 16-bit lighting of the hit becomes the render image's light scale);
// 0x4573b8 = a tag-id helper; 0x4573e8/0x457480 = setters of the two names (called from inspectRead). 0x457518 = static initialiser of the persistent registration (tag 0x100 at
// 0x6ba164, which is the object StaticShape::t), 0x457570 its destructor, 0x457580 the AnimSlot constructor (3 words: 0, -1.0f, 1), 0x457590/0x4575c0/0x4575dc the Vector<TargetEntry>
// destructor/constructor/resize (48/28/152 B), 0x457674 the type descriptors (112 B of data in the code segment), 0x4576e4 create (new t: operator new 0x768, constructor 0x44ff7c),
// 0x457704 dump ("%8d %s\n"), 0x457720 initFields (a jump to the base's initPersistFields). 0x457728/0x45772c belong to the next file (0x457728 is 4 B, 0x45772c a 296 B function with its
// own literals/vtable users: not part of this tail).
//
// Written (retail order): packUpdate, unpackUpdate, read, write, processArguments, version, setQueryId, the lighting probe (sub_457104), sub_4573b8, sub_4573e8, sub_457480, and the end block's
// objects: StaticShape::t (tag 0x100) and the file's Random (ssRandom: the default constructor, so it lives in _BSS at 0x71ea40; its constructor call is the last line of the static initialiser).
// Exact (funcdiff "identical after normalisation"): packUpdate, write, processArguments, version, setQueryId, sub_457104, sub_4573b8, sub_4573e8, sub_457480, and the static initialiser/destructor.
// Swapped as partial files: staticShape_p3a (packUpdate), p3c (setQueryId .. sub_457480), p3d (write). Not swappable although exact: processArguments (its literals "true"/"false" start
// mid-dword at 0x6ba486), version (the static at 0x6ba1fc sits at the start of the data block the neighbours' externs ssShadowScale/ssAimTime live in: a swapped part with _DATA 6ba1fc makes
// them unresolved), the end block (its _DATA is the object t at 0x6ba164 and the type descriptor record 0x6ba26c, with the ctor/fnLookup/render data between them), and the AnimSlot constructor
// 0x457580 / Vector<TargetEntry> dtor, ctor, resize 0x457590-0x457674 / the type descriptors 0x457674 (communals the file's constructor and destructor emit: not written).
// DIFF (stop rule reached): unpackUpdate (-S 80.5%: retail keeps the damage value read at 0x45587c in edi for that block only (`mov edi,eax; mov [esp+0xb8],edi; fild`) and uses ecx/edx as the
// scratch of the inline readFlag afterwards; ours stores eax directly and keeps edi as scratch, so the rest of the function differs in register choice and in stack temps for the readFlag
// results; tried: a named int local, `register`, a float local, a cast, an unsigned local, a function-wide int used for all int-to-float reads; the permuter found nothing),
// read (-S 88%: retail keeps the byte flags of the second record byte in al before six `setne` and does not cache the new[] result in edi; ours tests the byte in memory; the typed inline
// reads (`read(&member)`) were used where retail shows them; read also owns the literal "Old static shape version" at 0x6ba46d, mid-dword, so it could not be swapped anyway).
#include "staticShape_p.h"
#include "bitstream.h"
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include "streamio.h"
#include "console.h"
#include <string.h>
#include <tString.h>
#include <grdFile.h>
#include <g_surfac.h>
#include <m_random.h>

// 0x454b74 (vtable slot 25, retail name StaticShape::packUpdate)
DWORD StaticShape::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   bool initial = (mask & 0x80000000) != 0;
   bool animFlag = (mask & 0x10) != 0;
   DWORD ret = Parent::packUpdate(gm, mask, stream);
   if (initial)
      ret |= mask & 0x7f800;
   if (stream->writeFlag(animFlag))
   {
      for (int i = 0; i < 8; i++)
         stream->writeFlag((bool &)anim[i].autoStart);
   }
   if (stream->writeFlag((mask & 0x7f800) != 0))
   {
      DWORD bit = 0x800;
      for (int i = 0; i < 8; i++)
      {
         if (stream->writeFlag((mask & bit) && anim[i].thread))
            stream->writeFloat(anim[i].thread->getPosition(), 8);
         bit <<= 1;
      }
   }
   if (stream->writeFlag((mask & 0x40) != 0))
   {
      stream->writeFlag((bool &)facesAlive);
      stream->writeFlag((bool &)facesDestroyed);
      stream->writeFlag((bool &)translucent);
      stream->writeFlag((bool &)noCollide);
      stream->writeFlag((bool &)flag670);
      float f = f66c;
      stream->write(4, &f);
   }
   if (stream->writeFlag((mask & 0x400) != 0))
   {
      stream->writeFlag((bool &)flag67c);
      stream->writeFlag((bool &)hasHulk);
   }
   if (stream->writeFlag((mask & 0x80000) != 0))
      stream->writeInt((unsigned char)queryId, 4);
   if ((mask & 0x80) && m_sustainableDamage > 0.0f && hasTargetValue(gm->getOwner()->getId()))
   {
      stream->writeFlag(true);
      stream->writeInt(m_currentDamage / m_sustainableDamage * 254.0f + 0.5f, 8);
   }
   else
      stream->writeFlag(false);
   stream->writeFlag((bool &)queryOk1);
   stream->writeFlag((bool &)queryOk2);
   stream->writeFlag((type & 0x10000) != 0);
   stream->writeInt(i744, 4);
   if (stream->writeFlag((mask & 0x100) != 0))
   {
      if (stream->writeFlag(tagName1 != 0 && tagVal1 == 0))
      {
         int len = strlen(tagName1);
         stream->write(len);
         stream->write(len, tagName1);
      }
      else
         stream->write(tagVal1);
      if (stream->writeFlag(tagName2 != 0 && tagVal2 == 0))
      {
         int len = strlen(tagName2);
         stream->write(len);
         stream->write(len, tagName2);
      }
      else
         stream->write(tagVal2);
   }
   if (stream->writeFlag((mask & 0x200) != 0))
   {
      if (stream->writeFlag((bool &)smokeOn))
      {
         stream->writeSignedInt(debrisId, 15);
         if (stream->writeFlag(!(impulseOffset.x == 0.0f && impulseOffset.y == 0.0f && impulseOffset.z == 0.0f)))
         {
            stream->writeSignedInt(impulseOffset.x, 10);
            stream->writeSignedInt(impulseOffset.y, 10);
            stream->writeSignedInt(impulseOffset.z, 10);
         }
         stream->writeInt(f720, 12);
         stream->writeFloat(f724, 8);
         stream->writeFloat(f728, 8);
         stream->writeFloat(f72c * 0.5f, 8);
         stream->writeInt(f730, 8);
      }
      if (stream->writeFlag(effectId[0] > 0))
      {
         stream->writeInt(effectId[0], 32);
         stream->writeSignedInt(effectOffset[0].x, 10);
         stream->writeSignedInt(effectOffset[0].y, 10);
         stream->writeSignedInt(effectOffset[0].z, 10);
         stream->writeInt(effectTime[0], 12);
      }
      if (stream->writeFlag(effectId[1] > 0))
      {
         stream->writeInt(effectId[1], 32);
         stream->writeSignedInt(effectOffset[1].x, 10);
         stream->writeSignedInt(effectOffset[1].y, 10);
         stream->writeSignedInt(effectOffset[1].z, 10);
         stream->writeInt(effectTime[1], 12);
      }
      if (stream->writeFlag(effectId[2] > 0))
      {
         stream->writeInt(effectId[2], 32);
         stream->writeSignedInt(effectOffset[2].x, 10);
         stream->writeSignedInt(effectOffset[2].y, 10);
         stream->writeSignedInt(effectOffset[2].z, 10);
         stream->writeInt(effectTime[2], 12);
      }
      if (stream->writeFlag(explId[0] > 0))
      {
         stream->writeInt(explId[0], 32);
         stream->writeSignedInt(explPos[0].x, 10);
         stream->writeSignedInt(explPos[0].y, 10);
         stream->writeSignedInt(explPos[0].z, 10);
         stream->writeInt(explTime[0], 12);
      }
      if (stream->writeFlag(explId[1] > 0))
      {
         stream->writeInt(explId[1], 32);
         stream->writeSignedInt(explPos[1].x, 10);
         stream->writeSignedInt(explPos[1].y, 10);
         stream->writeSignedInt(explPos[1].z, 10);
         stream->writeInt(explTime[1], 12);
         stream->writeInt(explDelay[0], 12);
      }
      if (stream->writeFlag(explId[2] > 0))
      {
         stream->writeInt(explId[2], 32);
         stream->writeSignedInt(explPos[2].x, 10);
         stream->writeSignedInt(explPos[2].y, 10);
         stream->writeSignedInt(explPos[2].z, 10);
         stream->writeInt(explTime[2], 12);
         stream->writeInt(explDelay[1], 12);
      }
   }
   return ret;
}

// 0x4553b0 (vtable slot 26, retail name StaticShape::unpackUpdate; the brief calls it read): the client side of packUpdate
void StaticShape::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   Parent::unpackUpdate(gm, stream);
   if (stream->readFlag())
   {
      for (int i = 0; i < 8; i++)
         anim[i].autoStart = stream->readFlag();
   }
   if (stream->readFlag())
   {
      for (int i = 0; i < 8; i++)
      {
         if (stream->readFlag())
         {
            float pos = stream->readFloat(8);
            if (anim[i].thread)
               anim[i].thread->SetPosition(pos);
         }
      }
   }
   if (stream->readFlag() == true)
   {
      facesAlive = stream->readFlag();
      facesDestroyed = stream->readFlag();
      translucent = stream->readFlag();
      noCollide = stream->readFlag();
      if (manager)
      {
         updateFaces();
         setupImage();
      }
      flag670 = stream->readFlag();
      stream->read(&f66c);
   }
   if (stream->readFlag())
   {
      flag67c = stream->readFlag();
      hasHulk = stream->readFlag();
   }
   if (stream->readFlag())
      queryId = stream->readInt(4);
   if (stream->readFlag())
   {
      register int dmg = stream->readInt(8);
      m_currentDamage = dmg / 254.0f;
      if (getIsDestroyed())
         initNode(3);
      else if (m_currentDamage >= 0.66f)
         initNode(2);
      else if (m_currentDamage >= 0.33f)
         initNode(1);
      else
         initNode(0);
   }
   queryOk1 = stream->readFlag();
   queryOk2 = stream->readFlag();
   if (stream->readFlag())
      type |= 0x10000;
   else
      type &= ~0x10000;
   i744 = stream->readInt(4);
   if (stream->readFlag())
   {
      if (stream->readFlag())
      {
         int len;
         stream->read(4, &len);
         if (len > 0)
         {
            delete [] tagName1;
            tagName1 = new char[len + 1];
            stream->read(len, tagName1);
            tagName1[len] = 0;
         }
      }
      else
         stream->read(&tagVal1);
      if (stream->readFlag())
      {
         int len;
         stream->read(4, &len);
         if (len > 0)
         {
            delete [] tagName2;
            tagName2 = new char[len + 1];
            stream->read(len, tagName2);
            tagName2[len] = 0;
         }
      }
      else
         stream->read(&tagVal2);
   }
   if (stream->readFlag())
   {
      smokeOn = stream->readFlag();
      if (smokeOn)
      {
         debrisId = stream->readSignedInt(15);
         if (stream->readFlag())
         {
            impulseOffset.x = stream->readSignedInt(10);
            impulseOffset.y = stream->readSignedInt(10);
            impulseOffset.z = stream->readSignedInt(10);
         }
         else
         {
            impulseOffset.set(0, 0, 0);
         }
         f720 = stream->readInt(12);
         f724 = stream->readFloat(8);
         f728 = stream->readFloat(8);
         f72c = stream->readFloat(8) * 2.0f;
         f730 = stream->readInt(8);
      }
      if (stream->readFlag())
      {
         effectId[0] = stream->readInt(32);
         effectOffset[0].x = stream->readSignedInt(10);
         effectOffset[0].y = stream->readSignedInt(10);
         effectOffset[0].z = stream->readSignedInt(10);
         effectTime[0] = stream->readInt(12);
      }
      else
         effectId[0] = 0;
      if (stream->readFlag())
      {
         effectId[1] = stream->readInt(32);
         effectOffset[1].x = stream->readSignedInt(10);
         effectOffset[1].y = stream->readSignedInt(10);
         effectOffset[1].z = stream->readSignedInt(10);
         effectTime[1] = stream->readInt(12);
      }
      else
         effectId[1] = 0;
      if (stream->readFlag())
      {
         effectId[2] = stream->readInt(32);
         effectOffset[2].x = stream->readSignedInt(10);
         effectOffset[2].y = stream->readSignedInt(10);
         effectOffset[2].z = stream->readSignedInt(10);
         effectTime[2] = stream->readInt(12);
      }
      else
         effectId[2] = 0;
      if (stream->readFlag())
      {
         explId[0] = stream->readInt(32);
         explPos[0].x = stream->readSignedInt(10);
         explPos[0].y = stream->readSignedInt(10);
         explPos[0].z = stream->readSignedInt(10);
         explTime[0] = stream->readInt(12);
      }
      else
         explId[0] = 0;
      if (stream->readFlag())
      {
         explId[1] = stream->readInt(32);
         explPos[1].x = stream->readSignedInt(10);
         explPos[1].y = stream->readSignedInt(10);
         explPos[1].z = stream->readSignedInt(10);
         explTime[1] = stream->readInt(12);
         explDelay[0] = stream->readInt(12);
      }
      else
         explId[1] = 0;
      if (stream->readFlag())
      {
         explId[2] = stream->readInt(32);
         explPos[2].x = stream->readSignedInt(10);
         explPos[2].y = stream->readSignedInt(10);
         explPos[2].z = stream->readSignedInt(10);
         explTime[2] = stream->readInt(12);
         explDelay[1] = stream->readInt(12);
      }
      else
         explId[2] = 0;
   }
   if (getIsDestroyed())
      type &= ~0x30000;
}

// 0x4563cc (vtable slot 0, retail name StaticShape::read): the persisted form. Versions up to 4 lack the two query flags, version 5 and later carry the self-destruct delay,
// version 7 the flag and scale at 0x670/0x66c. The first byte of the flag pair must have bit 0x80 (a marker, else "Old static shape version" and a read error).
Persistent::Base::Error StaticShape::read(StreamIO &sio, int version, int user)
{
   if (Parent::read(sio, version, user) != Ok)
      return ReadError;
   effectId[0] = m_explosionTag;
   int ver;
   sio.read(4, &ver);
   if (ver > 4)
   {
      sio.read((Bool *)&queryOk2);
      sio.read((Bool *)&queryOk1);
   }
   sio.read((UInt8 *)&queryId);
   sio.readCharString((char **)&className);
   sio.read((Bool *)&facesAlive);
   sio.read((Bool *)&facesDestroyed);
   sio.read((Bool *)&translucent);
   sio.read((Bool *)&noCollide);
   sio.read(&i744);
   char isName = 0;
   sio.read(1, &isName);
   bool nameStr = isName != 0;
   if (nameStr)
   {
      int len;
      sio.read(4, &len);
      if (len > 0)
      {
         delete [] tagName1;
         tagName1 = new char[len + 1];
         sio.read(len, tagName1);
         tagName1[len] = 0;
      }
   }
   else
      sio.read(&tagVal1);
   char isName2 = 0;
   sio.read(1, &isName2);
   bool nameStr2 = isName2 != 0;
   if (nameStr2)
   {
      int len;
      sio.read(4, &len);
      if (len > 0)
      {
         delete [] tagName2;
         tagName2 = new char[len + 1];
         sio.read(len, tagName2);
         tagName2[len] = 0;
      }
   }
   else
      sio.read(&tagVal2);
   unsigned char b1;
   sio.read(1, &b1);
   if ((b1 & 0x80) == 0)
   {
      CMDConsole::getLocked()->printf("Old static shape version");
      return ReadError;
   }
   if (b1 & 0x20)
      type &= ~0x10000;
   else
      type |= 0x10000;
   unsigned char b2;
   sio.read(1, &b2);
   smokeOn = (b1 & 1) != 0;
   hasHulk = (b1 & 4) != 0;
   flag67c = (b1 & 8) != 0;
   char has0 = (b2 & 1) != 0;
   char has1 = (b2 & 2) != 0;
   char has2 = (b2 & 4) != 0;
   char has3 = (b2 & 8) != 0;
   char has4 = (b2 & 0x10) != 0;
   char has5 = (b2 & 0x20) != 0;
   if (smokeOn)
   {
      sio.read(4, &debrisId);
      sio.read(12, &impulseOffset);
      sio.read(4, &f720);
      sio.read(4, &f728);
      sio.read(4, &f72c);
      sio.read(4, &f730);
      sio.read(4, &f724);
   }
   if (ver >= 6)
      sio.read(&selfDestructDelay);
   else
      selfDestructDelay = 500.0f;
   if (has0)
   {
      sio.read(12, &effectOffset[0]);
      sio.read(4, &effectTime[0]);
   }
   if (has1)
   {
      sio.read(4, &effectId[1]);
      sio.read(12, &effectOffset[1]);
      sio.read(4, &effectTime[1]);
   }
   else
      effectId[1] = 0;
   if (has2)
   {
      sio.read(4, &effectId[2]);
      sio.read(12, &effectOffset[2]);
      sio.read(4, &effectTime[2]);
   }
   else
      effectId[2] = 0;
   if (has3)
   {
      sio.read(4, &explId[0]);
      sio.read(12, &explPos[0]);
      sio.read(4, &explTime[0]);
   }
   else
      explId[0] = 0;
   if (has4)
   {
      sio.read(4, &explId[1]);
      sio.read(12, &explPos[1]);
      sio.read(&explTime[1]);
      sio.read(&explDelay[0]);
   }
   else
      explId[1] = 0;
   if (has5)
   {
      sio.read(&explId[2]);
      sio.read(12, &explPos[2]);
      sio.read(&explTime[2]);
      sio.read(&explDelay[1]);
   }
   else
      explId[2] = 0;
   sio.read(4, &damageLimit);
   sio.read(4, &selfDamage);
   if (ver > 6)
   {
      sio.read((Bool *)&flag670);
      sio.read(4, &f66c);
   }
   return sio.getStatus() == 0 ? Ok : ReadError;
}

// 0x456aa8 (vtable slot 1, retail name StaticShape::write): the first byte is a marker 0xc0 with the smoke flag (1), hasHulk (4), flag67c (8) and the inverse of the type flag (0x20);
// the second byte tells which of the six explosion records follow
Persistent::Base::Error StaticShape::write(StreamIO &sio, int version, int user)
{
   m_explosionTag = effectId[0];
   if (Parent::write(sio, version, user) != Ok)
      return WriteError;
   sio.write(StaticShape::version());
   sio.write((Int8)queryOk2);
   sio.write((Int8)queryOk1);
   sio.write((Int8)queryId);
   sio.writeCharString(className);
   sio.write((bool &)facesAlive);
   sio.write((bool &)facesDestroyed);
   sio.write((bool &)translucent);
   sio.write((bool &)noCollide);
   sio.write(i744);
   if (tagName1 != 0 && tagVal1 == 0)
   {
      sio.write(true);
      int len = strlen(tagName1);
      sio.write(len);
      sio.write(len, tagName1);
   }
   else
   {
      sio.write(false);
      sio.write(tagVal1);
   }
   if (tagName2 != 0 && tagVal2 == 0)
   {
      sio.write(true);
      int len = strlen(tagName2);
      sio.write(len);
      sio.write(len, tagName2);
   }
   else
   {
      sio.write(false);
      sio.write(tagVal2);
   }
   unsigned char b1 = 0xc0;
   if (smokeOn)
      b1 |= 1;
   if (hasHulk)
      b1 |= 4;
   if (flag67c)
      b1 |= 8;
   if ((type & 0x10000) == 0)
      b1 |= 0x20;
   unsigned char b2 = 0;
   if (effectId[0] > 0)
      b2 |= 1;
   if (effectId[1] > 0)
      b2 |= 2;
   if (effectId[2] > 0)
      b2 |= 4;
   if (explId[0] > 0)
      b2 |= 8;
   if (explId[1] > 0)
      b2 |= 0x10;
   if (explId[2] > 0)
      b2 |= 0x20;
   sio.write(b1);
   sio.write(b2);
   if (smokeOn)
   {
      sio.write(4, &debrisId);
      sio.write(12, &impulseOffset);
      sio.write(4, &f720);
      sio.write(4, &f728);
      sio.write(4, &f72c);
      sio.write(4, &f730);
      sio.write(4, &f724);
   }
   sio.write(selfDestructDelay);
   if (effectId[0] > 0)
   {
      sio.write(12, &effectOffset[0]);
      sio.write(effectTime[0]);
   }
   if (effectId[1] > 0)
   {
      sio.write(effectId[1]);
      sio.write(12, &effectOffset[1]);
      sio.write(effectTime[1]);
   }
   if (effectId[2] > 0)
   {
      sio.write(effectId[2]);
      sio.write(12, &effectOffset[2]);
      sio.write(effectTime[2]);
   }
   if (explId[0] > 0)
   {
      sio.write(explId[0]);
      sio.write(12, &explPos[0]);
      sio.write(explTime[0]);
   }
   if (explId[1] > 0)
   {
      sio.write(explId[1]);
      sio.write(12, &explPos[1]);
      sio.write(explTime[1]);
      sio.write(explDelay[0]);
   }
   if (explId[2] > 0)
   {
      sio.write(explId[2]);
      sio.write(12, &explPos[2]);
      sio.write(explTime[2]);
      sio.write(explDelay[1]);
   }
   sio.write(damageLimit);
   sio.write(selfDamage);
   sio.write((Int8)flag670);
   sio.write(f66c);
   return sio.getStatus() == 0 ? Ok : WriteError;
}

// (data order: retail has t at 0x6ba164, then the static int at 0x6ba1fc; the definitions sit here, ahead of processArguments, so that the whole file lays its data out in that order)
// the registration object of the class: Persistent::TaggedClass<StaticShape> at retail 0x6ba164 (tag 0x100, no second tag); its static initialiser (0x457518) and destructor
// (0x457570), the type descriptors (0x457674) and the template functions create (0x4576e4), dump (0x457704: "%8d %s\n") and initFields (0x457720) are the end block
Persistent::TaggedClass<StaticShape> StaticShape::t(0x100);

// the file's random generator (retail 0x71ea40, default seed PRIME = 0x8377, so it lives in _BSS; its constructor runs right after t's; spawnExplosion 0x451aa8 uses it; GUESS name)
Random ssRandom;

// 0x457074 (vtable slot 10, retail name StaticShape::processArguments): "true"/"false" as the first argument set/clear the type flag 0x10000
bool StaticShape::processArguments(int argc, const char **argv)
{
   if (argc >= 1)
   {
      if (stricmp(argv[0], "true") == 0)
      {
         type |= 0x10000;
         return Parent::processArguments(argc - 1, argv + 1);
      }
      if (stricmp(argv[0], "false") == 0)
      {
         type &= ~0x10000;
         return Parent::processArguments(argc - 1, argv + 1);
      }
   }
   return Parent::processArguments(argc, argv);
}

// 0x4570e8 (vtable slot 2, retail name StaticShape::version): the static at 0x6ba1fc (7)
static int ssVersion = 7;
int StaticShape::version()
{
   return ssVersion;
}

// 0x4570f0 (vtable slot 66, GUESS name 0.3)
void StaticShape::setQueryId(char id)
{
   queryId = id;
   setMaskBits(0x80000);
}

// retail reads the terrain object's grid file through a pointer at +0x580 (null-checked, the file at +0x14 of it); GUESS stand-in view (0.3), the recon SimTerrain keeps its render image inline
struct TerrainGridHolder { char pad[0x14]; GridFile *gridFile; };
struct TerrainGridRef { TerrainGridHolder *holder; GridFile *get() { return holder ? holder->gridFile : 0; } };
struct TerrainView : SimObject
{
   char pad[0x580 - sizeof(SimObject)];
   TerrainGridRef ref;
   GridFile *getGridFile() { return ref.get(); }
};

// 0x457104 (GUESS name 0.3, called once: the object-lighting probe): sets the render image's light scale from the lighting under the shape. A line from above the shape's centre
// (the bounding radius up) to 100 units below it looks for terrain or interior; on terrain with a material the 4-4-4 lighting of the grid square is read, on an interior the scale
// is 1 (the Starsiege interior object type is 0x2000, not the Tribes 1 << 2). The scale is the luminance (0.299 / 0.587 / 0.114; the retail code swaps the roles of the second and third channel) of that colour, times 2.
void StaticShape::sub_457104()
{
   image.lightScale = 1.0f;
   SimCollisionInfo info;
   SimContainerQuery query;
   query.id = -1;
   query.type = -1;
   query.mask = 0x2000 | SimTerrainObjectType;
   Point3F p;
   m_mul(shapeInst->getShape().fCenter, getTransform(), &p);
   query.box.fMin = p;
   query.box.fMin.z += shapeInst->getShape().fRadius;
   query.box.fMax = p;
   query.box.fMax.z -= 100.0f;
   SimContainer *root = (SimContainer *)manager->findObject(7);
   if (root->findLOS(query, &info, 2))
   {
      bool found = false;
      UInt16 lighting;
      if (info.object->getType() & SimTerrainObjectType)
      {
         TerrainView *ted = (TerrainView *)info.object;
         if (ted->getGridFile()->getMaterial((const Point2F &)info.surfaces[0].position))
         {
            ted->getGridFile()->getLighting((const Point2F &)info.surfaces[0].position, lighting);
            found = true;
         }
      }
      else if (info.object->getType() & 0x2000)
         image.lightScale = 1.0f;
      if (found)
      {
         ColorF c;
         c.set(float(lighting & 0xf00) / 3840.0f, float(lighting & 0xf0) / 240.0f, float(lighting & 0xf) / 15.0f);
         image.lightScale = 0.299f * c.red + 0.587f * c.blue + 0.114f * c.green;
         image.lightScale = image.lightScale * 2.0f;
      }
   }
}

// 0x4573b8 (GUESS name 0.3): the tag id of the first name: tagVal1, else a default chosen by the type flag 0x800000
int StaticShape::sub_4573b8()
{
   if (tagVal1 == 0)
      return (BitSet32(type) & 0x800000) != 0 ? 0x1fede : 0x1fedd;
   return tagVal1;
}

// 0x4573e8 (GUESS name 0.3, called from inspectRead): sets the first name from an inspector string: a tag define if the dictionary knows it, else a copy of the text
void StaticShape::sub_4573e8(const char *name)
{
   delete [] tagName1;
   tagName1 = 0;
   tagVal1 = 0;
   if (name && strlen(name) > 0)
   {
      tagVal1 = SimTagDictionary::getDefine(manager, name);
      if (tagVal1 == 0)
      {
         tagName1 = new char[strlen(name) + 1];
         strcpy(tagName1, name);
      }
   }
   setMaskBits(0x100);
}

// 0x457480 (GUESS name 0.3, called from inspectRead): the same for the second name
void StaticShape::sub_457480(const char *name)
{
   delete [] tagName2;
   tagName2 = 0;
   tagVal2 = 0;
   if (name && strlen(name) > 0)
   {
      tagVal2 = SimTagDictionary::getDefine(manager, name);
      if (tagVal2 == 0)
      {
         tagName2 = new char[strlen(name) + 1];
         strcpy(tagName2, name);
      }
   }
   setMaskBits(0x100);
}
