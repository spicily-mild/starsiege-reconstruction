// Reconstruction (E1 pilot, partial file p3: WORK_PACKAGES F1). Retail 1.000 0x4216c0-0x421b88.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4): the functions sit in the block 0x41b64c-~0x424090 that starts with the
// PlayerManager class (58 functions) and holds the network events; Tribes' sibling is program/code/PlayerManager.cpp. No retail
// string names the file. Class and member-function names are from the retail vtable-override names; data member names are guesses.
// Layout from retail: SimEvent is 0x20 B (Tribes layout); the events' own members start at +0x20.
// Partial-file note: in the 1999 file each getClass() came from IMPLEMENT_PERSISTENT_TAG, which also defines the static `t`
// (in _DATA, built by the file's startup code). Here getClass is written out and `t` stays in the delinked part until the
// file is whole.
#include "PlayerManagerEvents.h"

void PlayerInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
   bs->read(&len);
   bs->read(len, name2);
   name2[len] = 0;
   bs->read(&byteValue);
}

void PlayerInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
   len = strlen(name2);
   bs->write(len);
   bs->write(len, name2);
   bs->write(byteValue);
}

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(PlayerAddEvent)

// retail 1.000: Guaranteed as well as Ordered (Tribes: Ordered only).
PlayerAddEvent::PlayerAddEvent()
{
   type = PlayerAddEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
}

void PlayerAddEvent::post(SimManager *manager, PlayerManager::PlayerRep *pr, int destManagerId)
{
   PlayerAddEvent *ev = new PlayerAddEvent();

   ev->pid = pr->id;
   strcpy(ev->name, pr->name);
   strcpy(ev->name2, pr->name2);
   ev->value1 = pr->value1;
   ev->value2 = pr->value2;
   ev->byteValue = pr->byteValue;

   ev->address.objectId = PlayerManagerId;
   ev->address.managerId = destManagerId;

   manager->postCurrentEvent(ev);
}

void PlayerAddEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(pid);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
   len = strlen(name2);
   bs->write(len);
   bs->write(len, name2);
   bs->write(byteValue);
   bs->write(value1);
   bs->write(value2);
}

void PlayerAddEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&pid);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
   bs->read(&len);
   bs->read(len, name2);
   name2[len] = 0;
   bs->read(&byteValue);
   bs->read(&value1);
   bs->read(&value2);

   address.objectId = PlayerManagerId;
}

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(PlayerRemoveEvent)

// retail 1.000: Guaranteed as well as Ordered (Tribes: Ordered only); otherwise as Tribes' MainPlayerManager.cpp.
PlayerRemoveEvent::PlayerRemoveEvent()
{
   type = PlayerRemoveEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
}

void PlayerRemoveEvent::post(SimManager *manager, int removeId, int destManagerId)
{
   PlayerRemoveEvent *ev = new PlayerRemoveEvent();

   ev->pid = removeId;
   ev->address.objectId = PlayerManagerId;
   ev->address.managerId = destManagerId;

   manager->postCurrentEvent(ev);
}

void PlayerRemoveEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(pid);
}

void PlayerRemoveEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&pid);
   address.objectId = PlayerManagerId;
}


// Not swapped yet: MissionInfoEvent::MissionInfoEvent (0x4214d8) and PlayerInfoEvent::PlayerInfoEvent (0x421608) compile exact,
// but their "" literals are the last bytes of the 1999 file's own _DATA before the template strings (0x6b889c-0x6b889e, next string
// at 0x6b889f), so an object holding them would end mid-dword (HARNESS.md, partial files). They join when the file is whole.
#if 0
MissionInfoEvent::MissionInfoEvent(int destManagerId, const char *in_name)
{
   type = MissionInfoEventType;
   strncpy(name, in_name ? in_name : "", 63);
   name[63] = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

PlayerInfoEvent::PlayerInfoEvent(int destManagerId, int in_playerId, const char *in_name, const char *in_name2, BYTE in_byteValue)
{
   type = PlayerInfoEventType;
   byteValue = in_byteValue;
   playerId = in_playerId;
   strncpy(name, in_name ? in_name : "", 63);
   name[63] = 0;
   strncpy(name2, in_name2 ? in_name2 : "", 63);
   name2[63] = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}
#endif
