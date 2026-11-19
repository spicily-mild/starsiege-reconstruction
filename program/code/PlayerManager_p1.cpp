// Reconstruction (E1 pilot, partial file p1: WORK_PACKAGES F1). Retail 1.000 0x420f90-0x4214d8.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4): the functions sit in the block 0x41b64c-~0x424090 that starts with the
// PlayerManager class (58 functions) and holds the network events; Tribes' sibling is program/code/PlayerManager.cpp. No retail
// string names the file. Class and member-function names are from the retail vtable-override names; data member names are guesses.
// Layout from retail: SimEvent is 0x20 B (Tribes layout); the events' own members start at +0x20.
// Partial-file note: in the 1999 file each getClass() came from IMPLEMENT_PERSISTENT_TAG, which also defines the static `t`
// (in _DATA, built by the file's startup code). Here getClass is written out and `t` stays in the delinked part until the
// file is whole.
#include "PlayerManagerEvents.h"

Persistent::AbstractTaggedClass * GameStatusEvent::getClass() { return &GameStatusEvent::t; }
Persistent::AbstractTaggedClass * PlayerResumeEvent::getClass() { return &PlayerResumeEvent::t; }
Persistent::AbstractTaggedClass * ServerPriorityMessageEvent::getClass() { return &ServerPriorityMessageEvent::t; }

void ServerPriorityMessageEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   bs->read(len, message);
   message[len] = 0;
}

void ServerPriorityMessageEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = strlen(message);
   bs->write(len);
   bs->write(len, message);
}

Persistent::AbstractTaggedClass * MissionEndNotifyEvent::getClass() { return &MissionEndNotifyEvent::t; }

// retail 1.000: `message` is left unset when the text is empty (retail stores it only after the length test).
MissionEndNotifyEvent::MissionEndNotifyEvent(int destManagerId, const char *msg)
{
   type = MissionEndNotifyEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   BYTE len = msg ? strlen(msg) : 0;
   if (len)
   {
      message = new char[len + 1];
      strcpy(message, msg);
   }
   address.set(PlayerManagerId, destManagerId);
}

void MissionEndNotifyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   if (len)
   {
      message = new char[len + 1];
      bs->read(len, message);
      message[len] = 0;
   }
}

void MissionEndNotifyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = message ? strlen(message) : 0;
   bs->write(len);
   if (len)
      bs->write(len, message);
}

Persistent::AbstractTaggedClass * VehicleCreateRequestEvent::getClass() { return &VehicleCreateRequestEvent::t; }

// retail 1.000: no SimEvent::unpack/pack (the address is set here, not sent).
void VehicleCreateRequestEvent::unpack(SimManager *, Net::PacketStream *ps, BitStream *bs)
{
   vehicleId = bs->readInt(8) - 2;
   sourceId = ps->getId();
   address.set(PlayerManagerId, ServerManagerId);
}

void VehicleCreateRequestEvent::pack(SimManager *, Net::PacketStream *, BitStream *bs)
{
   bs->writeInt(vehicleId + 2, 8);
}

Persistent::AbstractTaggedClass * PlayerSuicideEvent::getClass() { return &PlayerSuicideEvent::t; }

void PlayerSuicideEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
}

void PlayerSuicideEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
}

Persistent::AbstractTaggedClass * PlayerSelectVehicleEvent::getClass() { return &PlayerSelectVehicleEvent::t; }

PlayerSelectVehicleEvent::PlayerSelectVehicleEvent(int destManagerId, int in_vehicle, const void *in_data, int size)
{
   type = PlayerSelectVehicleEventType;
   if (!size || !in_data)
   {
      dataSize = 0;
      data = NULL;
   }
   else
   {
      dataSize = size;
      data = new char[size];
      memcpy(data, in_data, size);
   }
   vehicle = in_vehicle;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerSelectVehicleEvent::post(SimManager *manager, int destManagerId, int vehicle, const void *data, int size)
{
   PlayerSelectVehicleEvent *ev = new PlayerSelectVehicleEvent(destManagerId, vehicle, data, size);
   manager->postCurrentEvent(ev);
}

void PlayerSelectVehicleEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&vehicle);
   if (bs->readFlag())
   {
      dataSize = bs->readInt(8);
      data = new char[dataSize];
      bs->read(dataSize, data);
   }
}

void PlayerSelectVehicleEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(vehicle);
   if (bs->writeFlag(dataSize != 0))
   {
      bs->writeInt(dataSize, 8);
      bs->write(dataSize, data);
   }
}

Persistent::AbstractTaggedClass * MissionInfoEvent::getClass() { return &MissionInfoEvent::t; }

