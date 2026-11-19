// Reconstruction (partial file e7): declaration of CDAudioCommandEvent, retail 1.000 0x42275c-0x42286c.
// Not a 1999 header: in the 1999 file the class was probably declared in the .cpp or a game header (unknown).
#ifndef _PLAYERMANAGER_E7_H_
#define _PLAYERMANAGER_E7_H_
#include "PlayerManagerEvents.h"

// Class name from the retail vtable-override names; member names are guesses (confidence 0.4).
// Layout from retail pack/unpack (0x422764, 0x4227e4): two ints at +0x20 and +0x24, then an int array at +0x28 of which
// the first `numArgs` entries are sent. The array bound is a GUESS (no ctor in this run shows the event's size).
class CDAudioCommandEvent : public SimEvent
{
public:
   int command;                          // +0x20, guessed name
   int numArgs;                          // +0x24, guessed name: number of entries of args that are sent
   int args[4];                          // +0x28, guessed name and bound

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(CDAudioCommandEvent);
};

#endif
