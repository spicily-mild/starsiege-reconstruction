// Reconstruction (partial file pl). Retail 1.000 0x42286c-0x422974: PreLoadEvent getClass, pack, unpack.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4), as in PlayerManager_p1/_p3.cpp. Class and member-function names are
// from the retail vtable-override names; data member names are guesses.
// What follows in retail (0x422974-0x424090) is not here: the file's static initializer (0x422974, builds the 20
// Persistent::TaggedClass t objects), its terminator (0x422edc), communal template functions (0x423004-0x423d24), the events'
// communal deleting destructors (0x423d24-0x423f74) and two CDAudio functions. See work/uc/pl_map.txt.
// Partial-file note: getClass is written out and the static `t` (retail 0x6b8268) stays in the delinked part.
#include "PlayerManager_pl.h"

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(PreLoadEvent)

// reconstruction (retail 1.000, 0x422874): the length goes as a whole int (the other events send a BYTE).
void PreLoadEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   int len = strlen(name);
   bs->write(len);
   if (len)
      bs->write(len, name);
   bs->write(value);
}

// reconstruction (retail 1.000, 0x4228f0)
void PreLoadEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   name[0] = 0;
   int len;
   bs->read(&len);
   if (len)
      bs->read(len, name);
   name[len] = 0;
   bs->read(&value);
   address.set(PlayerManagerId, 0);
}
