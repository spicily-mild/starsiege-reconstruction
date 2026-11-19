// Reconstruction (partial file e3 of the 1999 PlayerManager file): ScoreRowInfoEvent, retail 1.000 0x422014-0x4222b0.
// Not a 1999 header: in the 1999 file the class was probably declared in the .cpp or a game header (unknown).
// The class name is from the retail vtable-override names (pack/unpack); every data member name, the event-type name and the
// struct ScoreRow are GUESSES. Layout from retail: SimEvent is 0x20 B, own members from +0x20.
#ifndef _PLAYERMANAGER_E3_H_
#define _PLAYERMANAGER_E3_H_
#include "PlayerManagerEvents.h"

#define ScoreRowInfoEventType           SimRangeNum(AppTypeRange, 46)    // 0x460, guessed name

// One scoreboard row as the ctor (0x42201c) and getRow (0x422114) read it: a count at +0 and an array of column strings at +4
// (each new[]-allocated or NULL). Guessed name (confidence 0.3). Callers (retail 0x41c2f8 receive, 0x41c340 send): a player's
// row is at PlayerRep+0xcc, the four team rows at PlayerManager+0x4a8 + 12*team, so the struct is 12 B; the dword at +8 is
// compared with the receiving player's PlayerRep+0xd8 ("send only rows changed since"), hence the guess updateCount.
struct ScoreRow
{
   int numColumns;                       // +0, guessed name
   char **columns;                       // +4, guessed name
   int updateCount;                      // +8, guessed name (confidence 0.3); not used by the event itself
};

class ScoreRowInfoEvent : public SimEvent
{
public:
   enum { MaxTextSize = 800 };           // 0x320, the limit the ctor tests; guessed name

   bool isPlayer;                          // +0x20, sent as one flag bit; guessed name (confidence 0.5): callers pass 1 with a player id
                                         // and a PlayerRep row (0x41c3bd), 0 with a team index 0..3 (0x41c425)
   int id;                               // +0x24, guessed name (player or team id)
   int textSize;                         // +0x28, bytes used in text; guessed name
   char text[MaxTextSize];               // +0x2c, the column strings one after another, each 0-terminated; guessed name
                                         // the event is 0x34c B (callers allocate 0x34c, retail 0x41c38e)

   ScoreRowInfoEvent() {}                // needed by the persistent tag (create()); whether 1999 had it inline is not known
   ScoreRowInfoEvent(int destManagerId, bool isPlayer, int id, ScoreRow *row);
   // retail 0x422114: copies the packed strings back into a row (guessed name, confidence 0.4)
   void getRow(ScoreRow *row);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ScoreRowInfoEvent);
};

#endif
