// Reconstruction (E1 pilot, partial file: WORK_PACKAGES F1). Retail 1.000 0x420fa8-0x421058: ServerPriorityMessageEvent::unpack, ::pack.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4): the functions sit in the block 0x41b64c-~0x424090 that starts with the
// PlayerManager class (58 functions) and holds the network events; Tribes' sibling is program/code/PlayerManager.cpp. No retail
// string names the file. Class and member names below are from the retail vtable-override names; `message` is a guessed name.
// Layout from retail: SimEvent is 0x20 B; the text starts at +0x20 (unpack stores the terminator at [this + len + 0x20]).
#include "simBase.h"
#include "bitstream.h"

class ServerPriorityMessageEvent : public SimEvent
{
public:
   char message[256];                    // +0x20, guess: a byte length is sent, so at most 255 characters and the terminator

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ServerPriorityMessageEvent);
};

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
