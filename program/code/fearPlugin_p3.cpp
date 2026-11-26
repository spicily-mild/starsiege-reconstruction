// Reconstruction (partial file 3, in the files named fearPlugin*: retail 1.000 0x4ae774-0x4ae904: the net functions of the DropPod
// file, which precedes the FearPlugin file (0x4aec2c is its static constructor pair, see fearPlugin.cpp). Classes DropPod and
// DropPodParamEvent are declared in fearPlugin_p.h. getClass() is written without the definition of the static `t`
// (IMPLEMENT_PERSISTENT in the 1999 file), as in PlayerManager_e1.cpp.
#include "fearPlugin_p.h"

Persistent::AbstractTaggedClass *DropPod::getClass() { return &DropPod::t; }

DWORD DropPod::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   mask;      // retail spills the unused mask parameter to a stack slot; a use of it reproduces that
   stream->write(sizeof(Point3F), &startPos);
   stream->write(sizeof(Point3F), &endPos);
   stream->writeFlag(hasEndPos);
   return 0;
}

void DropPod::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   stream->read(sizeof(Point3F), &startPos);
   stream->read(sizeof(Point3F), &endPos);
   hasEndPos = stream->readFlag();
}

Persistent::AbstractTaggedClass *DropPodParamEvent::getClass() { return &DropPodParamEvent::t; }

void DropPodParamEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(sizeof(Point3F), &pos);
   bs->write(p1);
   bs->write(p2);
   bs->write(p3);
}

void DropPodParamEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(sizeof(Point3F), &pos);
   bs->read(&p1);
   bs->read(&p2);
   bs->read(&p3);
   address.set(0x275, 0);      // GUESS: the id 0x275 (SimRangeNum(AppIdRange, 117), an unnamed manager object)
}
