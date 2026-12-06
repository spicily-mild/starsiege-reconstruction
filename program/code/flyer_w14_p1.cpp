// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x440d30: unpackUpdate, 2,796 B, vtable slot 26). The reader of packUpdate 0x4409dc
// (flyer_vi1.cpp). Written from the retail Ghidra decompile and the packUpdate twin; Tank (0x435e5c) and Herc (0x4a3c1c) twins are other runs'.
// Names GUESSES (0.2-0.3), see flyer_w14_p.h. Layout evidence: the six floats at +0xb40.. (rec) are what readRecordedControls reads; the
// 16 bit values are (i / 65534 * 2pi - pi), the 5 bit ones scale by v450 (as readPacketControlled 0x441d04), the 12 bit ones are i / 32 - 64,
// the 10 bit one is i / 256 (+0xb3c). The last part builds a SimObjectTransformEvent (type 0x405) from the euler angles at +0xb40 and the
// position at +0xb58 and hands it to processEvent (slot 8) when the vehicle is not in a manager yet.
#include "flyer_w14_p.h"
#include "bitstream.h"
#include "netGhostManager.h"

// 0x440d30 (vtable slot 26, retail name unpackUpdate)
void Flyer::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   int i1, i2, i3, i4, i5, i6, i7, i8, i9, i10, i11, i12, i13, i14, i15, i16, i17, i18, i19, i20, i21, i22;
   watchA.reset();
   Vehicle::unpackUpdate(gm, stream);
   if (!manager)
   {
      if (isFlag1())
      {
         i1 = stream->readInt(16);
         rec.e.x = (float)((double)(1.0L / 65534.0L * i1) * 6.283185307179586 - 3.14159265358979323846);
         i2 = stream->readInt(16);
         rec.e.y = (float)((double)(1.0L / 65534.0L * i2) * 6.283185307179586 - 3.14159265358979323846);
         i3 = stream->readInt(16);
         rec.e.z = (float)((double)(1.0L / 65534.0L * i3) * 6.283185307179586 - 3.14159265358979323846);
         netFlags.set(PolledGhost);
         flags5d0.set(0x80);
      }
      pos5dc.terrain = gm->getManager()->findObject(8);
   }
   if (isFlag1())
   {
      if (flag2fc)
         writeRecordedControls();
      flagC68 = stream->readFlag();
      flagD5c = stream->readFlag();
      if (flagC68 || flagD5c)
      {
         if (stream->readFlag())
         {
            i4 = stream->readInt(16);
            rec.e.x = (float)((double)(1.0L / 65534.0L * i4) * 6.283185307179586 - 3.14159265358979323846);
            i5 = stream->readInt(16);
            rec.e.y = (float)((double)(1.0L / 65534.0L * i5) * 6.283185307179586 - 3.14159265358979323846);
            i6 = stream->readInt(16);
            rec.e.z = (float)((double)(1.0L / 65534.0L * i6) * 6.283185307179586 - 3.14159265358979323846);
            i7 = stream->readInt(16);
            rec.f4c = (float)((double)(1.0L / 65534.0L * i7) * 6.283185307179586 - 3.14159265358979323846);
            i8 = stream->readInt(16);
            rec.f50 = (float)((double)(1.0L / 65534.0L * i8) * 6.283185307179586 - 3.14159265358979323846);
            i9 = stream->readInt(16);
            rec.f54 = (float)((double)(1.0L / 65534.0L * i9) * 6.283185307179586 - 3.14159265358979323846);
         }
      }
      flags5d8.set(0x10, stream->readFlag());
      if (flags5d8.test(0x10))
      {
         if (stream->readFlag())
         {
            i16 = stream->readInt(5);
            recB70 = (float)(1.0L / 30.0L * i16 * 2.0f * v450.x - v450.x);
            i17 = stream->readInt(5);
            recB74 = (float)(1.0L / 30.0L * i17 * 2.0f * v450.z - v450.z);
         }
      }
   }
   else
   {
      if (stream->readFlag())
      {
         i18 = stream->readInt(5);
         recB70 = (float)(1.0L / 30.0L * i18 * 2.0f * v450.x - v450.x);
         i19 = stream->readInt(5);
         recB74 = (float)(1.0L / 30.0L * i19 * 2.0f * v450.z - v450.z);
      }
      if (stream->readFlag())
      {
         i10 = stream->readInt(16);
         rec.e.x = (float)((double)(1.0L / 65534.0L * i10) * 6.283185307179586 - 3.14159265358979323846);
         i11 = stream->readInt(16);
         rec.e.y = (float)((double)(1.0L / 65534.0L * i11) * 6.283185307179586 - 3.14159265358979323846);
         i12 = stream->readInt(16);
         rec.e.z = (float)((double)(1.0L / 65534.0L * i12) * 6.283185307179586 - 3.14159265358979323846);
         i13 = stream->readInt(16);
         rec.f4c = (float)((double)(1.0L / 65534.0L * i13) * 6.283185307179586 - 3.14159265358979323846);
         i14 = stream->readInt(16);
         rec.f50 = (float)((double)(1.0L / 65534.0L * i14) * 6.283185307179586 - 3.14159265358979323846);
         i15 = stream->readInt(16);
         rec.f54 = (float)((double)(1.0L / 65534.0L * i15) * 6.283185307179586 - 3.14159265358979323846);
      }
   }
   if (stream->readFlag())
   {
      pos5dc.sub_49061c(stream);
      recB58 = pos5dc.decoded;
   }
   if (stream->readFlag())
   {
      i20 = stream->readInt(12);
      recVelB64.x = (float)i20 * 0.03125f - 64.0f;
      i21 = stream->readInt(12);
      recVelB64.y = (float)i21 * 0.03125f - 64.0f;
      i22 = stream->readInt(12);
      recVelB64.z = (float)i22 * 0.03125f - 64.0f;
   }
   bool tooFar = false;
   if (manager)
   {
      Point3F d = recB58 - xform.p;
      if (m_dot(d, d) > 40000.0f || unk6c5b04)
         tooFar = true;
   }
   int q = stream->readInt(10);
   fB3c = (float)q * 0.00390625f;
   if (!manager || tooFar)
      fC4c = fB3c;
   else
   {
      int n = (int)fC4c;
      int r = n % 4;
      if ((float)r + (fC4c - (float)n) <= fB3c)
         fB3c = (float)(n / 4) * 4.0f + fB3c;
      else
         fB3c = (float)(n / 4 + 1) * 4.0f + fB3c;
   }
   flagC41 = 1;
   if (!manager)
   {
      TMat3F m(rec.e, recB58);
      m.flags |= 2;
      SimObjectTransformEvent ev(m);
      processEvent(&ev);
   }
   if (tooFar)
   {
      xform.p = recB58;
      setTransform(xform);
   }
   mode = stream->readInt(2);
   bool oldD68 = flagD68;
   flagD68 = stream->readFlag();
   if (def && oldD68 != flagD68)
   {
      if (!flagD68)
         sub_4379bc(((FlyerDef *)def)->snd200);
      else
         sub_4379bc(((FlyerDef *)def)->snd1fc);
   }
   if (!def)
      flagD68 = false;
}
