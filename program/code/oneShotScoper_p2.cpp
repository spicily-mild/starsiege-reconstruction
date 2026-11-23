// Reconstruction (partial file of the OneShotScoper file, Starsiege-only; retail 1.000 0x458a48-0x458a80: packUpdate). See oneShotScoper.cpp.
#include "oneShotScoper_p.h"
#include "console.h"

// 0x458a48 (slot 25)
DWORD OneShotScoper::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   stream->writeInt(kind, 2);
   object->packUpdate(gm, mask, stream);
   return 0;
}
