// Reconstruction (partial file e7). Retail 1.000 0x42275c-0x42286c: CDAudioCommandEvent (getClass, pack, unpack).
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4), see PlayerManager_p3.cpp. Class and member-function names are from
// the retail vtable-override names; data member names are guesses (see PlayerManager_e7.h).
// Partial-file note: getClass is written out and the static `t` (retail 0x6b81d0) stays in the delinked part.
#include "PlayerManager_e7.h"

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(CDAudioCommandEvent)

// reconstruction (retail 1.000, 0x422764)
void CDAudioCommandEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(command);
   bs->write(numArgs);
   for (int i = 0; i < numArgs; i++)
      bs->write(args[i]);
}

// reconstruction (retail 1.000, 0x4227e4): the address is reset to the local PlayerManager after reading.
void CDAudioCommandEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&command);
   bs->read(&numArgs);
   for (int i = 0; i < numArgs; i++)
      bs->read(&args[i]);
   address.set(PlayerManagerId);
}
