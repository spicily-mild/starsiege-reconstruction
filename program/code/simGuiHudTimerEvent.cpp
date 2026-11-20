// Reconstruction (retail 1.000, Starsiege-only; work draft). HudTimerEvent pack/unpack, retail 0x5269b0-0x526b28. Same 1999 file as
// HudMtrTimer (the static initialiser 0x526b28 builds the three-slot timer array, whose element constructor 0x526ba4 sets expired = 1,
// and the persistent tag record 0x526ba8; both are compiler output and not written here). Names are GUESSES, see simGuiHudTimerEvent.h.
#include "simGuiHudTimerEvent.h"

// 0x5269b0 (slot 6)
void HudTimerEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->writeInt(slot, 3);
   bs->writeString(label);
   if (bs->writeFlag(seconds > 0.0f))
      bs->writeInt((int) (seconds * 4.0f), 14);
   bs->writeFlag(countUp == 1);
}

// 0x526a34 (slot 7)
void HudTimerEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   slot = bs->readInt(3);
   bs->readString(label);
   if (bs->readFlag())
      seconds = (float) bs->readInt(14) * 0.25f;
   else
      seconds = -1.0f;
   countUp = bs->readFlag() ? 1 : 0;
   address.set(0x275, 0);
}
