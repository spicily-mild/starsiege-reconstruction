// Reconstruction (partial file of the Herc sources, Starsiege-only; retail 1.000 0x4a3c1c-0x4a464c: unpackUpdate, 2,608 B, vtable slot 26). Names GUESSES.
// Bounds and evidence (hercw14, 2026-12-05): file C of herc_p2.cpp (net-state update 0x4a3534, packUpdate 0x4a3920, unpackUpdate 0x4a3c1c, writePacketControlled 0x4a464c ...). The
// function starts right after packUpdate (0x4a3920-0x4a3c1c, herc_p2.cpp draft) and its literals are the pool 0x4a45fc-0x4a464c (long doubles 1/65534, 1/62, 1/30 and the
// doubles 2*pi, pi, then floats 1/32, 64.0, 40000.0, 1/256, 4.0), ending where writePacketControlled 0x4a464c starts. It is the reader of packUpdate (herc_p2.cpp) and the twin
// of Flyer::unpackUpdate 0x440d30 (flyer_w14_p1.cpp, another run: the decoding spellings are copied from there) and Tank 0x435e5c. The floats +0xb38.. are what
// readRecordedControls reads: rec3c/rec40 the heading and its rate (16 bit, i/65534*2pi - pi), rec64/rec68 the two aims (5 bit scaled by v450), rec60 and rec5c 6 bit signed, rec44 the
// position, rec50 a 12-bit velocity, rec38 the net time (10 bit / 256).
#include "herc_w14_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "netGhostManager.h"
#include <m_dot.h>

// 0x4a3c1c (vtable slot 26, retail name unpackUpdate)
void Herc::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   watchA.reset();
   Vehicle::unpackUpdate(gm, stream);
   if (!manager)
   {
      flagC30 = true;
      ((StreamIO *)stream)->read(0x1c, blockC34);
      if (isFlagged())
      {
         int i = stream->readInt(16);
         rec3c = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      }
      if (isFlagged())
      {
         netFlags.set(0x20);   // SimNetObject::PolledGhost (BIT 5), inline in retail
         flags5d0.set(0x80);
      }
      pos5dc.terrain = gm->getManager()->findObject(8);
   }
   if (isFlagged())
   {
      if (pad2fc[0])
         writeRecordedControls();
      flagC18 = stream->readFlag();
      if (flagC18)
      {
         if (stream->readFlag())
         {
            int i;
            i = stream->readInt(16);
            rec3c = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
            i = stream->readInt(16);
            rec40 = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
         }
         if (stream->readFlag())
         {
            int i = stream->readInt(6);
            rec60 = (float)(1.0L / 62.0L * i * 2.0f - 1.0f);
         }
      }
      flags5d8.set(0x10, stream->readFlag());
      if (flags5d8.test(0x10))
      {
         if (stream->readFlag())
         {
            int i;
            i = stream->readInt(5);
            rec64 = (float)(1.0L / 30.0L * i * 2.0f * v450.x - v450.x);
            i = stream->readInt(5);
            rec68 = (float)(1.0L / 30.0L * i * 2.0f * v450.z - v450.z);
         }
      }
   }
   else
   {
      if (stream->readFlag())
      {
         int i;
         i = stream->readInt(5);
         rec64 = (float)(1.0L / 30.0L * i * 2.0f * v450.x - v450.x);
         i = stream->readInt(5);
         rec68 = (float)(1.0L / 30.0L * i * 2.0f * v450.z - v450.z);
      }
      if (stream->readFlag())
      {
         int i;
         i = stream->readInt(16);
         rec3c = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
         i = stream->readInt(16);
         rec40 = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      }
      if (stream->readFlag())
      {
         int i = stream->readInt(6);
         rec60 = (float)(1.0L / 62.0L * i * 2.0f - 1.0f);
      }
   }
   flagC2c = stream->readFlag();
   if (stream->readFlag())
   {
      pos5dc.sub_49061c(stream);
      rec44 = pos5dc.decoded;
   }
   if (stream->readFlag())
   {
      int i;
      i = stream->readInt(12);
      rec50.x = (float)i * 0.03125f - 64.0f;
      i = stream->readInt(12);
      rec50.y = (float)i * 0.03125f - 64.0f;
      i = stream->readInt(12);
      rec50.z = (float)i * 0.03125f - 64.0f;
   }
   bool tooFar = false;
   if (manager)
   {
      Point3F d = rec44 - xform.p;
      if (m_dot(d, d) > 40000.0f)
         tooFar = true;
   }
   int q = stream->readInt(10);
   rec38 = (float)q * 0.00390625f;
   if (!manager || tooFar)
      unkBfc = rec38;
   else
   {
      int n = (int)unkBfc;
      float frac = unkBfc - (float)n;
      int r = n % 4;
      if ((float)r + frac > rec38)
         rec38 = (float)(n / 4 + 1) * 4.0f + rec38;
      else
         rec38 = (float)(n / 4) * 4.0f + rec38;
   }
   flagBf1 = 1;
   if (!manager)
   {
      TMat3F m(EulerF(0, 0, rec3c), rec44);
      m.flags |= 2;
      SimObjectTransformEvent ev(m);
      processEvent(&ev);
   }
   if (tooFar)
   {
      xform.p = rec44;
      setTransform(xform);
   }
   if (stream->readFlag())
   {
      int i = stream->readInt(6);
      rec5c = (float)(1.0L / 62.0L * i * 2.0f - 1.0f);
   }
   mode = stream->readInt(2);
}
