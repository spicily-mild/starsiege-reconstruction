// Reconstruction (E1 pilot, partial file: WORK_PACKAGES F1). Retail 1.000 0x420f90-0x4211e8.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4): the functions sit in the block 0x41b64c-~0x424090 that starts with the
// PlayerManager class (58 functions) and holds the network events; Tribes' sibling is program/code/PlayerManager.cpp. No retail
// string names the file. Class and member-function names are from the retail vtable-override names; data member names are guesses.
// Layout from retail: SimEvent is 0x20 B (Tribes layout); the events' own members start at +0x20.
// Partial-file note: in the 1999 file each getClass() came from IMPLEMENT_PERSISTENT_TAG, which also defines the static `t`
// (in _DATA, built by the file's startup code). Here getClass is written out and `t` stays in the delinked part until the
// file is whole.
#include "simBase.h"
#include "bitstream.h"

#define PlayerManagerId                 SimRangeNum(AppIdRange, 115)     // 0x273, guessed name
#define MissionEndNotifyEventType       SimRangeNum(AppTypeRange, 44)    // 0x45e, guessed name

class GameStatusEvent : public SimEvent
{
public:
   DECLARE_PERSISTENT(GameStatusEvent);
};

class PlayerResumeEvent : public SimEvent
{
public:
   DECLARE_PERSISTENT(PlayerResumeEvent);
};

class ServerPriorityMessageEvent : public SimEvent
{
public:
   char message[256];                    // +0x20, guess: a byte length is sent, so at most 255 characters and the terminator

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ServerPriorityMessageEvent);
};

class MissionEndNotifyEvent : public SimEvent
{
public:
   char *message;                        // +0x20, allocated by the ctor and unpack; freed by the dtor (0x423ef4)

   MissionEndNotifyEvent(int destManagerId = 0, const char *msg = NULL);
   ~MissionEndNotifyEvent() { delete [] message; }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(MissionEndNotifyEvent);
};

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

// 1999: `message` is left unset when the text is empty (retail stores it only after the length test).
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
