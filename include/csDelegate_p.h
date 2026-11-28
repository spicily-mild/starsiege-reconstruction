// Reconstruction (private header of csDelegate*.cpp; nothing else includes it). Not a 1999 header; names are GUESSES.
// SplineUpdateEvent: retail RTTI 36 B (0x24), base SimEvent (0x20 B), vtable 0x6c4d24 (10 slots), tagged class object t at 0x6c4c48 with tag 0x473
// (= the event type the constructor sets). Same class as simCameraSpline_p.h declares (that header only declares dump() to keep the vtable out of
// the camera file); this file is the one that defines the TaggedClass object and the virtuals (0x4616dc pack, 0x461714 unpack, 0x4615a4 destructor).
// Sources run first (sources.py SplineUpdateEvent): recon/include/simCameraSpline_p.h, twin job07, retail 0x461634 (create, inline ctor).
#ifndef _CSDELEGATE_P_H_
#define _CSDELEGATE_P_H_
#include "simBase.h"

class SplineUpdateEvent : public SimEvent
{
public:
   int index;   // +0x20 (the number of the waypoint the spline flies to)
   DECLARE_PERSISTENT(SplineUpdateEvent);
   SplineUpdateEvent() { flags.set(Guaranteed); flags.set(Ordered); type = 0x473; index = 0; }
   // inline virtuals (retail emits them after the TaggedClass create/dump/initFields, at 0x4616dc/0x461714: out-of-line copies of in-class functions)
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs) { SimEvent::pack(manager, ps, bs); bs->write(index); }
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs) { SimEvent::unpack(manager, ps, bs); bs->read(&index); }
};
#endif
