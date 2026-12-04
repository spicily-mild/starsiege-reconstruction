// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): nine scoreboard / event members, 0x41bef4-0x41c5e0 and 0x41ca2c.
// NOT swapped: compile and per-function diff only (string literals and file statics shared with the rest of the 1999 file).
// No Tribes counterpart file; sibling for intent is tribes/program/code/PlayerManager.cpp. Every name here is a GUESS
// unless marked (curScoreSequence / scoreSequence / lastScoreSequence are Tribes' names, confidence 0.6).
// Offsets are from retail; evidence per member in the comments.
#include "simBase.h"
#include "console.h"
#include "tVector.h"

// reconstruction (retail 1.000, 0x41b64c alloc / 0x41b68c free): 12-byte score record used for each client (+0xcc) and for
// each of the four teams (PlayerManager +0x4a8). Name GUESS (0.3).
struct ScoreRep
{
   int numColumns;                       // +0
   char **scoreColumns;                  // +4
   int scoreSequence;                    // +8
   void alloc(int columns);              // 0x41b64c
   void free();                          // 0x41b68c
};

struct ClientRep
{
   int id;                               // +0
   char name[0x60];                      // +4   (passed to the 0x421608 event constructor; name GUESS 0.4)
   char string64[0x40];                  // +0x64 (second string passed to 0x421608; role unknown)
   bool flagA4;                          // +0xa4 (byte passed to 0x421608; role unknown)
   char padA5[0xcc - 0xa5];
   ScoreRep scores;                      // +0xcc (scoreColumns +0xd0, scoreSequence +0xd4)
   int lastScoreSequence;                // +0xd8
};

class PlayerManager;

// reconstruction (retail 1.000, 0x421608): constructor of the 0xa8-byte event; retail names it PlayerInfoEvent in the map.
class PlayerInfoEvent : public SimEvent
{
public:
   char pad[0xa8 - sizeof(SimEvent)];
   PlayerInfoEvent(int destId, int id, const char *name, const char *string64, bool flagA4);
};

// (2026-12-04: class names ScoreBoardEvent/ScoreEvent were stand-ins for the swapped ScoreColumnInfoEvent/ScoreRowInfoEvent of PlayerManager_e2/e3.cpp.)
// reconstruction (retail 1.000, 0x421cf0 constructor, 0x421df0 apply): 0x1c4-byte event that carries a run of the
// scoreboard's column headers; +0x20 player/team flag, +0x24 total number of columns, +0x28 first column in this event,
// +0x2c number of columns it carries. Name GUESS (0.3).
class ScoreColumnInfoEvent : public SimEvent
{
public:
   char pad0[0x20 - sizeof(SimEvent)];
   bool isPlayer;                        // +0x20
   int totalColumns;                     // +0x24
   int firstColumn;                      // +0x28
   int numColumns;                       // +0x2c
   char pad30[0x1c4 - 0x30];
   ScoreColumnInfoEvent(int id, PlayerManager *pm, bool isPlayer, int firstColumn);
   void addColumns(PlayerManager *pm) const;   // 0x421df0 (was apply (stand-in), 2026-12-04; PlayerManager_e2.cpp)
};

// reconstruction (retail 1.000, 0x42201c constructor, 0x422114 apply): 0x34c-byte event carrying one score record (a
// player's or a team's) to one client; +0x20 player/team flag, +0x24 player id or team index. Name GUESS (0.3).
class ScoreRowInfoEvent : public SimEvent
{
public:
   char pad0[0x20 - sizeof(SimEvent)];
   bool isPlayer;                        // +0x20
   int id;                               // +0x24
   char pad28[0x34c - 0x28];
   ScoreRowInfoEvent(int destId, bool isPlayer, int id, ScoreRep *rep);
   void getRow(ScoreRep *row) const;        // 0x422114 (was apply (stand-in), 2026-12-04; PlayerManager_e3.cpp)
};

// reconstruction (retail 1.000, constructor inline in 0x41c460; vtable 0x6b8ea0): 0x28-byte event, type 0x461, guaranteed
// and ordered, addressed to object 0x273 on the server (Tribes simEvDcl.h: ServerManagerId 2048). Name and both member names GUESS (0.2).
class Event461 : public SimEvent
{
public:
   int targetId;                         // +0x20
   int playerId;                         // +0x24
   Event461(int _targetId, int _playerId)
   {
      targetId = _targetId;
      playerId = _playerId;
      type = 0x461;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(0x273, ServerManagerId);
   }
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};

// reconstruction (retail 1.000, constructor inline in 0x41c51c; vtable 0x6b8e6c): 0xa8-byte event, type 0x472, guaranteed
// and ordered, with a 128-character string and an id. Name and member names GUESS (0.2).
class Event472 : public SimEvent
{
public:
   char text[0x81];                      // +0x20
   int targetId;                         // +0xa4
   Event472(const char *_text, int _targetId)
   {
      type = 0x472;
      strncpy(text, _text, 0x80);
      text[0x80] = 0;
      targetId = _targetId;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
   }
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};

class PlayerManager : public SimObject
{
public:
   char padA[0x468 - sizeof(SimObject)];
   Vector<ClientRep *> clients;          // +0x468 (array at +0x474)
   int numTeamColumns;                   // +0x478
   Vector<char *> teamColumnHeaders;     // +0x47c (array at +0x488)
   int numPlayerColumns;                 // +0x48c
   Vector<char *> playerColumnHeaders;   // +0x490 (array at +0x49c)
   int curScoreSequence;                 // +0x4a0
   bool flag4a4;                         // +0x4a4 (set when a scoreboard event has been received; role GUESS 0.3)
   bool flag4a5;                         // +0x4a5 (cleared by clearScoreBoard; role unknown)
   char pad4a6[2];
   ScoreRep teams[4];                    // +0x4a8

   // +0x44 is SimObject::manager (PlayerManager_wip.cpp reads it for getCurrentTime). Retail posts with a virtual call,
   // slot 0x54 = SimObject::postCurrentEvent; Tribes' SimManager hides that with non-virtual overloads, hence the cast.
   SimObject *eventTarget() { return (SimObject *)manager; }

   void clearScoreBoard();                    // 0x41bef4
   void sendPlayerInfo(ClientRep *cr);        // 0x41bfd0
   void initScoreBoard();                     // 0x41c03c
   void sendScoreBoard(int id);               // 0x41c248
   void onScoreEvent(const ScoreRowInfoEvent *ev);         // 0x41c2f8
   void sendScores(int id);                   // 0x41c340
   void sendScoreInfoRequest(int id);        // 0x41c460 (was sendEvent461 (GUESS), 2026-12-04; PlayerManager_pa.cpp)
   void sendPreLoadEvent();                   // 0x41c51c
   void onScoreBoardEvent(const ScoreColumnInfoEvent *ev); // 0x41ca2c
   void updateScores();                       // 0x41c5e4 (PlayerManager_wip.cpp)
   ClientRep *findClient(int id);             // 0x41d760
};

static bool teamPlay = false;            // 0x6b76b8: $server::TeamPlay (ESCSDelegate::onAdd; name GUESS 0.6; was teamPlay)

// reconstruction (retail 1.000, 0x41bef4, 220 B). Name GUESS (0.5).
void PlayerManager::clearScoreBoard()
{
   int i;
   curScoreSequence = 0;
   if (teamColumnHeaders.size())
   {
      for (i = 0; i < teamColumnHeaders.size(); i++)
         delete [] teamColumnHeaders[i];
      teamColumnHeaders.clear();
   }
   numTeamColumns = 0;
   if (playerColumnHeaders.size())
   {
      for (i = 0; i < playerColumnHeaders.size(); i++)
         delete [] playerColumnHeaders[i];
      playerColumnHeaders.clear();
   }
   numPlayerColumns = 0;
   for (i = 0; i < 4; i++)
      teams[i].free();
   for (i = 0; i < clients.size(); i++)
   {
      clients[i]->scores.free();
      clients[i]->lastScoreSequence = -1;
   }
   flag4a5 = false;
}

// reconstruction (retail 1.000, 0x41bfd0, 108 B): tells every client about one player. Name GUESS (0.4).
void PlayerManager::sendPlayerInfo(ClientRep *cr)
{
   for (int i = 0; i < clients.size(); i++)
   {
      ClientRep *dest = clients[i];
      PlayerInfoEvent *ev = new PlayerInfoEvent(dest->id, cr->id, cr->name, cr->string64, cr->flagA4);
      eventTarget()->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41c03c, 524 B): the console command serverInitScoreBoard ends here (1999 scripts,
// missionStdLib.cs initScoreBoard). Counts $ScoreBoard::PlayerColumnHeader<N> / TeamColumnHeader<N>, keeps the header
// strings, sizes each client's and team's score record and sends the board to every client. Name GUESS (0.5).
void PlayerManager::initScoreBoard()
{
   char buf[256];
   int i, n;
   const char *header;

   clearScoreBoard();

   for (n = 1; ; )
   {
      sprintf(buf, "$ScoreBoard::PlayerColumnHeader%d", n++);
      header = Console->getVariable(buf);
      if (!header || !*header)
         break;
      playerColumnHeaders.push_back(strnew(header));
      if (playerColumnHeaders.size() >= 49)
         break;
   }
   numPlayerColumns = playerColumnHeaders.size();
   if (numPlayerColumns)
      for (i = 0; i < clients.size(); i++)
         clients[i]->scores.alloc(numPlayerColumns);

   if (teamPlay)
   {
      for (n = 1; ; )
      {
         sprintf(buf, "$ScoreBoard::TeamColumnHeader%d", n++);
         header = Console->getVariable(buf);
         if (!header || !*header)
            break;
         teamColumnHeaders.push_back(strnew(header));
         if (teamColumnHeaders.size() >= 49)
            break;
      }
      numTeamColumns = teamColumnHeaders.size();
      if (numTeamColumns)
         for (i = 0; i < 4; i++)
            teams[i].alloc(numTeamColumns);
   }

   for (i = 0; i < clients.size(); i++)
      sendScoreBoard(clients[i]->id);
}

// reconstruction (retail 1.000, 0x41c248, 176 B): sends the column data to one client, as many events as it takes
// (each event reports how many columns it carried), then forces a full score update for that client. Name GUESS (0.4).
void PlayerManager::sendScoreBoard(int id)
{
   int first;
   ScoreColumnInfoEvent *ev;

   first = 0;
   do
   {
      ev = new ScoreColumnInfoEvent(id, this, true, first);
      eventTarget()->postCurrentEvent(ev);
      if (ev->numColumns + first >= numPlayerColumns)
         break;
      first += ev->numColumns;
   } while (1);
   first = 0;
   do
   {
      ev = new ScoreColumnInfoEvent(id, this, false, first);
      eventTarget()->postCurrentEvent(ev);
      if (ev->numColumns + first >= numTeamColumns)
         break;
      first += ev->numColumns;
   } while (1);
   ClientRep *cr = findClient(id);
   if (cr)
      cr->lastScoreSequence = -1;
}

// reconstruction (retail 1.000, 0x41c2f8, 72 B): a received score event is applied to the client's or the team's record.
// Name GUESS (0.4).
void PlayerManager::onScoreEvent(const ScoreRowInfoEvent *ev)
{
   if (ev->isPlayer)
   {
      ClientRep *cr = findClient(ev->id);
      if (cr)
         ev->getRow(&cr->scores);
   }
   else if (teamPlay)
      ev->getRow(&teams[ev->id]);
}

// reconstruction (retail 1.000, 0x41c340, 288 B): sends one client every score record that changed since the sequence it
// last saw (Tribes keeps the same per-client lastScoreSequence). Name GUESS (0.4).
void PlayerManager::sendScores(int id)
{
   int i;
   ClientRep *cr = findClient(id);
   if (!cr)
      return;
   updateScores();
   if (numPlayerColumns)
      for (i = 0; i < clients.size(); i++)
         if (clients[i]->scores.scoreSequence > cr->lastScoreSequence)
         {
            ScoreRowInfoEvent *ev = new ScoreRowInfoEvent(id, true, clients[i]->id, &clients[i]->scores);
            eventTarget()->postCurrentEvent(ev);
         }
   if (numTeamColumns)
      for (i = 0; i < 4; i++)
         if (teams[i].scoreSequence > cr->lastScoreSequence)
         {
            ScoreRowInfoEvent *ev = new ScoreRowInfoEvent(id, false, i, &teams[i]);
            eventTarget()->postCurrentEvent(ev);
         }
   cr->lastScoreSequence = curScoreSequence;
}

// reconstruction (retail 1.000, 0x41c460, 188 B): unless flag4a5 is set, posts an Event461 carrying the event target's id
// (+0x3c of the object at +0x44) and the given id. Name GUESS (0.2).
void PlayerManager::sendScoreInfoRequest(int id)
{
   if (flag4a5)
      return;
   Event461 *ev = new Event461(eventTarget()->getId(), id);
   eventTarget()->postCurrentEvent(ev);
}

// reconstruction (retail 1.000, 0x41c51c, 200 B): when $pref::preLoad is true (the default), posts an Event472 with an empty
// string and the event target's id to object 0x273 on the server manager. Name GUESS (0.3).
void PlayerManager::sendPreLoadEvent()
{
   if (Console->getBoolVariable("$pref::preLoad", true))
   {
      Event472 *ev = new Event472("", eventTarget()->getId());
      ev->address.set(0x273, ServerManagerId);
      eventTarget()->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41ca2c, 156 B): a received scoreboard (column header) event. The first event of a run
// (firstColumn 0) resets the board and sizes the score records; then the event stores its headers. Name GUESS (0.4).
void PlayerManager::onScoreBoardEvent(const ScoreColumnInfoEvent *ev)
{
   int i;
   if (ev->isPlayer)
   {
      if (!ev->firstColumn)
      {
         clearScoreBoard();
         numPlayerColumns = ev->totalColumns;
         if (numPlayerColumns)
            for (i = 0; i < clients.size(); i++)
               clients[i]->scores.alloc(numPlayerColumns);
      }
   }
   else
   {
      if (!ev->firstColumn)
      {
         numTeamColumns = ev->totalColumns;
         for (i = 0; i < 4; i++)
            teams[i].alloc(numTeamColumns);
      }
   }
   ev->addColumns(this);
   flag4a4 = true;
}
