// Reconstruction (partial file e2). Retail 1.000 0x421ce8-0x422014: ScoreColumnInfoEvent.
// File name "PlayerManager.cpp" is a GUESS (confidence 0.4), see PlayerManager_p1.cpp. The class and pack/unpack names are
// from the retail vtable-override names; the name addColumns, the PlayerManager view and all data member names are guesses.
// Layout from retail: SimEvent is 0x20 B; the event's own members start at +0x20 (see PlayerManager_e2.h).
// Partial-file note: getClass is written out and the static `t` stays in the delinked part until the file is whole.
// 160th: declarations now from PlayerManager_p.h (PlayerManager.h; was PlayerManager_e2.h with the stand-in PlayerManagerScoreColumns), so the
// cut parts pa/pb call these functions by the names the draft uses (PlayerManager *, ScoreRep *, const).
#include "simBase.h"
#include "grdFile.h"
#include "PlayerManager_p.h"
// Partial file: IMPLEMENT_PERSISTENT_TAG without the definition of `t` (as PlayerManagerEvents.h, which conflicts with PlayerManager.h)
#define IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(aClass) \
   Persistent::AbstractTaggedClass * aClass::getClass() { return &aClass::t; }

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(ScoreColumnInfoEvent)

// reconstruction (retail 1.000, 0x421cf0): packs as many column texts as fit in 400 bytes, starting at in_firstColumn.
ScoreColumnInfoEvent::ScoreColumnInfoEvent(int destManagerId, PlayerManager *pm, bool in_isPlayer, int in_firstColumn)
{
   isPlayer = in_isPlayer;
   firstColumn = in_firstColumn;
   columnCount = 0;
   type = ScoreColumnInfoEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
   dataSize = 0;

   Vector<char *> *columns = isPlayer ? &pm->playerColumnHeaders : &pm->teamColumnHeaders;
   numColumns = columns->size();
   for (int i = firstColumn; i < numColumns; i++)
   {
      int len = strlen((*columns)[i]) + 1;
      if (dataSize + len > MaxDataSize)
         break;
      columnCount++;
      strcpy(data + dataSize, (*columns)[i]);
      dataSize += len;
   }
}

// reconstruction (retail 1.000, 0x421df0): the receiving side. The count read into `num` is not used in retail.
void ScoreColumnInfoEvent::addColumns(PlayerManager *pm) const
{
   Vector<char *> *columns = isPlayer ? &pm->playerColumnHeaders : &pm->teamColumnHeaders;
   int num = isPlayer ? pm->numPlayerColumns : pm->numTeamColumns;
   int end = firstColumn + columnCount;
   int offset = 0;
   for (int i = firstColumn; i < end; i++)
   {
      int len = strlen(data + offset) + 1;
      char *text = new char[len];
      strcpy(text, data + offset);
      columns->push_back(text);
      offset += len;
   }
}

void ScoreColumnInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->writeFlag(isPlayer);
   bs->write(numColumns);
   bs->write(firstColumn);
   bs->write(columnCount);
   bs->write(dataSize);
   bs->write(dataSize, data);
}

void ScoreColumnInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   isPlayer = bs->readFlag();
   bs->read(&numColumns);
   bs->read(&firstColumn);
   bs->read(&columnCount);
   bs->read(&dataSize);
   bs->read(dataSize, data);
}

