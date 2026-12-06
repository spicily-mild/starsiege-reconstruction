// Reconstruction (Starsiege-only; retail 1.000 0x435e5c-0x4367a8, Tank slot 26 unpackUpdate, 2,472 B, plus its float pool 0x4367a8-0x436804).
// Bounds: the third Tank file (tank_p3.cpp: file C from 0x432be8) holds packUpdate 0x435b7c (736 B, draft tank_p3.cpp) and this reader right
// after it; 0x436804 (writePacketControlled, tank_p3b) follows the pool. All names are GUESSES (see tank_p.h and tank_w14_p.h).
// What it does: the server's update for a ghost. After the Vehicle part, a ghost without a manager (first unpack) reads the heading (16 bits) and
// takes the terrain object (manager object 8 of the packet stream). The next groups follow packUpdate: for a ghost that is not locally controlled
// the aim (5 + 8 bits), the heading and turn (16 + 16) and the 6-bit value; for the controlled one the same under flags (netFlag, bit 0x10). Then
// the position code, the velocity (3 x 12 bits), the 10-bit step time (corrected against the manager time), the transform event (0x405) on the
// first unpack, a position set when it jumped more than 200 units, the 6-bit throttle and the 2-bit mode (soundStop when not 0).
#include "tank_w14_p.h"
#include "bitstream.h"
#include "streamio.h"
#include <m_dot.h>
#include <simEv.h>

static inline bool asBool(bool v) { return v; }
static inline bool nzInt(int v) { return v != 0; }   // stand-in for the nested bool inline of retail (two setne/and layers)

void Tank::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   int i;
   bool f;
   watchA.reset();
   Vehicle::unpackUpdate(gm, stream);
   if (!manager)
   {
      if (asBool(nzInt((flags5d8 & 1) != 0)))
      {
         i = stream->readInt(16);
         rec.heading = (float)((double)((1.0L / 65534.0L) * i) * 6.283185307179586 - 3.14159265358979323846);
         netFlags.set(0x20);
         flags5d0.set(0x80);
      }
      pos5dc.terrain = ((W14Gm *) gm)->owner->findObject(8);
      ((W14Tail *) this)->flagC28 = 1;
   }
   if (asBool(nzInt((flags5d8 & 1) != 0)))
   {
      if (((W14Mid *) this)->flag2fc)
         writeRecordedControls();
      netFlag = stream->readFlag();
      if (netFlag)
      {
         f = stream->readFlag();
         if (f)
         {
            i = stream->readInt(16);
            rec.heading = (float)((double)((1.0L / 65534.0L) * i) * 6.283185307179586 - 3.14159265358979323846);
            i = stream->readInt(16);
            rec.b3c = (float)((double)((1.0L / 65534.0L) * i) * 6.283185307179586 - 3.14159265358979323846);
         }
         f = stream->readFlag();
         if (f)
         {
            i = stream->readInt(6);
            rec.b5c = (float)((1.0L / 62.0L) * i * 2.0f - 1.0f);
         }
      }
      flags5d8.set(0x10, stream->readFlag());
      if (flags5d8.test(0x10))
      {
         f = stream->readFlag();
         if (f)
         {
            i = stream->readInt(5);
            rec.b60 = (float)((1.0L / 30.0L) * i * 2.0f * v450.x - v450.x);
            i = stream->readInt(8);
            rec.b64 = (float)((double)((1.0L / 254.0L) * i) * 6.283185307179586 - 6.283185307179586);   // retail subtracts 2 pi here (not pi as in the other copies)
         }
      }
   }
   else
   {
      f = stream->readFlag();
      if (f)
      {
         i = stream->readInt(5);
         rec.b60 = (float)((1.0L / 30.0L) * i * 2.0f * v450.x - v450.x);
         i = stream->readInt(8);
         rec.b64 = (float)((double)((1.0L / 254.0L) * i) * 6.283185307179586 - 3.14159265358979323846);
      }
      f = stream->readFlag();
      if (f)
      {
         i = stream->readInt(16);
         rec.heading = (float)((double)((1.0L / 65534.0L) * i) * 6.283185307179586 - 3.14159265358979323846);
         i = stream->readInt(16);
         rec.b3c = (float)((double)((1.0L / 65534.0L) * i) * 6.283185307179586 - 3.14159265358979323846);
      }
      f = stream->readFlag();
      if (f)
      {
         i = stream->readInt(6);
         rec.b5c = (float)((1.0L / 62.0L) * i * 2.0f - 1.0f);
      }
   }
   f = stream->readFlag();
   if (f)
   {
      pos5dc.sub_49061c(stream);
      *(Point3F *)&rec.pos40 = pos5dc.decoded;
   }
   f = stream->readFlag();
   if (f)
   {
      i = stream->readInt(12);
      ((W14Rec *) &rec)->v4c.x = (float)i * 0.03125f - 64.0f;
      i = stream->readInt(12);
      ((W14Rec *) &rec)->v4c.y = (float)i * 0.03125f - 64.0f;
      i = stream->readInt(12);
      ((W14Rec *) &rec)->v4c.z = (float)i * 0.03125f - 64.0f;
   }
   f = false;
   if (manager)
   {
      Point3F d = *(Point3F *)&rec.pos40 - xform.p;
      if (m_dot(d, d) > 40000.0f)
         f = true;
   }
   i = stream->readInt(10);
   rec.time34 = (float)i * 0.00390625f;
   if (!manager || f)
      netBf8 = rec.time34;
   else
   {
      int t = (int)netBf8;
      float frac = netBf8 - (float)t;
      if ((float)(t % 4) + frac > rec.time34)
         rec.time34 = (float)(t / 4 + 1) * 4.0f + rec.time34;
      else
         rec.time34 = (float)(t / 4) * 4.0f + rec.time34;
   }
   flagBed = true;
   if (!manager)
   {
      EulerF e;
      e.x = 0;
      e.y = 0;
      e.z = rec.heading;
      TMat3F tm;
      tm.p = *(Point3F *)&rec.pos40;
      e.makeMatrix(&tm);
      tm.flags |= 2;
      SimObjectTransformEvent ev(tm);
      processEvent(&ev);
   }
   if (f)
   {
      xform.p = *(Point3F *)&rec.pos40;
      setTransform(xform);
   }
   f = stream->readFlag();
   if (f)
   {
      i = stream->readInt(6);
      ((W14Rec *) &rec)->b58 = (float)((1.0L / 62.0L) * i * 2.0f - 1.0f);
   }
   mode = stream->readInt(2);
   if (mode != 0)
      soundStop();
}
