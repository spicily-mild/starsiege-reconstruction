// Reconstruction (partial file e2 of the guessed "PlayerManager.cpp"): ScoreColumnInfoEvent, retail 1.000 0x421ce8-0x422014.
// Not a 1999 header: in the 1999 file the class was probably declared in the .cpp or a game header (unknown).
// The class name is from the retail vtable-override names; every member name here is a guess.
#ifndef _PLAYERMANAGER_E2_H_
#define _PLAYERMANAGER_E2_H_
#include "PlayerManagerEvents.h"
#include "tVector.h"

#define ScoreColumnInfoEventType        SimRangeNum(AppTypeRange, 45)    // 0x45f, guessed name

// View of the part of the 1999 PlayerManager that ScoreColumnInfoEvent reads (PlayerManagerEvents.h declares PlayerManager
// with its PlayerRep only, and this partial file may not edit it). Retail evidence (0x421cf0, 0x421df0): two 0x14-byte
// groups at +0x478 (flag clear) and +0x48c (flag set), each an int followed by a Vector<char *> (element_count +0,
// array_size +4, array +0xc). All names guessed (confidence 0.4): the scoreboard's player and team column headers
// ($ScoreBoard::PlayerColumnHeader<N> / TeamColumnHeader<N>, missionStdLib.cs initScoreBoard).
struct PlayerManagerScoreColumns
{
   char pad0[0x478];
   int numPlayerColumns;                 // +0x478, guessed name; read by 0x421df0 into an unused local
   Vector<char *> playerColumns;         // +0x47c
   int numTeamColumns;                   // +0x48c, guessed name
   Vector<char *> teamColumns;           // +0x490
};

class ScoreColumnInfoEvent : public SimEvent
{
public:
   enum { MaxDataSize = 400 };           // retail 0x421d99: cmp eax, 0x190 (guessed name)

   bool team;                            // +0x20, guessed name: team columns (true) or player columns (false)
   int numColumns;                       // +0x24, guessed name: size of the sender's column vector
   int firstColumn;                      // +0x28, guessed name: index of the first column in this event
   int columnCount;                      // +0x2c, guessed name: number of columns in this event
   int dataSize;                         // +0x30, guessed name: bytes used in data
   char data[MaxDataSize];               // +0x34, guessed name: the column texts, each with its terminator

   // The defaults are a guess: Persistent::TaggedClass<T>::create() needs a default constructor.
   ScoreColumnInfoEvent(int destManagerId = 0, PlayerManagerScoreColumns *pm = NULL, bool team = false, int firstColumn = 0);
   // retail 0x421df0: guessed name (confidence 0.4); appends the event's columns to the receiver's vector.
   void addColumns(PlayerManagerScoreColumns *pm);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ScoreColumnInfoEvent);
};

#endif
