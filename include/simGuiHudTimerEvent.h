//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. HudTimerEvent: the network event that sets a HUD timer slot (HudMtrTimer, simGuiHudTimer.cpp).
// Retail RTTI: HudTimerEvent, 300 B (0x12c), base SimEvent (0x20 B here: type, flags, time, address, sourceManagerId), vtable 0x6cca1c (10 slots),
// persistent tag 0x46a (TaggedClass<HudTimerEvent> 0x526ba8). Members from pack/unpack 0x5269b0/0x526a34; names GUESSES (0.3).
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUDTIMEREVENT_H_
#define _SIMGUIHUDTIMEREVENT_H_

#include "simBase.h"
#include "bitstream.h"

class HudTimerEvent : public SimEvent
{
public:
   int slot;                  // +0x20 (0..2: which timer, 3 bits)
   char label[0x100];         // +0x24 (the text shown next to the clock)
   float seconds;             // +0x124 (< 0: switch the timer off; sent in quarter seconds, 14 bits, only when > 0)
   int countUp;               // +0x128 (1: count up)

   // 155th C6: inline default ctor as simGuiHudTimer.cpp:31 (from the retail create 0x526c18: type 0x46a, slot 7, empty label)
   HudTimerEvent() { type = 0x46a; slot = 7; label[0] = 0; }
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(HudTimerEvent);
};

#endif
