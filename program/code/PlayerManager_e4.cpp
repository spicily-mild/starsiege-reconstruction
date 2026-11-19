// Reconstruction (partial file e4). Retail 1.000 0x4222b0-0x4223e4.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4), see PlayerManager_p1.cpp. Class and member-function names are
// from the retail vtable-override names; data member names are guesses. HostilitiesChangedEvent::post is a guessed name.
// Partial-file note: getClass() is written out and the static `t` stays in the delinked part until the file is whole.
#include "PlayerManager_e4.h"

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(ScoreInfoRequestEvent)

// reconstruction (retail 1.000, 0x4222b8)
void ScoreInfoRequestEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(value1);
   bs->write(value2);
}

// reconstruction (retail 1.000, 0x422310): value1 is read in place, value2 through a local.
void ScoreInfoRequestEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&value1);
   int v;
   bs->read(&v);
   value2 = v;
}

// reconstruction (retail 1.000, 0x422364): creates a HostilitiesChangedEvent (vtable 0x6b8b2c, 0x20 B, type 0x468) and
// posts it to the PlayerManager of destManagerId. It precedes HostilitiesChangedEvent::getClass (0x4223e4).
void HostilitiesChangedEvent::post(SimManager *manager, int destManagerId)
{
   HostilitiesChangedEvent *ev = new HostilitiesChangedEvent();
   ev->address.set(PlayerManagerId, destManagerId);
   manager->postCurrentEvent(ev);
}
