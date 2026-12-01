// Reconstruction (partial file p24, Starsiege-only). Retail 1.000 0x49a00c-0x49a170: WeaponArrayMountEvent::getClass, read, write, unpack
// (slots 5, 0, 1, 7 of vtable 0x6b90e8). Weapon file B (Weapon_c.cpp): read Weapon_p1.cpp for the file bounds. pack (0x49a170) is the twin
// WeaponArrayMountEvent_49a170.cpp. Names are GUESSES (0.3-0.5); the member names mount/weaponType are Weapon.h's.
// unpack evidence (retail): findObject(0x273) is the PlayerManager (PlayerManagerId); findClient(ps +0x3c = ps->getId()) gives the sender's
// PlayerRep; its +0xbc (playerObj) becomes the event's address (SimAddress::set(obj): +0x10 = obj, +0x14 = -1, +0x18 = 0); then
// the two ints are read. As the Tribes MainPlayerManager events do (address set from the sender, not sent).
#include "Weapon.h"
#include "vehicle_p.h"             // Vehicle (W-060: was the stub in Weapon.h)
#include "PlayerManager.h"
#include "bitstream.h"

static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(PlayerManagerId)); }   // as chatScheduler_p0.cpp (GUESS: an inline helper)

Persistent::AbstractTaggedClass *WeaponArrayMountEvent::getClass() { return &WeaponArrayMountEvent::t; }

Persistent::Base::Error WeaponArrayMountEvent::read(StreamIO &sio, int version, int user)
{
   SimEvent::read(sio, version, user);
   sio.read(&mount);
   sio.read(&weaponType);
   return sio.getStatus() == STRM_OK ? Ok : ReadError;
}

Persistent::Base::Error WeaponArrayMountEvent::write(StreamIO &sio, int version, int user)
{
   SimEvent::write(sio, version, user);
   sio.write(mount);
   sio.write(weaponType);
   return sio.getStatus() == STRM_OK ? Ok : WriteError;
}

void WeaponArrayMountEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream)
{
   PlayerManager *pm = findPM(manager);
   PlayerManager::PlayerRep *pr = pm->findClient(ps->getId());
   SimObject *obj = pr->playerObj;
   if (obj)
      address.set(obj);
   bstream->read(&mount);
   bstream->read(&weaponType);
}
