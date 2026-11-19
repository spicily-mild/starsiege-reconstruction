// Reconstruction (partial file e5): declarations for PlayerManager_e5.cpp (retail 1.000 0x4223e4-0x4224b8).
// Not a 1999 header: in the 1999 file these classes were probably declared in the .cpp or a game header (unknown).
// Class names are from the retail vtable-override names; member and helper names are guesses.
#ifndef _PLAYERMANAGER_E5_H_
#define _PLAYERMANAGER_E5_H_
#include "PlayerManagerEvents.h"
#include "m_point.h"

// No event-type defines here: neither class has a constructor or post() inside this retail range (the inline constructor
// of HudMapViewOffsetEvent, type 0x46e, is in 0x41b9e8).

// reconstruction (retail 1.000, 0x419694 / 0x4196bc): functions of another file (just before the PlayerManager block).
// Each loops over the 4 bytes of a table at 0x71e074 and sends / receives each one as a 4-bit int
// (bs->writeInt(table[i], 4) / table[i] = bs->readInt(4)). Names are GUESSES (confidence 0.3), taken from the
// event that carries them; whether they are free functions or static members is unknown.
extern void packHostilities(BitStream *bs);
extern void unpackHostilities(BitStream *bs);

// The event has no members of its own: the state travels in the global table (see above).
class HostilitiesChangedEvent : public SimEvent
{
public:
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(HostilitiesChangedEvent);
};

class HudMapViewOffsetEvent : public SimEvent
{
public:
   Point2I offset;                       // +0x20, guessed name (confidence 0.3): x and y sent as 4-byte values. One Point2I,
                                         // not two ints: the inline constructor in retail 0x41b9e8 copies it as one struct

   HudMapViewOffsetEvent() {}
   // inline in retail 0x41b9e8 (PlayerManager_wpma.cpp): guaranteed, ordered, to the PlayerManager of `managerId`
   HudMapViewOffsetEvent(int managerId, Point2I _offset)
   {
      type = 0x46e;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(0x273, managerId);
      offset = _offset;
   }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(HudMapViewOffsetEvent);
};

#endif
