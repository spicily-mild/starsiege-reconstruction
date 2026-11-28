// Reconstruction (not a 1999 header; file name a GUESS 0.2). The two part events of the vehicle code, moved out of vehicle_m.h (2026-11-27)
// so that vehicleRenderImage_p3.cpp (their getClass/unpack/pack, retail 0x483408-0x48398c) can be built without vehicle_p.h, whose
// simAction.h default argument ".sae" put a literal into p3's _DATA that retail's file does not have (C38). Class names verified (retail RTTI),
// members GUESS 0.3 (sources.py: no Tribes, fork or June 1999 debug-build source holds either name).
#ifndef _ESPARTEVENTS_P_H_
#define _ESPARTEVENTS_P_H_
#include <simBase.h>
#include <m_point.h>
class BitStream;
namespace Net { class PacketStream; }
// retail RTTI ESRegenEvent (36 B, base SimEvent, vtable 0x6c623c; pack/unpack 0x4836f0/0x4836c0 are in file C): tells a client that a part of the vehicle was regenerated (veh6 GUESS 0.3)
class ESRegenEvent : public SimEvent
{
public:
   unsigned char part;       // +0x20
   ESRegenEvent() { type = 0x466; }
   DECLARE_PERSISTENT(ESRegenEvent);
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};
// retail RTTI ESDestroyEvent (60 B, vtable 0x6c6270; pack/unpack 0x4834ec/0x483410 are in file C): a part was destroyed; carries two vectors (veh6 GUESS 0.3)
class ESDestroyEvent : public SimEvent
{
public:
   unsigned char part;       // +0x20
   Point3F       v24;        // +0x24
   Point3F       v30;        // +0x30
   ESDestroyEvent() { type = 0x453; }
   DECLARE_PERSISTENT(ESDestroyEvent);
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};
#endif
