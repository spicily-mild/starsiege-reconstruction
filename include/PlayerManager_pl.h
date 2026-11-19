// Reconstruction (partial file pl: the tail of the guessed PlayerManager.cpp). Retail 1.000 0x42286c-0x422974.
// Not a 1999 header: in the 1999 file this class was probably declared in the .cpp or a game header (unknown).
#ifndef _PLAYERMANAGER_PL_H_
#define _PLAYERMANAGER_PL_H_
#include "PlayerManagerEvents.h"

// retail 1.000, 0x422ea9 (the file's static initializer): PreLoadEvent's Persistent tag is 0x472. Guessed name.
#define PreLoadEventType                SimRangeNum(AppTypeRange, 64)    // 0x472, guessed name

// Class name from the retail vtable-override names. Member names are guesses (confidence 0.3).
// Layout from retail (0x422874 pack, 0x4228f0 unpack): a string at +0x20, an int at +0xa4; the class is 0xa8 B (the
// Borland type descriptor at 0x423ccc gives tpSize 0xa8). The string's size (132 B) is only the distance to the next
// member: char[128] and an unused int would compile the same here.
// No out-of-line constructor in this run (0x42286c-0x422974): none is declared here.
class PreLoadEvent : public SimEvent
{
public:
   char name[132];                       // +0x20, guessed name; sent as an int length and the bytes
   int value;                            // +0xa4, guessed name

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PreLoadEvent);
};

#endif
