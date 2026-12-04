// Reconstruction (partial file e3). Retail 1.000 0x422014-0x4222b0: ScoreRowInfoEvent of the 1999 PlayerManager file
// (file name "PlayerManager.cpp" is a GUESS, see PlayerManager_p3.cpp). The class name is from the retail vtable-override
// names; data member names, ScoreRow, getRow and the event-type name are guesses (PlayerManager_e3.h).
// Partial-file note: getClass is written out; the static `t` stays in the delinked part until the file is whole.
// 160th: declarations now from PlayerManager_p.h (PlayerManager.h; was PlayerManager_e3.h with the stand-in ScoreRow), so the
// cut parts pa/pb call these functions by the names the draft uses (PlayerManager *, ScoreRep *, const).
#include "simBase.h"
#include "grdFile.h"
#include "PlayerManager_p.h"
// Partial file: IMPLEMENT_PERSISTENT_TAG without the definition of `t` (as PlayerManagerEvents.h, which conflicts with PlayerManager.h)
#define IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(aClass) \
   Persistent::AbstractTaggedClass * aClass::getClass() { return &aClass::t; }

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(ScoreRowInfoEvent)

// reconstruction (retail 1.000, 0x42201c): packs the row's column strings into text, stopping at 800 bytes.
ScoreRowInfoEvent::ScoreRowInfoEvent(int destManagerId, bool in_isPlayer, int in_id, ScoreRep *row)
{
   isPlayer = in_isPlayer;
   id = in_id;
   textSize = 0;
   type = ScoreRowInfoEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);

   for (int i = 0; i < row->numColumns; i++)
   {
      int len = row->scoreColumns[i] ? strlen(row->scoreColumns[i]) : 0;
      if (textSize + len + 1 > MaxTextSize)
         break;
      if (len)
         strcpy(text + textSize, row->scoreColumns[i]);
      else
         text[textSize] = 0;
      textSize += len + 1;
   }
}

// reconstruction (retail 1.000, 0x422114): the reverse of the ctor's loop.
void ScoreRowInfoEvent::getRow(ScoreRep *row) const
{
   int pos = 0;
   for (int i = 0; i < row->numColumns; i++)
   {
      if (pos >= textSize)
         break;
      int len = strlen(text + pos);
      delete [] row->scoreColumns[i];
      row->scoreColumns[i] = NULL;
      if (len)
      {
         row->scoreColumns[i] = new char[len + 1];
         strcpy(row->scoreColumns[i], text + pos);
      }
      pos += len + 1;
   }
}

void ScoreRowInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->writeFlag(isPlayer);
   bs->write(id);
   bs->write(textSize);
   bs->write(textSize, text);
}

void ScoreRowInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   isPlayer = bs->readFlag();
   bs->read(&id);
   bs->read(&textSize);
   bs->read(textSize, text);
}
