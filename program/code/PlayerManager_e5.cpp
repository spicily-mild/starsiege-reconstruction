// Reconstruction (partial file e5). Retail 1.000 0x4223e4-0x4224b8.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4): see PlayerManager_p1.cpp. Class and member-function names are
// from the retail vtable-override names; data member names and the two helper names are guesses (PlayerManager_e5.h).
// Layout from retail: SimEvent is 0x20 B; the events' own members start at +0x20.
// Partial-file note: getClass() is written out and the static `t` stays in the delinked part until the file is whole.
// retail 1.000: neither event calls SimEvent::pack/unpack; unpack sets the address to the PlayerManager (manager id 0).
#include "PlayerManager_e5.h"

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(HostilitiesChangedEvent)

void HostilitiesChangedEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   packHostilities(bs);
}

void HostilitiesChangedEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   unpackHostilities(bs);
   address.set(PlayerManagerId, 0);
}

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(HudMapViewOffsetEvent)

void HudMapViewOffsetEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(offset.x);
   bs->write(offset.y);
}

void HudMapViewOffsetEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&offset.x);
   bs->read(&offset.y);
   address.set(PlayerManagerId, 0);
}
