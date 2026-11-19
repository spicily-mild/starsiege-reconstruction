// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): the first thirteen functions, 0x41b64c-0x41bef0
// (score record alloc/free, constructor, destructor, message queue, map view offset, priority messages, onAdd/onRemove).
// NOT swapped: compile and per-function diff only (the 1999 file's literals and statics are shared with the rest of it).
// No Tribes counterpart file; sibling for intent is tribes/program/code/PlayerManager.cpp. Every name here is a GUESS
// (confidence in each comment) unless marked retail; offsets and sizes are from retail (RTTI: PlayerManager 1260 B).
#include "simBase.h"
#include "simEv.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "tString.h"
#include "m_point.h"

// reconstruction (retail 1.000, 0x41b64c alloc / 0x41b68c free; array ctor/dtor of PlayerManager::teams 0x422fd0/0x422fe0):
// one score record (a column string per score column). Name GUESS (0.3), as in PlayerManager_wpms.cpp.
struct ScoreRep
{
   int numColumns;                       // +0
   char **scoreColumns;                  // +4
   int scoreSequence;                    // +8
   ScoreRep() { numColumns = 0; scoreColumns = NULL; scoreSequence = 0; }
   ~ScoreRep() { free(); }
   void alloc(int columns);              // 0x41b64c
   void free();                          // 0x41b68c
};

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   // reconstruction: the player record; PlayerManagerEvents.h names it PlayerManager::PlayerRep (PlayerAddEvent::post).
   struct PlayerRep
   {
      int id;                            // +0
      char name[96];                     // +0x04
      char name2[64];                    // +0x64
      BYTE byteValue;                    // +0xa4 (ANDed with the mask of sendPriorityMessage: a team mask? GUESS 0.3)
      int value1;                        // +0xa8
      int value2;                        // +0xac
      char padB0[0xbc - 0xb0];
      SimObject *playerObj;              // +0xbc (deleted with the client; GUESS 0.4)
      char padC0[0xcc - 0xc0];
      ScoreRep scores;                   // +0xcc
      int lastScoreSequence;             // +0xd8
      int unknownDC;                     // +0xdc
      char *unknownE0;                   // +0xe0 (delete[] when the client goes)
      ~PlayerRep() { delete [] unknownE0; }
   };

   int unknown4c;                        // +0x4c (cleared by the constructor)
   bool unknown50;                       // +0x50
   bool unknown51;                       // +0x51 (cleared by removeAllClients)
   char pad52[0x58 - 0x52];
   bool unknown58;                       // +0x58
   char pad59[0x458 - 0x59];
   Vector<int> unknown458;               // +0x458 (element type unknown; its template code is this file's, 0x42331c)
   Vector<PlayerRep *> clients;           // +0x468
   int numTeamColumns;                   // +0x478
   Vector<char *> teamColumnHeaders;     // +0x47c
   int numPlayerColumns;                 // +0x48c
   Vector<char *> playerColumnHeaders;   // +0x490
   int curScoreSequence;                 // +0x4a0
   bool flag4a4;                         // +0x4a4
   bool flag4a5;                         // +0x4a5
   ScoreRep teams[4];                    // +0x4a8
   bool unknown4d8;                      // +0x4d8 (set by the constructor and by removeAllClients)
   VectorPtr<char *> messageQueue;       // +0x4dc (its template code is Vector<void*>'s, 0x402558: hence VectorPtr; GUESS 0.3)

   PlayerManager();                      // 0x41b6cc
   ~PlayerManager();                     // 0x41b79c (retail name)
   bool onAdd();                         // 0x41bdb0 (retail name)
   void onRemove();                      // 0x41bec4 (retail name)

   void scheduleMessage(SimTime delay);  // 0x41b8a8
   void queueMessage(const char *msg);   // 0x41b940
   void dequeueMessage();                // 0x41b9a0
   void setMapViewOffset(Point2F offset);    // 0x41b9e8
   void sendPriorityMessage(const char *msg, unsigned char teamMask, int playerId, bool excludeLocal);   // 0x41bb3c
   void showPriorityMessage(const char *msg);  // 0x41bc94
   void removeAllClients();              // 0x41bd1c
   void clearScoreBoard();               // 0x41bef4 (PlayerManager_wpms.cpp)
   void initScoreBoard();                // 0x41c03c (PlayerManager_wpms.cpp)
};

#define PLAYERMANAGER_CLASS                  // the whole class is declared below
#include "PlayerManagerEvents.h"
#include "PlayerManager_e5.h"

static bool unknown6b764c = false;       // 0x6b764c (cleared by the constructor, and by onRemove on the server)
static int messageCounter = 0;           // 0x6b7650 (GUESS 0.2: the high word of each scheduled message)
// 0x6b76c0: retail's data image holds (-4096.0f, 4096.0f) here and ESCSDelegate::onAdd stores the same two floats, so it is a
// float pair with a static initializer (in the 1999 file a Point2F-like type without a constructor; here only declared, since a
// Point2F definition would need a run-time constructor). Name GUESS (0.3).
extern Point2F mapViewOffset;

// retail 0x41b9e8 copies the offset to a temporary before each store, then stores x and y: an inline function with a by-value
// Point2F that assigns the fields (a whole-struct copy or set() give other code). Name and form GUESS (0.2).
static inline void setOffset(Point2F offset) { mapViewOffset.x = offset.x; mapViewOffset.y = offset.y; }

extern void flushMapView();              // 0x512b94 (in the HudMapView file; name GUESS 0.2)

// reconstruction (retail 1.000, 0x41b64c, 64 B). Name GUESS (0.3).
void ScoreRep::alloc(int columns)
{
   free();
   numColumns = columns;
   scoreSequence = 0;
   if (numColumns)
   {
      scoreColumns = new char *[numColumns];
      for (int i = 0; i < numColumns; i++)
         scoreColumns[i] = NULL;
   }
}

// reconstruction (retail 1.000, 0x41b68c, 64 B). Name GUESS (0.3).
void ScoreRep::free()
{
   if (scoreColumns)
   {
      for (int i = 0; i < numColumns; i++)
         delete [] scoreColumns[i];
      delete [] scoreColumns;
      scoreColumns = NULL;
      numColumns = 0;
      scoreSequence = 0;
   }
}

// reconstruction (retail 1.000, 0x41b6cc, 208 B). The object id 0x273 is the PlayerManagerId of PlayerManagerEvents.h.
PlayerManager::PlayerManager()
{
   id = PlayerManagerId;
   unknown4c = 0;
   unknown50 = false;
   unknown51 = false;
   numTeamColumns = 0;
   numPlayerColumns = 0;
   curScoreSequence = 1;
   flag4a4 = false;
   flag4a5 = false;
   unknown6b764c = false;
   unknown58 = false;
   unknown4d8 = true;
}

// reconstruction (retail 1.000, 0x41b79c, 268 B; retail name).
PlayerManager::~PlayerManager()
{
   while (messageQueue.size())
      dequeueMessage();
   for (int i = 0; i < clients.size(); i++)
   {
      if (clients[i]->playerObj)
         clients[i]->playerObj->deleteObject();
      delete clients[i];
   }
}

// reconstruction (retail 1.000, 0x41b8a8, 152 B): posts a SimMessageEvent to itself, `delay` seconds from now, with a new
// number in the high word and 0xd in the low word. Name GUESS (0.2).
void PlayerManager::scheduleMessage(SimTime delay)
{
   int msg = (++messageCounter << 16) | 0xd;
   SimMessageEvent::post(this, manager->getCurrentTime() + delay, msg);
}

// reconstruction (retail 1.000, 0x41b940, 96 B). Name GUESS (0.2).
void PlayerManager::queueMessage(const char *msg)
{
   char *copy = new char[strlen(msg) + 1];
   strcpy(copy, msg);
   messageQueue.push_back(copy);
}

// reconstruction (retail 1.000, 0x41b9a0, 72 B). Name GUESS (0.2).
void PlayerManager::dequeueMessage()
{
   if (messageQueue.size())
   {
      delete [] messageQueue.front();
      messageQueue.pop_front();
   }
}

// reconstruction (retail 1.000, 0x41b9e8, 340 B): on the server, sends the offset to every client; on a client, keeps it and
// redraws (`flushTextureCache();`). Name GUESS (0.4, from HudMapViewOffsetEvent).
void PlayerManager::setMapViewOffset(Point2F offset)
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      setOffset(offset);
      for (int i = 0; i < clients.size(); i++)
      {
         HudMapViewOffsetEvent *ev = new HudMapViewOffsetEvent(clients[i]->id, offset);
         manager->postCurrentEvent(ev);
      }
   }
   else
   {
      setOffset(offset);
      flushMapView();
      Console->evaluate("flushTextureCache();", false);
   }
}

// reconstruction (retail 1.000, 0x41bb3c, 344 B): sends a priority message to the player `playerId` and to every client
// whose mask byte (+0xa4) shares a bit with `teamMask`; optionally not to the local client. Name GUESS (0.3).
void PlayerManager::sendPriorityMessage(const char *msg, unsigned char teamMask, int playerId, bool excludeLocal)
{
   int localId;
   if (excludeLocal)
   {
      SimManager *client = SimGame::get()->getManager(SimGame::CLIENT);
      if (client)
         localId = client->getId();
      else
         excludeLocal = false;
   }
   for (int i = 0; i < clients.size(); i++)
   {
      if (excludeLocal && clients[i]->id == localId)
         continue;
      if (clients[i]->id == playerId || (clients[i]->byteValue & teamMask))
      {
         ServerPriorityMessageEvent *ev = new ServerPriorityMessageEvent(clients[i]->id, msg);
         manager->postCurrentEvent(ev);
      }
   }
}

// reconstruction (retail 1.000, 0x41bc94, 136 B): shows a priority message locally (the event is processed at once).
// Name GUESS (0.3).
void PlayerManager::showPriorityMessage(const char *msg)
{
   ServerPriorityMessageEvent ev(manager->getId(), msg);
   processEvent(&ev);
}

// reconstruction (retail 1.000, 0x41bd1c, 148 B). Name GUESS (0.3).
void PlayerManager::removeAllClients()
{
   unknown51 = false;
   for (int i = 0; i < clients.size(); i++)
   {
      if (clients[i]->playerObj)
         clients[i]->playerObj->deleteObject();
      delete clients[i];
   }
   clients.setSize(0);
   clearScoreBoard();
   unknown4d8 = true;
}

// reconstruction (retail 1.000, 0x41bdb0, 276 B; retail name). On the server: two messages to itself at fixed times
// (475170 and 475200 s: the raw floats 0x48e80440, 0x48e80800) and the scoreboard.
bool PlayerManager::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      SimMessageEvent::post(this, 475170.0f, 5);
      SimMessageEvent::post(this, 475200.0f, 6);
      initScoreBoard();
   }
   return true;
}

// reconstruction (retail 1.000, 0x41bec4, 48 B; retail name).
void PlayerManager::onRemove()
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      unknown6b764c = false;
   clearScoreBoard();
   Parent::onRemove();
}
