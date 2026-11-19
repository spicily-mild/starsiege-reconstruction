// Reconstruction (partial file e3). Retail 1.000 0x422014-0x4222b0: ScoreRowInfoEvent of the 1999 PlayerManager file
// (file name "PlayerManager.cpp" is a GUESS, see PlayerManager_p3.cpp). The class name is from the retail vtable-override
// names; data member names, ScoreRow, getRow and the event-type name are guesses (PlayerManager_e3.h).
// Partial-file note: getClass is written out; the static `t` stays in the delinked part until the file is whole.
#include "PlayerManager_e3.h"

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(ScoreRowInfoEvent)

// reconstruction (retail 1.000, 0x42201c): packs the row's column strings into text, stopping at 800 bytes.
ScoreRowInfoEvent::ScoreRowInfoEvent(int destManagerId, bool in_isPlayer, int in_id, ScoreRow *row)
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
      int len = row->columns[i] ? strlen(row->columns[i]) : 0;
      if (textSize + len + 1 > MaxTextSize)
         break;
      if (len)
         strcpy(text + textSize, row->columns[i]);
      else
         text[textSize] = 0;
      textSize += len + 1;
   }
}

// reconstruction (retail 1.000, 0x422114): the reverse of the ctor's loop.
void ScoreRowInfoEvent::getRow(ScoreRow *row)
{
   int pos = 0;
   for (int i = 0; i < row->numColumns; i++)
   {
      if (pos >= textSize)
         break;
      int len = strlen(text + pos);
      delete [] row->columns[i];
      row->columns[i] = NULL;
      if (len)
      {
         row->columns[i] = new char[len + 1];
         strcpy(row->columns[i], text + pos);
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
