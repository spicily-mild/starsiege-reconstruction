// Reconstruction (E1 pilot, partial file p2: WORK_PACKAGES F1). Retail 1.000 0x421550-0x421608.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4): the functions sit in the block 0x41b64c-~0x424090 that starts with the
// PlayerManager class (58 functions) and holds the network events; Tribes' sibling is program/code/PlayerManager.cpp. No retail
// string names the file. Class and member-function names are from the retail vtable-override names; data member names are guesses.
// Layout from retail: SimEvent is 0x20 B (Tribes layout); the events' own members start at +0x20.
// Partial-file note: in the 1999 file each getClass() came from IMPLEMENT_PERSISTENT_TAG, which also defines the static `t`
// (in _DATA, built by the file's startup code). Here getClass is written out and `t` stays in the delinked part until the
// file is whole.
#include "PlayerManagerEvents.h"

void MissionInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
}

void MissionInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
}


Persistent::AbstractTaggedClass * PlayerInfoEvent::getClass() { return &PlayerInfoEvent::t; }

