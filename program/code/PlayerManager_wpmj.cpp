// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): the member that adds a joining player,
// retail 0x41cd88, 1988 B. NOT swapped: compile and per-function diff only (its literals and the file statics belong to
// the whole 1999 file). No Tribes counterpart file; the sibling for intent is tribes/program/code/PlayerManager.cpp
// (PlayerManager::clientAdded). All names are guesses unless noted; offsets are from retail.
#include "simBase.h"
#include "simEv.h"
#include "console.h"
#include "tVector.h"
#include "simTagDictionary.h"
#include "netCSDelegate.h"

#define PlayerManagerId                 SimRangeNum(AppIdRange, 115)     // 0x273, guessed name (PlayerManagerEvents.h)
#define GameInfoEventType               SimRangeNum(AppTypeRange, 61)    // 0x46f, name after the class, GUESS (0.5)
#define CDAudioCommandEventType         SimRangeNum(AppTypeRange, 63)    // 0x471, name after the class, GUESS (0.5)
#define IDSTR_CONSOLE_JOIN              0x2006e                          // tables/tag_refs_retail.csv
#define IDSTR_UNKNOWN                   0x1fc77                          // tables/tag_refs_retail.csv
#define CSDelegateId                    35                               // 0x23; Tribes' SimCSDelegateId is SimIdRange+34: name GUESS (0.4)

void expandEscape(char *dest, const char *src);   // console/code/consoleInternal.cpp, retail 0x5d4d5c

// retail 0x74d85c: a global byte also read by ESMain, the cameras, Tank and PlayerPacketStreamClient::onRemove; when set this
// function runs no motd.cs and sends no GameInfoEvent, and 0x41ccc0 skips the team choice. Name GUESS (0.2).
extern bool gPlaybackMode;

// reconstruction (retail 1.000, 0x41ce04): the three dwords at ClientRep+0xcc are cleared first (a member with a
// constructor), in the order +4, +8, +0; 0x41b64c(&rep->score, numPlayerColumns) sizes it.
struct ScoreRep
{
   int numColumns;                       // +0 GUESS (0.5): 0x41b64c stores its argument here and allocates that many strings
   char **scoreColumns;                  // +4 (PlayerManager_wip.cpp: ClientRep+0xd0)
   int scoreSequence;                    // +8 (Tribes name; ClientRep+0xd4)

   ScoreRep() { scoreColumns = NULL; scoreSequence = 0; numColumns = 0; }
   void setColumns(int n);               // retail 0x41b64c, GUESS (0.4)
};

class PlayerPSC;

struct ClientRep
{
   int id;                               // +0
   char name[64];                        // +0x04
   char address[32];                     // +0x44 GUESS (0.5): CSDelegate::getConnectionString(id), cut to 31
   char squad[64];                       // +0x64 GUESS (0.3): the fourth stack argument, else tag 0x1fc77
   BYTE team;                            // +0xa4 GUESS (0.5): result of 0x41ccc0(team)
   int unknownA8;                        // +0xa8
   int unknownAC;                        // +0xac
   int unknownB0;                        // +0xb0
   int unknownB4;                        // +0xb4
   bool flagB8;                          // +0xb8: 1 in the ctor, then the last argument
   int unknownBC;                        // +0xbc
   int unknownC0;                        // +0xc0
   SimObject *psc;                       // +0xc4: the stream's object named "PlayerPSC"
   bool flagC8;                          // +0xc8
   ScoreRep score;                       // +0xcc
   int lastScoreSequence;                // +0xd8 (Tribes name)
   int vehicleSize;                      // +0xdc GUESS (0.4): passed last to PlayerSelectVehicleEvent::post
   int vehicleData;                      // +0xe0 GUESS (0.4): passed fourth

   ClientRep();
};

inline ClientRep::ClientRep()
{
   id = 0;
   name[0] = 0;
   address[0] = 0;
   squad[0] = 0;
   team = 0;
   unknownA8 = 0;
   unknownAC = 0;
   unknownB0 = 0;
   unknownB4 = 0;
   flagC8 = false;
   flagB8 = true;
   unknownBC = 0;
   unknownC0 = 0;
   psc = NULL;
   vehicleSize = 0;
   vehicleData = 0;
   lastScoreSequence = -1;
}

// reconstruction (retail 1.000, 0x41d0f8): 0x128 B event, vtable 0x6b8dd0, type 0x471. Class name from the project's class
// table (CDAudioCommandEvent, 296 B, vtable 0x6b8dd0); the constructor is inline here. Member names GUESS (0.3).
class CDAudioCommandEvent : public SimEvent
{
public:
   int command;                          // +0x20: 1 in the ctor, 0 when the server sends its track list
   int count;                            // +0x24
   int ids[64];                          // +0x28

   CDAudioCommandEvent() { type = CDAudioCommandEventType; command = 1; count = 0; }
   DECLARE_PERSISTENT(CDAudioCommandEvent);
};

// reconstruction (retail 1.000, 0x41d394): 0x420 B event, vtable 0x6b8d9c, type 0x46f. Class name from the project's class
// table (GameInfoEvent, 1056 B, vtable 0x6b8d9c); the constructor is inline at both uses. Member name GUESS (0.4).
class GameInfoEvent : public SimEvent
{
public:
   char text[0x400];                     // +0x20

   GameInfoEvent(int destManagerId = 0, const char *in_text = NULL)
   {
      type = GameInfoEventType;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(PlayerManagerId, destManagerId);
      if (in_text && *in_text)
      {
         strncpy(text, in_text, 0x3ff);
         text[0x3ff] = 0;
      }
      else
         text[0] = 0;
   }
   DECLARE_PERSISTENT(GameInfoEvent);
};

class PlayerAddEvent
{
public:
   static void post(SimManager *manager, ClientRep *pr, int destManagerId);   // retail 0x421868
};

class PlayerSelectVehicleEvent
{
public:
   static void post(SimManager *manager, int destManagerId, int vehicle, int data, int size);   // retail 0x421370
};

class PlayerManager : public SimObject
{
public:
   int missionEndCount;                  // +0x4c GUESS (0.4) (PlayerManager_wpmm.cpp)
   bool missionEnded;                    // +0x50 GUESS (0.5) (PlayerManager_wpmm.cpp)
   char pad51[0x58 - 0x51];
   char gameInfo[0x400];                 // +0x58 GUESS (0.4): text sent to a joining player in a GameInfoEvent, after the motd
   Vector<int> cdTracks;                 // +0x458 GUESS (0.4): copied into the CDAudioCommandEvent sent to the new player
   Vector<ClientRep *> clients;          // +0x468 (array at +0x474)
   int numTeamColumns;                   // +0x478
   char padB[0x48c - 0x47c];
   int numPlayerColumns;                 // +0x48c

   BYTE pickTeam(BYTE team);             // retail 0x41ccc0: counts the players per team and returns the emptiest, GUESS (0.4)
   void uniqueName(const char *name, char *out);   // retail 0x41d54c ("%s%d"), GUESS (0.4)
   void setPlayerVehicle(int data, int size, int id);   // retail 0x420778
   void clientAdded(int id, const char *name, const char *squad, BYTE team, int vehicleSize, int vehicleData, bool flag);
};

// reconstruction (retail 1.000, 0x41cd88, 1988 B with padding): equal to retail apart from relocations (port_file EXACT,
// 1984 of 1984 B; its literals equal retail 0x6b8481-0x6b84ea in order). Name from the Tribes sibling
// (PlayerManager::clientAdded): GUESS (0.5). Argument names are guesses (0.3-0.4): the last two before `flag` go to
// setPlayerVehicle (0x420778) as its first two arguments in swapped order. The 1999 scripts define player::onAdd(%this)
// (missionStdLib.cs, ctfStdLib.cs, tagStdLib.cs); motd.cs sets $motd, which is said to the new player and put in front of
// gameInfo when both fit in the event's 0x400 bytes.
void PlayerManager::clientAdded(int id, const char *name, const char *squad, BYTE team, int vehicleSize, int vehicleData, bool flag)
{
   char nameBuf[80];
   char squadBuf[80];
   char idBuf[64];
   char argBuf[64];
   char infoBuf[0x400];

   expandEscape(nameBuf, name);
   expandEscape(squadBuf, squad);
   Console->printf("%s %d %d \"%s\" \"%s\"", SimTagDictionary::getString(IDSTR_CONSOLE_JOIN), id, team, nameBuf, squadBuf);

   ClientRep *rep = new ClientRep;
   rep->id = id;
   rep->team = pickTeam(team);
   rep->vehicleSize = 0;
   rep->vehicleData = 0;
   rep->unknownC0 = 0;
   rep->unknownA8 = 0;
   rep->unknownAC = 0;
   rep->unknownB0 = 0;
   rep->unknownB4 = 0;
   rep->unknownBC = 0;
   rep->flagB8 = flag;
   rep->score.setColumns(numPlayerColumns);

   Net::CSDelegate *delegate = dynamic_cast<Net::CSDelegate *>(manager->findObject(CSDelegateId));
   strcpy(rep->address, SimTagDictionary::getString(manager, IDSTR_UNKNOWN));
   if (delegate)
   {
      const char *conn = delegate->getConnectionString(id);
      if (conn)
      {
         memcpy(rep->address, conn, (strlen(conn) + 1 > 32) ? 32 : strlen(conn) + 1);
         rep->address[31] = 0;
      }
   }
   SimGroup *stream = (SimGroup *)manager->findObject(rep->id);
   rep->psc = stream->findObject("PlayerPSC");
   uniqueName(name, rep->name);
   if (squad && *squad)
   {
      strncpy(rep->squad, squad, 63);
      rep->squad[63] = 0;
   }
   else
      strcpy(rep->squad, SimTagDictionary::getString(IDSTR_UNKNOWN));

   int i;
   for (i = 0; i < clients.size(); i++)
   {
      PlayerAddEvent::post(manager, rep, clients[i]->id);
      PlayerAddEvent::post(manager, clients[i], rep->id);
      PlayerSelectVehicleEvent::post(manager, rep->id, clients[i]->id, clients[i]->vehicleData, clients[i]->vehicleSize);
   }
   clients.push_back(rep);
   PlayerAddEvent::post(manager, rep, rep->id);
   setPlayerVehicle(vehicleData, vehicleSize, rep->id);

   if (cdTracks.size())
   {
      CDAudioCommandEvent *ev = new CDAudioCommandEvent;
      ev->count = cdTracks.size();
      for (int j = 0; j < cdTracks.size(); j++)
         ev->ids[j] = cdTracks[j];
      ev->command = 0;
      ev->flags.set(SimEvent::Guaranteed);
      ev->flags.set(SimEvent::Ordered);
      ev->address.set(PlayerManagerId, rep->id);
      manager->postCurrentEvent(ev);
   }
   if (missionEnded)
   {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->flags.set(SimEvent::Guaranteed);
      ev->flags.set(SimEvent::Ordered);
      ev->message = 4;
      ev->address.set(PlayerManagerId, rep->id);
      manager->postCurrentEvent(ev);
   }

   const char *motd = NULL;
   if (!gPlaybackMode)
   {
      Console->executef(2, "exec", "motd.cs");
      motd = Console->getVariable("motd");
      if (motd && strlen(motd) > 0)
      {
         sprintf(idBuf, "%d", rep->id);
         Console->executef(4, "say", idBuf, "0", motd);
      }
   }
   if (Console->isFunction("player::onAdd"))
   {
      sprintf(argBuf, "%d", rep->id);
      Console->executef(2, "player::onAdd", argBuf);
   }
   if (!gPlaybackMode)
   {
      bool fits = false;
      if (motd && strlen(motd) > 0)
      {
         if (strlen(motd) + strlen(gameInfo) + 30 < 0x400)
            fits = true;
      }
      if (fits)
      {
         sprintf(infoBuf, "<Jc><F2>%s<Jl>\n\n%s", motd, gameInfo);
         GameInfoEvent *ev = new GameInfoEvent(rep->id, infoBuf);
         manager->postCurrentEvent(ev);
      }
      else
      {
         GameInfoEvent *ev = new GameInfoEvent(rep->id, gameInfo);
         manager->postCurrentEvent(ev);
      }
   }
}
