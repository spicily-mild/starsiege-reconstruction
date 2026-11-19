// Reconstruction (partial file e1). Retail 1.000 0x421b88-0x421ce8: the event class PlayerReadyEvent.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4): see PlayerManager_p1.cpp. Class and member-function names are from
// the retail vtable-override names; data member names and the event-type name are guesses (see PlayerManager_e1.h).
// Layout from retail: SimEvent is 0x20 B (Tribes layout); the event's own members start at +0x20.
// Partial-file note: getClass() is written without the definition of the static `t` (IMPLEMENT_PERSISTENT_TAG in the 1999 file).
#include "PlayerManager_e1.h"

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(PlayerReadyEvent)

// reconstruction (retail 1.000, 0x421b90): the unnamed function is the constructor (it stores the vtable 0x6b8bc8 and
// the type 0x456); no static post() follows it.
PlayerReadyEvent::PlayerReadyEvent(int destManagerId, int in_playerId, bool in_ready)
{
   type = PlayerReadyEventType;
   playerId = in_playerId;
   ready = in_ready;
   value = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerReadyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
   bs->write(ready);
   bs->write(value);
}

void PlayerReadyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
   bs->read(&ready);
   bs->read(&value);
}
