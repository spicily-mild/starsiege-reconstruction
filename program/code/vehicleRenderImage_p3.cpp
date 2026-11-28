// Reconstruction (partial file of the VehicleRenderImage file, Starsiege-only; retail 1.000 0x483408-0x48398c: the two event classes' getClass/unpack/pack and the end block).
// All names are GUESSES (see vehicle_m.h for the event classes and the layout evidence, vehicleRenderImage.cpp for the bounds).
#include "esPartEvents_p.h"   // was vehicle_m.h: its vehicle_p.h -> simAction.h added a ".sae" literal (C38)
#include "bitstream.h"
#include <m_base.h>

// registration objects: Persistent::TaggedClass<ESDestroyEvent> at retail 0x6c67d4 (tag 0x453) and <ESRegenEvent> at 0x6c686c (tag 0x466); their static initialiser (0x483724) and destructor (0x4837b0)
// are emitted here; 0x483408 / 0x4836b8 are the getClass functions the macro writes in front of each object.
Persistent::AbstractTaggedClass *ESDestroyEvent::getClass() { return &ESDestroyEvent::t; }

// 0x483410 (retail name ESDestroyEvent::unpack): the part number and two vectors of 10-bit signed values (the first scaled by 0.1, the second by 10)
void ESDestroyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream)
{
   SimEvent::unpack(manager, ps, bstream);
   part = bstream->readInt(7);
   v24.x = bstream->readSignedInt(10) * 0.1f;
   v24.y = bstream->readSignedInt(10) * 0.1f;
   v24.z = bstream->readSignedInt(10) * 0.1f;
   v30.x = bstream->readSignedInt(10) * 10.0f;
   v30.y = bstream->readSignedInt(10) * 10.0f;
   v30.z = bstream->readSignedInt(10) * 10.0f;
}

inline int clampLimit(int v, int mx) { return mx <= v ? mx : (-mx >= v ? -mx : v); }   // GUESS: retail inlines the clamp with the limit in ebx

// 0x4834ec (retail name ESDestroyEvent::pack): the inverse, each value clamped to -511..511
void ESDestroyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream)
{
   SimEvent::pack(manager, ps, bstream);
   bstream->writeInt(part, 7);
   int lim = 0x1ff;
   int x = (int)(v24.x * 10.0f);
   int y = (int)(v24.y * 10.0f);
   int z = (int)(v24.z * 10.0f);
   x = clampLimit(x, lim);
   y = clampLimit(y, lim);
   z = clampLimit(z, lim);
   bstream->writeSignedInt(x, 10);
   bstream->writeSignedInt(y, 10);
   bstream->writeSignedInt(z, 10);
   int u = (int)(v30.x * 0.1f);
   int v = (int)(v30.y * 0.1f);
   int w = (int)(v30.z * 0.1f);
   u = clampLimit(u, lim);
   v = clampLimit(v, lim);
   w = w >= lim ? lim : (w <= -lim ? -lim : w);
   bstream->writeSignedInt(u, 10);
   bstream->writeSignedInt(v, 10);
   bstream->writeSignedInt(w, 10);
}

Persistent::TaggedClass<ESDestroyEvent> ESDestroyEvent::t(0x453);

Persistent::AbstractTaggedClass *ESRegenEvent::getClass() { return &ESRegenEvent::t; }

// 0x4836c0 (retail name ESRegenEvent::unpack)
void ESRegenEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream)
{
   SimEvent::unpack(manager, ps, bstream);
   part = bstream->readInt(7);
}

// 0x4836f0 (retail name ESRegenEvent::pack)
void ESRegenEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream)
{
   SimEvent::pack(manager, ps, bstream);
   bstream->writeInt(part, 7);
}

Persistent::TaggedClass<ESRegenEvent> ESRegenEvent::t(0x466);
