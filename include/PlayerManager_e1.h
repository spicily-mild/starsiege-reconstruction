// Reconstruction (partial file e1 of the guessed "PlayerManager.cpp"): declaration of PlayerReadyEvent, retail 1.000 0x421b88-0x421ce8.
// Not a 1999 header: in the 1999 file this class was probably declared in the .cpp or a game header (unknown).
#ifndef _PLAYERMANAGER_E1_H_
#define _PLAYERMANAGER_E1_H_
#include "PlayerManagerEvents.h"

#define PlayerReadyEventType            SimRangeNum(AppTypeRange, 36)    // 0x456, guessed name

// Class name from the retail vtable-override names (PlayerReadyEvent::pack / ::unpack); data member names are guesses.
class PlayerReadyEvent : public SimEvent
{
public:
   int playerId;                         // +0x20, guessed name (confidence 0.5): second ctor argument, sent as 4 bytes
   bool ready;                           // +0x24, guessed name (confidence 0.5): sent as one byte, read through StreamIO::read(bool *)
   int value;                            // +0x28, guessed name (confidence 0.2): the ctor clears it; sent as 4 bytes; the event is 0x2c B

   // retail 0x421b90: destManagerId in edx, playerId in ecx, ready at [ebp+8]
   PlayerReadyEvent(int destManagerId = 0, int playerId = 0, bool ready = false);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerReadyEvent);
};

#endif
