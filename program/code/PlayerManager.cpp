// Reconstruction (retail 1.000, .text 0x41b64c-0x424090): the Starsiege PlayerManager file, whole. File name "PlayerManager.cpp"
// is a GUESS (0.4): the block starts with the PlayerManager class (58 functions) and holds its network events; no retail
// string names the file. No Tribes counterpart file; the sibling for intent is tribes/program/code/PlayerManager.cpp.
// Merged (2026-11-19) from the member files PlayerManager_wip/wpma..wpmt/wpmp.cpp and the swapped partial files
// PlayerManager_p1..p3/e1..e7/pl.cpp (all kept; their comments hold the evidence per function). Function bodies are in retail
// address order (Borland emits functions in source order). Every name is a GUESS (confidence in the member files' comments)
// unless marked retail; class layouts from retail (recon/include/PlayerManager.h). The compiler-made tail after 0x422974 (static
// initializer, template instances, RTTI descriptors, deleting destructors) is not written: it comes from compiling the file.
#include "simBase.h"
#include "grdFile.h"                       // for its literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (header inlines; the 1999 file
                                           // probably got them through a vehicle or terrain header, GUESS)
#include "simEv.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "tString.h"
#include "m_point.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include "simPreLoadManager.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiCtrl.h"
#include "simNetObject.h"
#include "simSetIterator.h"
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include "PlayerManager.h"

// string and object tags (tables/tag_refs_retail.csv)
#define IDSTR_UNKNOWN                   0x1fc77
#define IDSTR_TAB_SCOREBOARD            0x1fcd7
#define IDSTR_SPAWN_LIMIT_REACHED       0x1fd4a
#define IDSTR_FRAG_LIMIT_REACHED        0x1fd4b
#define IDSTR_CONSOLE_KILL              0x2006d
#define IDSTR_CONSOLE_JOIN              0x2006e
#define IDSTR_CONSOLE_DROP              0x2006f
#define IDSTR_CONSOLE_TEAMKILL          0x2007b
#define IDSTR_SERVER_RESET              0x2008a
#define IDSTR_PM_JOINED                 0x5314d
#define IDSTR_PM_LEFT                   0x5314e
#define IDSTR_PM_END_WARN               0x5314f
#define IDGUI_WAIT_ROOM                 0x186b3
#define IDDLG_PRIORITY_MESSAGE          0x1adbc
#define IDDLG_PRIORITY_MESSAGE_HUD      0x1adbd
#define IDCV_60SEC_WARN                 0x72bf7
#define IDCV_30SEC_WARN                 0x72bf8
#define CSDelegateId                    35                               // 0x23; Tribes' SimCSDelegateId is SimIdRange+34: name GUESS (0.4)

int __cdecl stricmp(const char *, const char *);   // retail 0x671af8 (program/code/stdlib.asm in Tribes)
void expandEscape(char *dest, const char *src);    // console/code/consoleInternal.cpp, retail 0x5d4d5c

// ---- other files' functions and globals (names GUESSES; retail addresses)
extern bool gFlag_74d85c;                // 0x74d85c: when set, no motd.cs / GameInfoEvent, no team choice (GUESS 0.1)
extern bool gHostilitiesChanged;         // 0x6b72e0 (GUESS 0.2)
extern BYTE teamHostility[4];            // 0x71e074 (the table HostilitiesChangedEvent sends; GUESS 0.3)
extern int teamIndex(BYTE team);         // 0x4194c4 (1, 2, 4, 8 -> 0..3, else -1; GUESS 0.4)
const char *getTeamName(BYTE team, SimManager *manager);   // 0x4193d0 (GUESS 0.4)
extern void broadcastMessage(SimManager *manager, int channel, int a, const char *msg, int b, int c);   // 0x41b59c (GUESS 0.2)
extern void broadcastSound(SimManager *manager, int channel, int a, const char *msg, int sound);       // 0x41b5d8 (GUESS 0.2)
extern void flushMapView();              // 0x512b94 (in the HudMapView file; GUESS 0.2)
extern void censorString(char *text);    // 0x5596a4 ($pref::ChatCensor; in the chat file; GUESS 0.3)
extern void setGuiFlags(bool a, bool b); // 0x509350 (GUESS 0.1)
extern void fn55ac80();                  // 0x55ac80
extern void exitToShell(bool abortCampaign);   // 0x53b7ec (playDelegate_p.h; was the stand-in closeDialog53b7ec)

// 0x74c2cc / 0x74c2dc: the squad of the campaign player, slot 0 the player (GUESS 0.2)
struct SquadDef
{
   char pad[0xc];
   int aiData;                           // +0xc
   bool active;                          // +0x10
};
struct SquadVehicle { char *data; int size; };
extern SquadDef *squadDefs[4];
extern SquadVehicle squadVehicles[4];

// 0x6e8448: a global object whose +0x50 is the pre-debrief cinematic's file name (GUESS 0.1)
struct MissionBriefInfo
{
   char pad[0x50];
   const char *debriefCinematic;         // +0x50
};
extern MissionBriefInfo *gMissionBriefInfo;

// ---- stubs of other files' classes: only what this file touches (offsets from retail)
class VehicleDefinition                  // retail RTTI: VehicleDefinition 392 B
{
public:
   int id;                               // +4
   char pad008[0x17c - 0x8];
   bool allowed;                         // +0x17c (a definition a player may use; GUESS 0.3)
   virtual ~VehicleDefinition();
};
class HercDefinition : public VehicleDefinition {};   // retail RTTI: 424 B
class TankDefinition : public VehicleDefinition {};   // retail RTTI: 424 B
extern VehicleDefinition *findVehicleDefinition(int id);   // 0x4670c0 (GUESS 0.4)

class VehicleAI { public: char pad[0xa4]; int unknownA4; };

class Vehicle : public SimNetObject      // retail RTTI: Vehicle (stub; dynamic_cast target, descriptor 0x40764c)
{
public:
   char pad[0x200 - sizeof(SimNetObject)];
   int definitionId;                     // +0x200
   char pad204[0x20d - 0x204];
   bool unknown20d;                      // +0x20d
   char pad20e[0x210 - 0x20e];
   int unknown210;                       // +0x210
   char pad214[0x2f4 - 0x214];
   VehicleAI *ai;                        // +0x2f4
   char pad2f8[0x314 - 0x2f8];
   int ownerManagerId;                   // +0x314
   char pad318[0x414 - 0x318];
   float mass;                           // +0x414 (summed against $server::TeamMassLimit; GUESS 0.5)
   float combatValue;                    // +0x418 (summed against $server::TeamCombatValueLimit; GUESS 0.5)
   char pad41c[0x428 - 0x41c];
   int team;                             // +0x428 (written as a dword, read as a byte)
   int unknown42c;                       // +0x42c
   bool missionEnded;                    // +0x430
   char pad431[0x9b8 - 0x431];
   bool unknown9b8;                      // +0x9b8

   void setOwner(int id) { ownerManagerId = id; }
   void setTeam(BYTE t) { team = t; setMaskBits(2); }
   void setUnknown42c(int v) { unknown42c = v; }
   void clearAIUnknown() { ai->unknownA4 = 0; }
   // retail inlines this test twice in 0x41fbd8 (the value is built in a register, 0 or 1). Name and form GUESS (0.3).
   bool canResume() { return !unknown210 && !missionEnded; }
   void unlink();                        // 0x477ac8
   void update4692dc();                  // 0x4692dc
   void unknown47b0a8(int value);        // 0x47b0a8
   void fn4793c4();                      // 0x4793c4
   void squad_47826c();                  // 0x47826c
   const char *getName(int viewerTeam);  // 0x46fca4 (GUESS 0.2)
   void saveToMemory(char **data, int *size);   // 0x479468 (retail name)
   bool withinLimits(float techLevel, float massLimit, float combatLimit);                               // 0x4786fc
   bool withinTeamLimits(float teamMassLimit, float teamMass, float teamCombatLimit, float teamCombat);  // 0x4788c4
};
class Herc : public Vehicle              // retail RTTI: Herc 3360 B (stub)
{
public:
   char padHerc[3360 - 0x9bc];
   Herc(int definitionId, int unknown);  // 0x49adf4
};
class Tank : public Vehicle              // retail RTTI: Tank 3312 B (stub)
{
public:
   char padTank[3312 - 0x9bc];
   Tank(int definitionId, int unknown);  // 0x42edd4
};
extern Vehicle *loadVehicleFromMemory(int size, const void *data);           // 0x467da0 (retail name)
extern void configureVehicle(SimManager *manager, Vehicle *vehicle, bool flag);   // 0x4eedb4 (GuiVehCustController file; GUESS 0.2)

class SquadTable                         // object at 0x74c16c
{
public:
   void clear(int index);                // 0x556fd4
   void set(int index, Vehicle *vehicle);    // 0x557000
};
extern SquadTable gSquadTable;

class PlayerPSC : public SimObject
{
public:
   void setControlObject(Vehicle *obj);  // 0x419a58 (GUESS 0.3)
};

class GhostManagerStub : public SimObject
{
public:
   void setScopeObject(Vehicle *obj);    // 0x6708f4 (Tribes name, Net::GhostManager; GUESS 0.4)
};

// ActionCoordinator (actionCoordinator.h), declared here with only the members this file calls: the full header cannot be
// included yet (its hudManager_p.h stub Vehicle and ChatDispatcher clash with this file's headers; W-032). Was the stand-in Object275/Obj275.
#ifndef ActionCoordinatorId
#define ActionCoordinatorId     0x275
#endif
class ActionCoordinator : public SimObject
{
  public:
   void onGameResume();         // 0x459750 (GUESS name 0.3; was fn459750)
};
class Object27c : public SimObject
{
public:
   struct Info { char pad[0x9e8]; int state; };
   char pad[0x4c - sizeof(SimObject)];
   Info *info;                           // +0x4c
   char pad50[0x54 - 0x50];
   bool unknown54;                       // +0x54
   bool isBusy() { return !unknown54 && info->state == 3; }
};
class Object289 : public SimObject
{
public:
   static Object289 *find(SimManager *manager) { return (Object289 *) manager->findObject(0x289); }
   void addSquadMember(Vehicle *v, float range = 1.0e31f);   // 0x40c798
};
class Object28e : public SimObject       // object 0x28e of the manager (placeholder names, GUESS 0.1)
{
public:
   static Object28e *find(SimManager *manager);   // 0x45bbb8: manager->findObject(0x28e)
   void fn45c3d0();                               // 0x45c3d0
};
// object 0x15 of a client-side manager (placeholder names, GUESS 0.1)
class ClientObject15 : public SimObject
{
public:
   void fn5af408(int arg);               // 0x5af408
};

class CDAudio : public SimObject         // retail RTTI: CDAudio 136 B
{
public:
   void play(int count, const int *tracks);   // 0x55a69c
   virtual void stop();                  // vtable +0x64
   void fn55a7d4();                      // 0x55a7d4
   void fn55a7bc();                      // 0x55a7bc
};

namespace SimGui
{
class WaitRoomDelegate : public Delegate     // retail RTTI name; member-function names GUESSES (0.1-0.3)
{
public:
   void wr_53de1c(int tag);              // 0x53de1c (selects a tab by its tag)
   void wr_53def4(int id, int state);    // 0x53def4
   void wr_53e040(int id);               // 0x53e040
   void wr_53e0c0(int id);               // 0x53e0c0
   void wr_53e130(int id);               // 0x53e130
   void wr_53e188(int id);               // 0x53e188
   void wr_53e1d0();                     // 0x53e1d0
   void wr_53e1ec(void *data);           // 0x53e1ec
};
class PlayDelegate : public Delegate
{
public:
   void onEscape();                      // 0x53b518 (playDelegate_p.h; was the stand-in fn53b518)
};
};

// ---- the file's globals, in retail _DATA order (0x6b764c-0x6b76df). Other files read most of them, so they are not static.
// Names from the $server:: variables ESCSDelegate::onAdd reads into them are GUESSES (0.6); the others GUESSES (0.2-0.5).
bool missionStarted = false;             // 0x6b764c: set when onMissionStart has run (read by Tank, Flyer, Turret, Vehicle)
int messageCounter = 0;                  // 0x6b7650: the high word of each scheduled message (also PlayDelegate 0x53b7ec)
char curMission[64] = { 0 };                // 0x6b7654: the mission being played / cycled to
int maxPlayers = 0;                      // 0x6b7694: $server::MaxPlayers
int spawnLimit = 0;                      // 0x6b7698: $server::SpawnLimit
int fragLimit = 0;                       // 0x6b769c: $server::FragLimit
int timeLimit = 0;                       // 0x6b76a0: $server::TimeLimit (minutes)
int techLevelLimit = 0;                  // 0x6b76a4: $server::TechLevelLimit
float combatValueLimit = 0;              // 0x6b76a8: $server::CombatValueLimit
float massLimit = 0;                     // 0x6b76ac: $server::MassLimit
float teamCombatValueLimit = 0;          // 0x6b76b0: $server::TeamCombatValueLimit
float teamMassLimit = 0;                 // 0x6b76b4: $server::TeamMassLimit
bool teamPlay = false;                   // 0x6b76b8: $server::TeamPlay
bool dropInProgress = true;              // 0x6b76b9: $server::DropInProgress
bool allowMixedTech = true;              // 0x6b76ba: $server::AllowMixedTech
BYTE allowedTeams = 0;                   // 0x6b76bb: mask of the teams a player may join
bool factoryVehOnly = false;             // 0x6b76bc: $server::FactoryVehOnly
// 0x6b76c0: retail's data image holds (-4096.0f, 4096.0f) and no startup code writes it, so it is a float pair without a
// constructor (Point2F has one). Read by HudBaseCtrl, written by ESCSDelegate. Type and name GUESSES (0.3).
struct MapViewOffset { float x, y; };
MapViewOffset mapViewOffset = { -4096.0f, 4096.0f };
const char *versionFormat = "V %d.%d";   // 0x6b76c8 (read by ESCSDelegate::gotMasterServer; GUESS 0.3)
static float lastScoreTime = 0;          // 0x6b76cc (updateScores only)
static int teamIds[4] = { 1, 2, 4, 8 };  // 0x6b76d0: Starsiege's four teams as bits (updateScores only)

// retail 0x41b9e8 copies the offset to a temporary before each store, then stores x and y: an inline function with a by-value
// Point2F that assigns the fields. Name and form GUESS (0.2).
static inline void setOffset(Point2F offset) { mapViewOffset.x = offset.x; mapViewOffset.y = offset.y; }

// retail copies the pointer before pushing strncpy's count, as an inlined function's parameter does (GUESS 0.4)
inline void setCurMission(const char *mission)
{
   strncpy(curMission, mission ? mission : "", 63);
   curMission[63] = 0;
}

// the teams a player may join (BYTE; retail loads 0xf or the mask into a byte register, then widens it). Form GUESS (0.3).
inline BYTE teamMask() { return !teamPlay ? 0xf : allowedTeams; }

// two players of these teams are on the same side (Vehicle::getName 0x46fca4 has the same test). Name and form GUESS (0.3).
inline bool isFriendly(BYTE team1, BYTE team2)
{
   if (!team1 || !team2)
      return false;
   return !(teamHostility[teamIndex(team1)] & team2);
}

// ======== PlayerManager members (retail 0x41b64c-0x420f90)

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
   missionSequence = 0;
   missionEnded = false;
   missionStartRun = false;
   numTeamColumns = 0;
   numPlayerColumns = 0;
   curScoreSequence = 1;
   flag4a4 = false;
   flag4a5 = false;
   missionStarted = false;
   gameInfo[0] = 0;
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
      if (clients[i]->id == playerId || (clients[i]->team & teamMask))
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
   missionStartRun = false;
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
      missionStarted = false;
   clearScoreBoard();
   Parent::onRemove();
}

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
void PlayerManager::sendPlayerInfo(PlayerRep *cr)
{
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *dest = clients[i];
      PlayerInfoEvent *ev = new PlayerInfoEvent(dest->id, cr->id, cr->name, cr->squad, cr->team);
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
      if (ev->columnCount + first >= numPlayerColumns)
         break;
      first += ev->columnCount;
   } while (1);
   first = 0;
   do
   {
      ev = new ScoreColumnInfoEvent(id, this, false, first);
      eventTarget()->postCurrentEvent(ev);
      if (ev->columnCount + first >= numTeamColumns)
         break;
      first += ev->columnCount;
   } while (1);
   PlayerRep *cr = findClient(id);
   if (cr)
      cr->lastScoreSequence = -1;
}

// reconstruction (retail 1.000, 0x41c2f8, 72 B): a received score event is applied to the client's or the team's record.
// Name GUESS (0.4).
void PlayerManager::onScoreEvent(const ScoreRowInfoEvent *ev)
{
   if (ev->isPlayer)
   {
      PlayerRep *cr = findClient(ev->id);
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
   PlayerRep *cr = findClient(id);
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

// reconstruction (retail 1.000, 0x41c460, 188 B): unless flag4a5 is set, posts a ScoreInfoRequestEvent carrying the event target's id
// (+0x3c of the object at +0x44) and the given id. Name GUESS (0.2).
void PlayerManager::sendScoreInfoRequest(int id)
{
   if (flag4a5)
      return;
   ScoreInfoRequestEvent *ev = new ScoreInfoRequestEvent(eventTarget()->getId(), id);
   eventTarget()->postCurrentEvent(ev);
}

// reconstruction (retail 1.000, 0x41c51c, 200 B): when $pref::preLoad is true (the default), posts a PreLoadEvent with an empty
// string and the event target's id to object 0x273 on the server manager. Name GUESS (0.3).
void PlayerManager::sendPreLoadEvent()
{
   if (Console->getBoolVariable("$pref::preLoad", true))
   {
      PreLoadEvent *ev = new PreLoadEvent(eventTarget()->getId(), "");
      ev->address.set(0x273, ServerManagerId);
      eventTarget()->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41c5e4, 1096 B; was PlayerManager_wip.cpp). Name GUESS (0.4).
void PlayerManager::updateScores()
{
   if (lastScoreTime == manager->getCurrentTime())
      return;
   lastScoreTime = manager->getCurrentTime();

   bool changed = false;
   char buf[256];
   int i, c;
   const char *fn, *result;

   if (numPlayerColumns)
   {
      for (i = 0; i < clients.size(); i++)
      {
         for (c = 0; c < numPlayerColumns; c++)
         {
            sprintf(buf, "ScoreBoard::PlayerColumnFunction%d", c + 1);
            fn = Console->getVariable(buf);
            result = NULL;
            if (fn && *fn)
            {
               sprintf(buf, "%s(%d);", fn, clients[i]->id);
               result = Console->evaluate(buf, false);
            }
            if (clients[i]->scores.scoreColumns[c] || result)
            {
               if (!result)
               {
                  delete [] clients[i]->scores.scoreColumns[c];
                  clients[i]->scores.scoreColumns[c] = NULL;
                  clients[i]->scores.scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
               else if (!clients[i]->scores.scoreColumns[c] || stricmp(clients[i]->scores.scoreColumns[c], result))
               {
                  delete [] clients[i]->scores.scoreColumns[c];
                  clients[i]->scores.scoreColumns[c] = strnew(result);
                  clients[i]->scores.scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
            }
         }
      }
   }
   if (numTeamColumns)
   {
      for (i = 0; i < 4; i++)
      {
         for (c = 0; c < numTeamColumns; c++)
         {
            sprintf(buf, "ScoreBoard::TeamColumnFunction%d", c + 1);
            fn = Console->getVariable(buf);
            result = NULL;
            if (fn && *fn)
            {
               sprintf(buf, "%s(%d);", fn, teamIds[i]);
               result = Console->evaluate(buf, false);
            }
            if (teams[i].scoreColumns[c] || result)
            {
               if (!result)
               {
                  delete [] teams[i].scoreColumns[c];
                  teams[i].scoreColumns[c] = NULL;
                  teams[i].scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
               else if (!teams[i].scoreColumns[c] || stricmp(teams[i].scoreColumns[c], result))
               {
                  delete [] teams[i].scoreColumns[c];
                  teams[i].scoreColumns[c] = strnew(result);
                  teams[i].scoreSequence = curScoreSequence + 1;
                  changed = true;
               }
            }
         }
      }
   }
   if (changed && curScoreSequence++ > curScoreSequence)
   {
      // the sequence wrapped: start again (Tribes resets the same way)
      curScoreSequence = 0;
      for (i = 0; i < clients.size(); i++)
      {
         clients[i]->scores.scoreSequence = 0;
         clients[i]->lastScoreSequence = -1;
      }
      for (i = 0; i < 4; i++)
         teams[i].scoreSequence = 0;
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
         numPlayerColumns = ev->numColumns;
         if (numPlayerColumns)
            for (i = 0; i < clients.size(); i++)
               clients[i]->scores.alloc(numPlayerColumns);
      }
   }
   else
   {
      if (!ev->firstColumn)
      {
         numTeamColumns = ev->numColumns;
         for (i = 0; i < 4; i++)
            teams[i].alloc(numTeamColumns);
      }
   }
   ev->addColumns(this);
   flag4a4 = true;
}

// reconstruction (retail 1.000, 0x41cac8, 504 B): for the client `id`: runs the script onMissionStart(id) the first time,
// sends every client a GameStatusEvent, then either handles a VehicleCreateRequestEvent for the client itself or sends
// the client message 0 addressed to object 0x275. Function name GUESS (0.4).
void PlayerManager::missionStart(int id)
{
   PlayerRep *client = findClient(id);
   char buf[10];
   if (!client)
      return;
   if (!missionStartRun)
   {
      itoa(id, buf, 10);
      Console->executef(2, "onMissionStart", buf);
      missionStarted = true;
   }
   missionStartRun = true;
   // buf[10] (twelfth session): with [12] the loop's spilled client pointer was placed before buf; with 9 or 10 bytes every
   // slot equals retail (a 10-byte buffer suits itoa of a non-negative id). OPEN: raw 95.3%, only the register rotation of
   // the stack VehicleCreateRequestEvent's inline SimEvent constructor (retail xor ecx first, here edx). Tried without
   // effect: ctor init list / member order / two ctors, `ev.sourceId = id` after a default ctor, a cast at processEvent.
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      GameStatusEvent *ev = new GameStatusEvent;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
   }
   if (client->flagB8)
   {
      VehicleCreateRequestEvent ev(id);
      ev.address.set(0x273, 0x800);
      processEvent(&ev);
   }
   else
   {
      SimMessageEvent *ev = new SimMessageEvent;
      ev->flags |= SimEvent::Guaranteed;
      ev->flags |= SimEvent::Ordered;
      ev->address.set(0x275, id);
      ev->message = 0;
      manager->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41ccc0, 200 B): the team with the fewest players among the allowed ones; with team play off,
// team 4 (bit 2); with the global 0x74d85c set, the asked-for team. The {0} array is copied from a template at 0x6b76e0.
BYTE PlayerManager::chooseTeam(BYTE team)
{
   if (gFlag_74d85c)
      return team;
   if (!teamPlay)
      return 4;
   int count[4] = { 0, 0, 0, 0 };
   int i;
   for (i = 0; i < clients.size(); i++)
      count[teamIndex(clients[i]->team)]++;
   BYTE mask = !teamPlay ? 0xf : allowedTeams;
   for (i = 0; i < 4; i++)
      if (!((1 << i) & mask))
         count[i] = 30000;
   int best = 0;
   int min = count[0];
   for (i = 1; i < 4; i++)
      if (count[i] < min)
      {
         min = count[i];
         best = i;
      }
   return 1 << best;
}

// reconstruction (retail 1.000, 0x41cd88, 1988 B with padding): equal to retail apart from relocations (port_file EXACT,
// 1984 of 1984 B; its literals equal retail 0x6b8481-0x6b84ea in order). Name from the Tribes sibling
// (PlayerManager::clientAdded): GUESS (0.5). Argument names are guesses (0.3-0.4): the last two before `flag` go to
// setPlayerVehicle (0x420778) as its first two arguments in swapped order. The 1999 scripts define player::onAdd(%this)
// (missionStdLib.cs, ctfStdLib.cs, tagStdLib.cs); motd.cs sets $motd, which is said to the new player and put in front of
// gameInfo when both fit in the event's 0x400 bytes.
void PlayerManager::clientAdded(int id, const char *name, const char *squad, BYTE team, int vehicleDataSize, const void *vehicleData, bool flag)
{
   char nameBuf[80];
   char squadBuf[80];
   char idBuf[64];
   char argBuf[64];
   char infoBuf[0x400];

   expandEscape(nameBuf, name);
   expandEscape(squadBuf, squad);
   Console->printf("%s %d %d \"%s\" \"%s\"", SimTagDictionary::getString(IDSTR_CONSOLE_JOIN), id, team, nameBuf, squadBuf);

   PlayerRep *rep = new PlayerRep;
   rep->id = id;
   rep->team = chooseTeam(team);
   rep->vehicleDataSize = 0;
   rep->vehicleData = 0;
   rep->vehicleDefinition = 0;
   rep->kills = 0;
   rep->deaths = 0;
   rep->spawns = 0;
   rep->ping = 0;
   rep->playerObj = NULL;
   rep->flagB8 = flag;
   rep->scores.alloc(numPlayerColumns);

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
   rep->psc = (PlayerPSC *)stream->findObject("PlayerPSC");
   makeUniqueName(name, rep->name);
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
      PlayerSelectVehicleEvent::post(manager, rep->id, clients[i]->id, clients[i]->vehicleData, clients[i]->vehicleDataSize);
   }
   clients.push_back(rep);
   PlayerAddEvent::post(manager, rep, rep->id);
   setPlayerVehicle(vehicleData, vehicleDataSize, rep->id);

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
   if (!gFlag_74d85c)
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
   if (!gFlag_74d85c)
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

// reconstruction (retail 1.000, 0x41d54c): copies the name (63 chars), and while a player of that name exists appends
// 2..99 to its first 59 chars; an empty name becomes tag string 0x1fc77
// (IDSTR_UNKNOWN, "unknown": Gui.Strings.cs 00130167).
void PlayerManager::makeUniqueName(const char *name, char *out)
{
   if (name && *name)
   {
      char buf[64];
      char base[64];
      strncpy(buf, name, 63);
      buf[63] = 0;
      for (int i = 2; findClient(buf) && i < 100; i++)
      {
         strncpy(base, name, 59);
         base[59] = 0;
         sprintf(buf, "%s%d", base, i);
      }
      strcpy(out, buf);
   }
   else
      strcpy(out, SimTagDictionary::getString(0x1fc77));
}

// reconstruction (retail 1.000, 0x41d61c): a player leaves. Prints tag string 0x2006f (IDSTR_CONSOLE_DROP,
// tables/tag_refs_retail.csv) and the id, calls the script
// player::onRemove(%playerNum), deletes the player's object and rep; every other client gets a PlayerRemoveEvent.
void PlayerManager::removeClient(int id)
{
   Vector<PlayerRep *>::iterator i;
   for (i = clients.begin(); i != clients.end(); )
   {
      if ((*i)->id == id)
      {
         Console->printf("%s %d", SimTagDictionary::getString(0x2006f), id);
         if (Console->isFunction("player::onRemove"))
         {
            char buf[64];
            sprintf(buf, "%d", (*i)->id);
            Console->executef(2, "player::onRemove", buf);
         }
         if ((*i)->playerObj)
         {
            (*i)->playerObj->unlink();
            (*i)->playerObj->deleteObject();
         }
         delete *i;
         clients.erase(i);
      }
      else
      {
         PlayerRemoveEvent::post(manager, id, (*i)->id);
         i++;
      }
   }
}

PlayerManager::PlayerRep *PlayerManager::findClient(int id)
{
   if (!id)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->id == id)
         return clients[i];
   return NULL;
}

PlayerManager::PlayerRep *PlayerManager::findClient(SimObject *obj)
{
   if (!obj)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->playerObj == obj)
         return clients[i];
   return NULL;
}

PlayerManager::PlayerRep *PlayerManager::findClient(const char *name)
{
   if (!name)
      return NULL;
   for (int i = 0; i < clients.size(); i++)
      if (!stricmp(clients[i]->name, name))
         return clients[i];
   return NULL;
}

// reconstruction (retail 1.000, 0x41d818): on a client (this manager is not the server manager) posts a PlayerReadyEvent (type
// 0x456) with the flag to address 0x800.
void PlayerManager::sendReady(bool ready)
{
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      PlayerReadyEvent *ev = new PlayerReadyEvent(0x800, manager->getId(), ready);
      manager->postCurrentEvent(ev);
   }
}

// reconstruction (retail 1.000, 0x41d86c, 288 B): clears Gui::AllStaticsGhosted and the mission-start flags; on a client
// manager pokes object 0x15; on the server sends every client message 0 addressed to object 0x273.
// Function name GUESS (0.3).
void PlayerManager::missionReset()
{
   Console->setBoolVariable("Gui::AllStaticsGhosted", false);
   missionStartRun = false;
   // operand order and the local `mgr` are from retail: with "getManager() == manager" Borland keeps `manager` in ebx
   // for the else branch; retail loads it again, and loads it before the object id
   if (manager == SimGame::get()->getManager(SimGame::SERVER))
      missionStarted = false;
   else
   {
      SimManager *mgr = manager;
      ClientObject15 *obj = (ClientObject15 *) mgr->findObject(0x15);
      if (obj)
         obj->fn5af408(0x72bf1);
   }
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      cl->ready = false;
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         SimMessageEvent *ev = new SimMessageEvent;
         ev->flags |= SimEvent::Guaranteed;
         ev->flags |= SimEvent::Ordered;
         ev->message = 0;
         ev->address.set(0x273, cl->id);
         manager->postCurrentEvent(ev);
      }
   }
}

// reconstruction (retail 1.000, 0x41d98c, 52 B): clears every player's kills and deaths. Name GUESS (0.2).
void PlayerManager::resetKills()
{
   for (int i = 0; i < clients.size(); i++)
   {
      clients[i]->kills = 0;
      clients[i]->deaths = 0;
   }
}

// reconstruction (retail 1.000, 0x41d9c0, 532 B): with a time limit, three timer messages to itself: 3 at the end, 1 one
// minute before it (3 s from now when the limit is under two minutes) and 2 thirty seconds before it.
void PlayerManager::startTimeLimit()
{
   missionSequence++;
   int limit = timeLimit;
   SimTime endTime = limit * 60 + manager->getCurrentTime();
   if (limit > 0)
   {
      SimMessageEvent::post(this, endTime, (missionSequence << 16) | 3);
      SimTime warnTime = limit > 1 ? endTime - 60.0f : manager->getCurrentTime() + 3.0f;
      if (warnTime > 0.0f)
         SimMessageEvent::post(this, warnTime, (missionSequence << 16) | 1);
      SimTime halfTime = endTime - 30.0f;
      if (halfTime > 0.0f)
         SimMessageEvent::post(this, halfTime, (missionSequence << 16) | 2);
   }
}

// reconstruction (retail 1.000, 0x41dbd4, 264 B): runs the script onMissionEnd once, sends every client a
// SimMessageEvent (message 4, guaranteed and ordered) addressed to object 0x273 in the client's manager, then cycles.
// Function name GUESS (0.5).
void PlayerManager::missionEnd()
{
   missionSequence++;
   if (missionEnded)
      return;
   missionEnded = true;
   Console->executef(1, "onMissionEnd");
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      cl->spawns = 0;
      sendScores(cl->id);
      SimMessageEvent *ev = new SimMessageEvent;
      ev->flags |= SimEvent::Guaranteed;
      ev->flags |= SimEvent::Ordered;
      ev->message = 4;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
      if (cl->playerObj)
         cl->playerObj->missionEnded = true;
   }
   cycleToNextMission();
}

// reconstruction (retail 1.000, 0x41dcdc, 368 B): back to the shell resolution, the wait room with its scoreboard tab, every
// vehicle marked as out of the mission. Name GUESS (0.3).
void PlayerManager::enterWaitRoom()
{
   unknown4d8 = true;
   Console->evaluate("GoToShellRes();", true);
   Console->setBoolVariable("Gui::AllStaticsGhosted", false);
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (!del)
   {
      canvas->onMessage(NULL, IDGUI_WAIT_ROOM);
      del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   }
   del->wr_53de1c(IDSTR_TAB_SCOREBOARD);
   flag4a5 = true;
   for (SimSetIterator i(manager); *i; ++i)
   {
      Vehicle *vehicle = dynamic_cast<Vehicle *>(*i);
      if (vehicle)
         vehicle->missionEnded = true;
   }
   Object28e *obj = Object28e::find(manager);
   if (obj)
      obj->fn45c3d0();
}

// reconstruction (retail 1.000, 0x41de4c, 448 B): finds the current mission among $MissionCycling::Stage<N>, takes the
// next stage (or Stage0, or stays), tells every client with a MissionInfoEvent, posts itself message 9 half a second
// later and runs the script loadMission. Name from the project's tables.
void PlayerManager::cycleToNextMission()
{
   missionEnded = false;
   bool found = false;
   int i = 0;
   char buf[128];
   const char *name;
   const char *cur = curMission;
   do
   {
      sprintf(buf, "$MissionCycling::Stage%d", i);
      name = Console->getVariable(buf);
      if (!stricmp(name, cur))
      {
         found = true;
         break;
      }
      i++;
   } while (*name);
   if (found)
   {
      i++;
      sprintf(buf, "$MissionCycling::Stage%d", i);
      name = Console->getVariable(buf);
      if (!*name)
         found = false;
   }
   if (!found)
   {
      name = Console->getVariable("MissionCycling::Stage0");
      if (*name)
         found = true;
   }
   if (!found)
      name = cur;
   setCurMission(name);
   for (i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      MissionInfoEvent *ev = new MissionInfoEvent(cl->id, curMission);
      manager->postCurrentEvent(ev);
   }
   SimMessageEvent::post(this, manager->getCurrentTime() + 0.5f, 9);
   Console->executef(2, "loadMission", curMission);
}

// reconstruction (retail 1.000, 0x41e00c, 6,660 B). Name: retail (vtable override). Structure from Tribes' sibling.
// OPEN (thirteenth session): register choice only (funcdiff -S 97.1%). BCC32 registers only the ~30 best-weighted candidates of
// the whole function (BORLAND_QUIRKS C25), so the squad loop losing edi/ebp is decided by variables of other cases. Probes in
// PROGRESS_LOG "thirteenth session": early `break`s for `rep->vehicleData`/`vehicle` move the ranking (-S 97.6%, 6,606 B) but
// register `vehicle`, which retail keeps on the stack.
bool PlayerManager::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimCameraOrbitEventType:
         return onSimCameraOrbitEvent((const SimCameraOrbitEvent *) event);
      case SimCameraEasyEventType:
         return onSimCameraEasyEvent((const SimCameraEasyEvent *) event);
      case SimMessageEventType:
      {
         int msg = ((const SimMessageEvent *) event)->message;
         switch (msg & 0xffff)
         {
            case 0xe:
            {
               char path[256];
               setGuiFlags(true, false);
               SimResource::get(manager)->getFullPath(gMissionBriefInfo->debriefCinematic, path);
               fn55ac80();
               Console->setVariable("$temp", path);
               Console->setBoolVariable("$Gui::playingPreDebriefCin", true);
               Console->evaluate("playDemo($temp);", true);
               return true;
            }
            case 0xd:
               if (((msg & ~0xffff) >> 16) == messageCounter)
                  exitToShell(false);
               return true;
            case 0xc:
               Console->evaluate("forceToDebrief(*IDSTR_PLAYER_KILLED);", true);
               return true;
            case HostilitiesChangedEventType:
               if (gHostilitiesChanged)
               {
                  for (int i = 0; i < clients.size(); i++)
                     HostilitiesChangedEvent::post(manager, clients[i]->id);
                  gHostilitiesChanged = false;
               }
               break;
            case 7:
               if (flag4a5)
               {
                  flag4a5 = false;
                  sendScoreInfoRequest(0);
               }
               break;
            case 5:
            {
               Console->printf("automatic shutdown in 30 seconds");
               for (int i = 0; i < clients.size(); i++)
               {
                  char buf[512];
                  sprintf(buf, "kick(%d, \"%s\");", clients[i]->id, SimTagDictionary::getString(IDSTR_SERVER_RESET));
                  Console->printf("kicking %d", clients[i]->id);
                  Console->evaluate("focusServer();", false);
                  Console->evaluate(buf, true);
               }
               break;
            }
            case 6:
               Console->evaluate("quit();", true);
               break;
            case 0:
               missionReset();
               break;
            case 3:
               if (((msg & ~0xffff) >> 16) == missionSequence)
                  missionEnd();
               break;
            case 1:
               if (((msg & ~0xffff) >> 16) == missionSequence)
               {
                  char buf[256];
                  const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_END_WARN);
                  sprintf(buf, fmt, 60);
                  broadcastSound(manager, 0xf, 0, buf, IDCV_60SEC_WARN);
               }
               break;
            case 2:
               if (((msg & ~0xffff) >> 16) == missionSequence)
               {
                  char buf[256];
                  const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_END_WARN);
                  sprintf(buf, fmt, 30);
                  broadcastSound(manager, 0xf, 0, buf, IDCV_30SEC_WARN);
               }
               break;
            case 4:
               enterWaitRoom();
               break;
            case 8:
               showPriorityMessageDialog();
               break;
            case 9:
               for (int i = 0; i < clients.size(); i++)
                  if (clients[i]->playerObj)
                  {
                     manager->unregisterObject(clients[i]->playerObj);
                     delete clients[i]->playerObj;
                     clients[i]->playerObj = NULL;
                  }
               break;
         }
         break;
      }
      case HudMapViewOffsetEventType:
      {
         const HudMapViewOffsetEvent *ev = (const HudMapViewOffsetEvent *) event;
         setMapViewOffset(ev->offset);
         break;
      }
      case PlayerAddEventType:
      {
         const PlayerAddEvent *ev = (const PlayerAddEvent *) event;
         PlayerRep *rep = new PlayerRep;
         rep->scores.alloc(numPlayerColumns);
         rep->id = ev->pid;
         strcpy(rep->name, ev->name);
         strcpy(rep->squad, ev->name2);
         if (Console->getBoolVariable("$pref::ChatCensor", false))
         {
            censorString(rep->name);
            censorString(rep->squad);
         }
         rep->team = ev->byteValue;
         rep->kills = ev->value1;
         rep->deaths = ev->value2;
         rep->ping = 0;
         rep->playerObj = NULL;
         rep->vehicleDataSize = 0;
         rep->vehicleData = NULL;
         clients.push_back(rep);
         if (ev->pid != manager->getId())
         {
            char buf[256];
            const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_JOINED);
            sprintf(buf, fmt, rep->name);
            broadcastMessage(manager, manager->getId(), 0, buf, 0, 0);
         }
         wait_42055c(rep->id);
         break;
      }
      case PlayerRemoveEventType:
      {
         int id = ((const PlayerRemoveEvent *) event)->pid;
         for (Vector<PlayerRep *>::iterator i = clients.begin(); i != clients.end(); i++)
            if ((*i)->id == id)
            {
               char buf[256];
               const char *fmt = SimTagDictionary::getString(manager, IDSTR_PM_LEFT);
               sprintf(buf, fmt, (*i)->name);
               broadcastMessage(manager, manager->getId(), 0, buf, 0, 0);
               delete *i;
               clients.erase(i);
               break;
            }
         wait_4205d4(id);
         break;
      }
      case PlayerSelectVehicleEventType:
      {
         const PlayerSelectVehicleEvent *ev = (const PlayerSelectVehicleEvent *) event;
         setPlayerVehicle(ev->data, ev->dataSize, ev->vehicle);
         break;
      }
      case PlayerInfoEventType:
      {
         const PlayerInfoEvent *ev = (const PlayerInfoEvent *) event;
         PlayerRep *rep = findClient(ev->playerId);
         if (rep)
         {
            if (!manager->isServer())
               strcpy(rep->name, ev->name);
            else
               rep->name[0] = 0;
            strcpy(rep->squad, ev->name2);
            if (manager->isServer() && teamPlay)
            {
               if (teamMask() & ev->byteValue)
                  rep->team = ev->byteValue;
               else
                  for (int i = 0; i < 4; i++)
                     if ((1 << i) & teamMask())
                     {
                        rep->team = 1 << i;
                        break;
                     }
            }
            else
               rep->team = ev->byteValue;
            wait_4204f0(rep->id);
            if (manager->isServer())
            {
               if (stricmp(ev->name, rep->name) || !ev->name || !ev->name[0])
                  makeUniqueName(ev->name, rep->name);
               if (rep->playerObj)
                  rep->playerObj->update4692dc();
               for (int i = 0; i < clients.size(); i++)
               {
                  PlayerRep *cl = clients[i];
                  PlayerInfoEvent *pie = new PlayerInfoEvent(cl->id, rep->id, rep->name, rep->squad, rep->team);
                  manager->postCurrentEvent(pie);
               }
            }
         }
         break;
      }
      case MissionEndNotifyEventType:
      {
         const MissionEndNotifyEvent *ev = (const MissionEndNotifyEvent *) event;
         const char *msg;
         int tag = SimTagDictionary::getDefine(manager, ev->message);
         if (tag)
            msg = SimTagDictionary::getString(manager, tag);
         else
            msg = ev->message;
         if (msg)
         {
            SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
            SimGui::PlayDelegate *del = dynamic_cast<SimGui::PlayDelegate *>(canvas->getDelegate());
            Console->setVariable("Dlg::Exit", msg);
            if (del)
               del->onEscape();
         }
         break;
      }
      case MissionInfoEventType:
      {
         const MissionInfoEvent *ev = (const MissionInfoEvent *) event;
         setCurMission(ev->name);
         wait_4206ac();
         break;
      }
      case GameStatusEventType:
      {
         const GameStatusEvent *ev = (const GameStatusEvent *) event;
         missionStartRun = true;
         break;
      }
      case GameInfoEventType:
      {
         const GameInfoEvent *ev = (const GameInfoEvent *) event;
         setText(ev->text);
         break;
      }
      case PlayerSuicideEventType:
      {
         const PlayerSuicideEvent *ev = (const PlayerSuicideEvent *) event;
         for (int i = 0; i < clients.size(); i++)
            if (clients[i]->id == ev->playerId && clients[i]->playerObj)
            {
               clients[i]->playerObj->unlink();
               clearNotify(clients[i]->playerObj);
               manager->unregisterObject(clients[i]->playerObj);
               delete clients[i]->playerObj;
               clients[i]->playerObj = NULL;
            }
         break;
      }
      case PlayerReadyEventType:
      {
         const PlayerReadyEvent *ev = (const PlayerReadyEvent *) event;
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            onPlayerReady(ev);
         else
         {
            PlayerRep *rep = findClient(ev->playerId);
            if (rep)
            {
               rep->ready = ev->ready;
               wait_4203f0(rep->id, ev->value);
            }
         }
         break;
      }
      case PlayerResumeEventType:
         ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->onGameResume();
         break;
      case VehicleCreateRequestEventType:
         if (!missionEnded)
         {
            const VehicleCreateRequestEvent *ev = (const VehicleCreateRequestEvent *) event;
            PlayerRep *rep = findClient(ev->sourceId);
            if (rep->playerObj)
            {
               rep->playerObj->unlink();
               clearNotify(rep->playerObj);
               manager->unregisterObject(rep->playerObj);
               delete rep->playerObj;
               rep->playerObj = NULL;
            }
            if (spawnLimit && rep->spawns >= spawnLimit)
            {
               PlayerReadyEvent *ready = new PlayerReadyEvent(rep->id, rep->id, true);
               ready->value = 3;
               manager->postCurrentEvent(ready);
               break;
            }
            if (rep->vehicleDataSize && rep->vehicleData)
            {
               Vehicle *vehicle = loadVehicleFromMemory(rep->vehicleDataSize, rep->vehicleData);
               if (vehicle)
               {
                  vehicle->setOwner(ev->sourceId);
                  vehicle->setTeam(rep->team);
                  vehicle->update4692dc();
                  vehicle->setUnknown42c(!gFlag_74d85c ? ev->vehicleId : 0);
                  rep->playerObj = vehicle;
                  manager->addObject(vehicle);
                  rep->psc->setControlObject(vehicle);
                  deleteNotify(vehicle);
                  vehicle->unknown47b0a8(-1);
                  if (gFlag_74d85c)
                  {
                     SimGroup *squad = dynamic_cast<SimGroup *>(manager->findObject("PlayerSquad"));
                     if (squad)
                     {
                        manager->unregisterObject(squad);
                        delete squad;
                        squad = NULL;
                     }
                     squad = new SimGroup;
                     manager->addObject(squad, "PlayerSquad");
                     squad->addObject(vehicle);
                     vehicle->assignName("player");
                     VectorPtr<Vehicle *> squadmates;
                     for (int i = 1; i < 4; i++)
                     {
                        const char *names[4] = { "", "squadmate1", "squadmate2", "squadmate3" };
                        if (squadDefs[i] && squadVehicles[i].size)
                        {
                           Vehicle *mate = loadVehicleFromMemory(squadVehicles[i].size, squadVehicles[i].data);
                           manager->addObject(mate);
                           squad->addObject(mate);
                           mate->setTeam(rep->team);
                           mate->update4692dc();
                           mate->setUnknown42c(0);
                           mate->unknown47b0a8(squadDefs[i]->aiData);
                           mate->assignName(names[i]);
                           mate->unknown20d = true;
                           squadmates.push_back(mate);
                           Object289::find(manager)->addSquadMember(mate);
                        }
                     }
                     Console->evaluate("order(\"PlayerSquad\\\\Player\", MakeLeader, true);", false);
                     Console->evaluate("order(\"PlayerSquad\", Formation, delta);", false);
                     for (int j = 0; j < squadmates.size(); j++)
                     {
                        squadmates[j]->fn4793c4();
                        squadmates[j]->clearAIUnknown();
                     }
                  }
                  SimGroup *group = (SimGroup *) manager->findObject(rep->id);
                  GhostManagerStub *gm = (GhostManagerStub *) group->findObject("GhostManager");
                  gm->setScopeObject(vehicle);
               }
            }
         }
         break;
      case ScoreInfoRequestEventType:
      {
         const ScoreInfoRequestEvent *ev = (const ScoreInfoRequestEvent *) event;
         if (!ev->value2)
            sendScoreBoard(ev->value1);
         sendScores(ev->value1);
         break;
      }
      case ScoreColumnInfoEventType:
         if (!flag4a5)
         {
            const ScoreColumnInfoEvent *ev = (const ScoreColumnInfoEvent *) event;
            onScoreBoardEvent(ev);
         }
         break;
      case ScoreRowInfoEventType:
         if (!flag4a5)
         {
            const ScoreRowInfoEvent *ev = (const ScoreRowInfoEvent *) event;
            onScoreEvent(ev);
         }
         break;
      case ServerPriorityMessageEventType:
      {
         Object27c *obj = (Object27c *) manager->findObject(0x27c);
         if (obj && obj->isBusy())
            break;
         const ServerPriorityMessageEvent *ev = (const ServerPriorityMessageEvent *) event;
         queueMessage(ev->message);
         showPriorityMessageDialog();
         break;
      }
      case PreLoadEventType:
         if (Console->getBoolVariable("$pref::preLoad", true))
         {
            const PreLoadEvent *ev = (const PreLoadEvent *) event;
            SimPreLoadManager *plm = SimPreLoadManager::get(manager);
            if (plm)
            {
               if (SimGame::get()->getManager(SimGame::SERVER) == manager)
               {
                  Vector<StringTableEntry> list;
                  plm->getPreLoadedList(list);
                  for (int i = 0; i < list.size(); i++)
                  {
                     PreLoadEvent *pe = new PreLoadEvent(manager->getId(), list[i]);
                     pe->address.set(PlayerManagerId, ev->value);
                     manager->postCurrentEvent(pe);
                  }
                  PreLoadEvent *pe = new PreLoadEvent(manager->getId(), "");
                  pe->address.set(PlayerManagerId, ev->value);
                  manager->postCurrentEvent(pe);
               }
               else if (ev->name[0])
                  plm->preLoad(ev->name, true);
               else
                  plm->preLoadDelayed();
            }
         }
         break;
      case CDAudioCommandEventType:
      {
         const CDAudioCommandEvent *ev = (const CDAudioCommandEvent *) event;
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            cdTracks.clear();
            int i;
            for (i = 0; i < ev->count; i++)
               cdTracks.push_back(ev->ids[i]);
            for (int j = 0; j < clients.size(); j++)
            {
               PlayerRep *cl = clients[j];
               CDAudioCommandEvent *ce = new CDAudioCommandEvent;
               ce->command = ev->command;
               ce->count = ev->count;
               memcpy(ce->ids, ev->ids, sizeof(ce->ids));
               ce->flags.set(SimEvent::Guaranteed);
               ce->flags.set(SimEvent::Ordered);
               ce->address.set(PlayerManagerId, cl->id);
               manager->postCurrentEvent(ce);
            }
         }
         else
         {
            if (!Console->getBoolVariable("$pref::CDAudioOn", true))
               return true;
            CDAudio *cd = dynamic_cast<CDAudio *>(manager->findObject(0x28a));
            if (cd)
               switch (ev->command)
               {
                  case 0: cd->play(ev->count, ev->ids); break;
                  case 1: cd->stop(); break;
                  case 2: cd->fn55a7d4(); break;
                  case 3: cd->fn55a7bc(); break;
               }
         }
         break;
      }
      default:
         return false;
   }
   return true;
}

// reconstruction (retail 1.000, 0x41fa10, 288 B): runs on timer message 8. Unless the priority-message dialog is already the top
// dialog, puts the first queued message in $Dlg::PriorityMesg and opens the dialog (the HUD form when object 0x28b exists);
// while messages are queued it checks again 0.1 s later. Name GUESS (0.4).
void PlayerManager::showPriorityMessageDialog()
{
   if (!messageQueue.size())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::Control *top = canvas->getTopDialog();
   if (!top || top->getTag() != IDDLG_PRIORITY_MESSAGE)
   {
      Console->setVariable("$Dlg::PriorityMesg", messageQueue.front());
      if (manager->findObject(0x28b))
         canvas->onMessage(NULL, IDDLG_PRIORITY_MESSAGE_HUD);
      else
         canvas->onMessage(NULL, IDDLG_PRIORITY_MESSAGE);
   }
   if (messageQueue.size())
      SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 8);
}

// reconstruction (retail 1.000, 0x41fb34, 160 B): called by SimGui::GuiPriorityDlgCtrl (0x500380) when the dialog closes:
// drops the message shown and schedules the next. Name GUESS (0.4).
void PlayerManager::onPriorityMessageClosed()
{
   if (messageQueue.size())
   {
      dequeueMessage();
      if (messageQueue.size())
         SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 8);
   }
}

// reconstruction (retail 1.000, 0x41fbd8, 1504 B): a player says ready (or not). The server checks the player's vehicle (spawn
// limit 3, no vehicle 2, over the vehicle limits 2, definition not allowed 4, over the team limits 1: the reason sent back),
// keeps the flag, resumes or starts the player (with drop-in-progress at once, otherwise when everyone is ready), starts the
// time limit, and tells every client. Name GUESS (0.5). Matching needed: the vehicle-data test of the team loop as its own if,
// a named local for both PlayerResumeEvent posts, and `if (clients[i]->ready)` (not `ready`) in the drop-in branch.
void PlayerManager::onPlayerReady(const PlayerReadyEvent *ev)
{
   PlayerRep *rep = findClient(ev->playerId);
   int reason = 0;
   if (!rep)
      return;
   bool ready = ev->ready;
   if (ready && spawnLimit && rep->spawns >= spawnLimit)
   {
      reason = 3;
      ready = false;
   }
   if (ready && (!rep->vehicleDataSize || !rep->vehicleData))
   {
      reason = 2;
      ready = false;
   }
   if (ready)
   {
      Vehicle *vehicle = loadVehicleFromMemory(rep->vehicleDataSize, rep->vehicleData);
      if (!vehicle)
      {
         reason = 2;
         ready = false;
      }
      else
      {
         if (!vehicle->withinLimits(techLevelLimit, massLimit, combatValueLimit))
         {
            reason = 2;
            ready = false;
         }
         else
         {
            VehicleDefinition *def = findVehicleDefinition(vehicle->definitionId);
            if (!def || !def->allowed)
            {
               reason = 4;
               ready = false;
            }
         }
         if (ready && teamPlay && (teamCombatValueLimit != 0.0f || teamMassLimit != 0.0f))
         {
            float teamCombat = 0, teamMass = 0;
            for (int i = 0; i < clients.size(); i++)
               if (clients[i]->id != rep->id && clients[i]->team == rep->team)
                  if (clients[i]->vehicleDataSize && clients[i]->vehicleData)
                  {
                     Vehicle *other = loadVehicleFromMemory(clients[i]->vehicleDataSize, clients[i]->vehicleData);
                     if (other)
                     {
                        teamCombat += other->combatValue;
                        teamMass += other->mass;
                        delete other;
                     }
                  }
            if (!vehicle->withinTeamLimits(teamMassLimit, teamMass, teamCombatValueLimit, teamCombat))
            {
               reason = 1;
               ready = false;
            }
         }
      }
      delete vehicle;
   }
   bool allReady = true;
   bool startNow = false;
   for (int i = 0; i < clients.size(); i++)
   {
      if (clients[i]->id == ev->playerId)
      {
         clients[i]->ready = ready;
         if (dropInProgress)
         {
            if (clients[i]->ready)   // retail reuses the value just stored (and keeps a dead reload of `clients`)
            {
               startNow = !missionStartRun;
               if (clients[i]->playerObj && clients[i]->playerObj->canResume())
               {
                  PlayerResumeEvent *resume = new PlayerResumeEvent(clients[i]->id);
                  manager->postCurrentEvent(resume);
               }
               else
                  missionStart(clients[i]->id);
            }
         }
         else if (clients[i]->ready && missionStartRun)
         {
            if (clients[i]->playerObj && clients[i]->playerObj->canResume())
            {
               PlayerResumeEvent *resume = new PlayerResumeEvent(clients[i]->id);
               manager->postCurrentEvent(resume);
            }
            else
               missionStart(clients[i]->id);
         }
      }
      if (!clients[i]->ready)
         allReady = false;
   }
   bool start = false;
   if (dropInProgress)
      start = startNow;
   else if (allReady && !missionStartRun)
   {
      start = true;
      for (int i = 0; i < clients.size(); i++)
         missionStart(clients[i]->id);
   }
   if (start)
      startTimeLimit();
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *dest = clients[i];
      PlayerReadyEvent *reply = new PlayerReadyEvent(dest->id, ev->playerId, ready);
      reply->value = reason;
      manager->postCurrentEvent(reply);
   }
}

// reconstruction (retail 1.000, 0x4201bc): name GUESS 0.3
void PlayerManager::selectVehicle()
{
   sendSelectVehicle(squadVehicles[0].data, squadVehicles[0].size);
   sendReady(true);
}

// reconstruction (retail 1.000, 0x4201e0): for each of the four squad slots, looks the squad member up by name in the
// server manager ("PlayerSquad\\player", "PlayerSquad\\squadmate1".."3"; the name table 0x6b7700 is copied to the stack inside the loop). Name GUESS 0.2.
void PlayerManager::refreshSquad()
{
   SimManager *serverManager = SimGame::get()->getManager(SimGame::SERVER);
   for (int i = 0; i < 4; i++)
   {
      if (squadDefs[i] && squadDefs[i]->active)
      {
         const char *names[4] = { "PlayerSquad\\player", "PlayerSquad\\squadmate1", "PlayerSquad\\squadmate2", "PlayerSquad\\squadmate3" };
         Vehicle *vehicle = dynamic_cast<Vehicle *>(serverManager->findObject(names[i]));
         if (vehicle)
         {
            vehicle->squad_47826c();
            gSquadTable.set(i, vehicle);
         }
         else
         {
            squadDefs[i]->active = false;
            squadDefs[i] = NULL;
            gSquadTable.clear(i);
         }
      }
      else
      {
         squadDefs[i] = NULL;
         gSquadTable.clear(i);
      }
   }
}

// reconstruction (retail 1.000, 0x4202b0)
void PlayerManager::sendSelectVehicle(const void *data, int size)
{
   PlayerSelectVehicleEvent *evt = new PlayerSelectVehicleEvent(0x800, manager->getId(), data, size);
   manager->postCurrentEvent(evt);
}

// reconstruction (retail 1.000, 0x4202f0): name GUESS 0.4 (literal "sending player info 1 packet")
void PlayerManager::sendPlayerInfo(const char *name, const char *name2, BYTE value)
{
   Console->printf("sending player info 1 packet");
   PlayerInfoEvent *evt = new PlayerInfoEvent(0x800, manager->getId(), name, name2, value);
   manager->postCurrentEvent(evt);
}

// reconstruction (retail 1.000, 0x420354): posts a PlayerSuicideEvent for this manager's id. Name GUESS 0.4.
void PlayerManager::suicide()
{
   PlayerSuicideEvent *evt = new PlayerSuicideEvent(manager->getId());
   manager->postCurrentEvent(evt);
}

// reconstruction (retail 1.000, 0x4203f0): client side. When no wait room is up, the state is 3 and the id is this
// manager's, the shell is brought up ("GoToShellRes();") first; then the wait room delegate is told. Name GUESS 0.1.
void PlayerManager::wait_4203f0(int id, int state)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (!del && state == 3 && manager->getId() == id)
   {
      Console->evaluate("GoToShellRes();");
      canvas->onMessage(NULL, 0x186b3);
      del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
      del->wr_53de1c(0x1fcd7);
   }
   if (del)
   {
      del->wr_53def4(id, state);
      del->wr_53e040(id);
   }
}

// reconstruction (retail 1.000, 0x4204f0-0x420778): six client-side notifications forwarded to the wait room delegate
// of "simCanvas". Names are placeholders (GUESS 0.1).
void PlayerManager::wait_4204f0(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e040(id);
}

void PlayerManager::wait_42055c(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
   {
      del->wr_53e0c0(id);
      del->wr_53e188(id);
   }
}

void PlayerManager::wait_4205d4(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e130(id);
}

void PlayerManager::wait_420640(int id)
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e188(id);
}

void PlayerManager::wait_4206ac()
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e1d0();
}

void PlayerManager::wait_420710()
{
   if (manager->isServer())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::WaitRoomDelegate *del = dynamic_cast<SimGui::WaitRoomDelegate *>(canvas->getDelegate());
   if (del)
      del->wr_53e1ec(gameInfo);
}

// reconstruction (retail 1.000, 0x420778, 620 B; retail name). Keeps a player's saved vehicle: on the server with
// $server::FactoryVehOnly set it builds the vehicle (Herc or Tank by its definition) and saves it again, else it copies the data; then the
// server sends it to every client.
void PlayerManager::setPlayerVehicle(const void *data, int size, int playerId)
{
   PlayerRep *pr = findClient(playerId);
   if (!pr)
      return;
   pr->vehicleDataSize = 0;
   delete [] pr->vehicleData;
   pr->vehicleData = NULL;
   if (size)
   {
      Vehicle *vehicle = loadVehicleFromMemory(size, data);
      if (vehicle)
      {
         pr->vehicleDefinition = vehicle->definitionId;
         delete vehicle;
         vehicle = NULL;
         if (manager->isServer() && factoryVehOnly)
         {
            VehicleDefinition *def = findVehicleDefinition(pr->vehicleDefinition);
            HercDefinition *herc = dynamic_cast<HercDefinition *>(def);
            TankDefinition *tank = dynamic_cast<TankDefinition *>(def);
            if (herc)
               vehicle = new Herc(herc->id, 0);
            else if (tank)
               vehicle = new Tank(tank->id, 0);
            if (vehicle)
            {
               int newSize;
               vehicle->missionEnded = true;
               vehicle->unknown9b8 = true;
               vehicle->unknown47b0a8(-1);
               vehicle->setOwner(manager->getId());
               manager->addObject(vehicle);
               configureVehicle(manager, vehicle, true);
               vehicle->saveToMemory(&pr->vehicleData, &newSize);
               pr->vehicleDataSize = newSize;
               manager->deleteObject(vehicle);
            }
         }
         else
         {
            pr->vehicleDataSize = size;
            pr->vehicleData = new char[size];
            memcpy(pr->vehicleData, data, size);
         }
      }
   }
   if (manager->isServer())
   {
      for (int i = 0; i < clients.size(); i++)
      {
         PlayerRep *dest = clients[i];
         PlayerSelectVehicleEvent *ev = new PlayerSelectVehicleEvent(dest->id, pr->id, pr->vehicleData, pr->vehicleDataSize);
         manager->postCurrentEvent(ev);
      }
   }
   else
      wait_420640(pr->id);
}

// reconstruction (retail 1.000, 0x4209e4, 52 B; retail name): forgets a deleted player object (no Parent call in retail).
void PlayerManager::onDeleteNotify(SimObject *obj)
{
   for (int i = 0; i < clients.size(); i++)
      if (clients[i]->playerObj == obj)
      {
         clients[i]->playerObj = NULL;
         return;
      }
}

// reconstruction (retail 1.000, 0x420a18, 852 B): counts a kill (killer and victim are object ids), prints the console line
// for it, and ends the mission when the frag limit or the spawn limit is reached. Name GUESS (0.4). Matching needed the
// declaration order victimTeam, victimManager, and (whole file, 2026-11-19) one index `i` declared in the team-play block for
// both of its loops, with teamsIn declared between them: byte-equal (funcdiff raw 100%; PlayerManager_wpme.cpp had 97.8%).
void PlayerManager::onPlayerKilled(int killerId, int victimId)
{
   BYTE victimTeam = 0;
   int victimManager = 0x800;
   Vehicle *victimVehicle = dynamic_cast<Vehicle *>(manager->findObject(victimId));
   if (victimVehicle)
   {
      victimTeam = victimVehicle->team;
      PlayerRep *victim = findClient(victimVehicle);
      if (victim)
      {
         victimManager = victim->id;
         victim->deaths++;
         victim->spawns++;
      }
   }
   const char *killerName = NULL;
   PlayerRep *killer = NULL;
   Vehicle *killerVehicle = dynamic_cast<Vehicle *>(manager->findObject(killerId));
   if (killerVehicle)
   {
      killerName = killerVehicle->getName(-1);
      killer = findClient(killerVehicle);
   }
   if (killer)
   {
      if (killerId == victimId)
         Console->printf("%s %d %d", SimTagDictionary::getString(IDSTR_CONSOLE_KILL), killer->id, victimManager);
      else if (!isFriendly(victimTeam, killer->team))
      {
         killer->kills++;
         Console->printf("%s %d %d", SimTagDictionary::getString(IDSTR_CONSOLE_KILL), killer->id, victimManager);
      }
      else
      {
         killer->kills--;
         Console->printf("%s %d %d", SimTagDictionary::getString(IDSTR_CONSOLE_TEAMKILL), killer->id, victimManager);
      }
   }
   if (fragLimit && killer && killer->kills >= fragLimit)
   {
      char buf[256];
      if (!killerName)
         killerName = SimTagDictionary::getString(IDSTR_UNKNOWN);
      sprintf(buf, SimTagDictionary::getString(manager, IDSTR_FRAG_LIMIT_REACHED), killerName, killer->kills);
      broadcastMessage(manager, 0xf, 0, buf, 0, 0);
      missionEnd();
   }
   if (spawnLimit && clients.size())
   {
      int count = 0;
      bool limitReached = false;
      if (teamPlay)
      {
         int teamOut[4] = { 1, 1, 1, 1 };
         int i;
         for (i = 0; i < clients.size(); i++)
            if (clients[i]->spawns < spawnLimit)
            {
               int t = teamIndex(clients[i]->team);
               if (t >= 0 && t <= 3)
                  teamOut[t] = 0;
            }
         int teamsIn = 0;
         for (i = 0; i < 4; i++)
            if (!teamOut[i])
               teamsIn++;
         if (teamsIn <= 1)
            limitReached = true;
      }
      else
      {
         for (int i = 0; i < clients.size(); i++)
            if (clients[i]->spawns >= spawnLimit)
               count++;
         if (clients.size() == 1 && count)
            limitReached = true;
         else if (clients.size() > 1 && count >= clients.size() - 1)
            limitReached = true;
      }
      if (limitReached)
      {
         broadcastMessage(manager, 0xf, 0, SimTagDictionary::getString(manager, IDSTR_SPAWN_LIMIT_REACHED), 0, 0);
         missionEnd();
      }
   }
}

// reconstruction (retail 1.000, 0x420d6c): name GUESS 0.4 (console listing of the players)
void PlayerManager::listPlayers()
{
   Console->printf("Id Name Team Kills Deaths Ping");
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      Console->printf("%d %-25s %-25s %3d %3d %3d", cl->id, cl->name, getTeamName(cl->team, manager), cl->kills, cl->deaths, cl->ping);
   }
}

// reconstruction (retail 1.000, 0x420de0): name GUESS 0.4 (one MissionEndNotifyEvent per player)
void PlayerManager::missionEndNotify(const char *msg)
{
   for (int i = 0; i < clients.size(); i++)
   {
      PlayerRep *cl = clients[i];
      MissionEndNotifyEvent *evt = new MissionEndNotifyEvent(cl->id, msg);
      manager->postCurrentEvent(evt);
   }
}

// reconstruction (retail 1.000, 0x420e34): keeps a text of up to 0x3ff characters at +0x58; on the server manager it is
// sent to every player as an event (type 0x46f), elsewhere the wait room delegate is told (0x420710). Name GUESS 0.2.
void PlayerManager::setText(const char *in_text)
{
   if (gFlag_74d85c)
   {
      gameInfo[0] = 0;
      return;
   }
   if (in_text)
   {
      strncpy(gameInfo, in_text, 0x3ff);
      gameInfo[0x3ff] = 0;
   }
   else
      gameInfo[0] = 0;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      for (int i = 0; i < clients.size(); i++)
      {
         PlayerRep *cl = clients[i];
         GameInfoEvent *evt = new GameInfoEvent(cl->id, gameInfo);
         manager->postCurrentEvent(evt);
      }
   }
   else
      wait_420710();
}

// ======== the events (retail 0x420f90-0x422974)

IMPLEMENT_PERSISTENT_TAG(GameStatusEvent, GameStatusEventType);
IMPLEMENT_PERSISTENT_TAG(PlayerResumeEvent, PlayerResumeEventType);
IMPLEMENT_PERSISTENT_TAG(ServerPriorityMessageEvent, ServerPriorityMessageEventType);

void ServerPriorityMessageEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   bs->read(len, message);
   message[len] = 0;
}

void ServerPriorityMessageEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = strlen(message);
   bs->write(len);
   bs->write(len, message);
}

IMPLEMENT_PERSISTENT_TAG(MissionEndNotifyEvent, MissionEndNotifyEventType);

// retail 1.000: `message` is left unset when the text is empty (retail stores it only after the length test).
MissionEndNotifyEvent::MissionEndNotifyEvent(int destManagerId, const char *msg)
{
   type = MissionEndNotifyEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   BYTE len = msg ? strlen(msg) : 0;
   if (len)
   {
      message = new char[len + 1];
      strcpy(message, msg);
   }
   address.set(PlayerManagerId, destManagerId);
}

void MissionEndNotifyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   if (len)
   {
      message = new char[len + 1];
      bs->read(len, message);
      message[len] = 0;
   }
}

void MissionEndNotifyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = message ? strlen(message) : 0;
   bs->write(len);
   if (len)
      bs->write(len, message);
}

IMPLEMENT_PERSISTENT_TAG(VehicleCreateRequestEvent, VehicleCreateRequestEventType);

// retail 1.000: no SimEvent::unpack/pack (the address is set here, not sent).
void VehicleCreateRequestEvent::unpack(SimManager *, Net::PacketStream *ps, BitStream *bs)
{
   vehicleId = bs->readInt(8) - 2;
   sourceId = ps->getId();
   address.set(PlayerManagerId, ServerManagerId);
}

void VehicleCreateRequestEvent::pack(SimManager *, Net::PacketStream *, BitStream *bs)
{
   bs->writeInt(vehicleId + 2, 8);
}

IMPLEMENT_PERSISTENT_TAG(PlayerSuicideEvent, PlayerSuicideEventType);

void PlayerSuicideEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
}

void PlayerSuicideEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
}

IMPLEMENT_PERSISTENT_TAG(PlayerSelectVehicleEvent, PlayerSelectVehicleEventType);

PlayerSelectVehicleEvent::PlayerSelectVehicleEvent(int destManagerId, int in_vehicle, const void *in_data, int size)
{
   type = PlayerSelectVehicleEventType;
   if (!size || !in_data)
   {
      dataSize = 0;
      data = NULL;
   }
   else
   {
      dataSize = size;
      data = new char[size];
      memcpy(data, in_data, size);
   }
   vehicle = in_vehicle;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerSelectVehicleEvent::post(SimManager *manager, int destManagerId, int vehicle, const void *data, int size)
{
   PlayerSelectVehicleEvent *ev = new PlayerSelectVehicleEvent(destManagerId, vehicle, data, size);
   manager->postCurrentEvent(ev);
}

void PlayerSelectVehicleEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&vehicle);
   if (bs->readFlag())
   {
      dataSize = bs->readInt(8);
      data = new char[dataSize];
      bs->read(dataSize, data);
   }
}

void PlayerSelectVehicleEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(vehicle);
   if (bs->writeFlag(dataSize != 0))
   {
      bs->writeInt(dataSize, 8);
      bs->write(dataSize, data);
   }
}

IMPLEMENT_PERSISTENT_TAG(MissionInfoEvent, MissionInfoEventType);

// reconstruction (retail 1.000, 0x4214d8; was in PlayerManager_p3.cpp under #if 0)
MissionInfoEvent::MissionInfoEvent(int destManagerId, const char *in_name)
{
   type = MissionInfoEventType;
   strncpy(name, in_name ? in_name : "", 63);
   name[63] = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void MissionInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
}

void MissionInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
}


IMPLEMENT_PERSISTENT_TAG(PlayerInfoEvent, PlayerInfoEventType);

// reconstruction (retail 1.000, 0x421608; was in PlayerManager_p3.cpp under #if 0)
PlayerInfoEvent::PlayerInfoEvent(int destManagerId, int in_playerId, const char *in_name, const char *in_name2, BYTE in_byteValue)
{
   type = PlayerInfoEventType;
   byteValue = in_byteValue;
   playerId = in_playerId;
   strncpy(name, in_name ? in_name : "", 63);
   name[63] = 0;
   strncpy(name2, in_name2 ? in_name2 : "", 63);
   name2[63] = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
   bs->read(&len);
   bs->read(len, name2);
   name2[len] = 0;
   bs->read(&byteValue);
}

void PlayerInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
   len = strlen(name2);
   bs->write(len);
   bs->write(len, name2);
   bs->write(byteValue);
}

IMPLEMENT_PERSISTENT_TAG(PlayerAddEvent, PlayerAddEventType);

// retail 1.000: Guaranteed as well as Ordered (Tribes: Ordered only).
PlayerAddEvent::PlayerAddEvent()
{
   type = PlayerAddEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
}

void PlayerAddEvent::post(SimManager *manager, PlayerManager::PlayerRep *pr, int destManagerId)
{
   PlayerAddEvent *ev = new PlayerAddEvent();

   ev->pid = pr->id;
   strcpy(ev->name, pr->name);
   strcpy(ev->name2, pr->squad);
   ev->value1 = pr->kills;
   ev->value2 = pr->deaths;
   ev->byteValue = pr->team;

   ev->address.objectId = PlayerManagerId;
   ev->address.managerId = destManagerId;

   manager->postCurrentEvent(ev);
}

void PlayerAddEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(pid);
   BYTE len = strlen(name);
   bs->write(len);
   bs->write(len, name);
   len = strlen(name2);
   bs->write(len);
   bs->write(len, name2);
   bs->write(byteValue);
   bs->write(value1);
   bs->write(value2);
}

void PlayerAddEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&pid);
   BYTE len;
   bs->read(&len);
   bs->read(len, name);
   name[len] = 0;
   bs->read(&len);
   bs->read(len, name2);
   name2[len] = 0;
   bs->read(&byteValue);
   bs->read(&value1);
   bs->read(&value2);

   address.objectId = PlayerManagerId;
}

IMPLEMENT_PERSISTENT_TAG(PlayerRemoveEvent, PlayerRemoveEventType);

// retail 1.000: Guaranteed as well as Ordered (Tribes: Ordered only); otherwise as Tribes' MainPlayerManager.cpp.
PlayerRemoveEvent::PlayerRemoveEvent()
{
   type = PlayerRemoveEventType;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
}

void PlayerRemoveEvent::post(SimManager *manager, int removeId, int destManagerId)
{
   PlayerRemoveEvent *ev = new PlayerRemoveEvent();

   ev->pid = removeId;
   ev->address.objectId = PlayerManagerId;
   ev->address.managerId = destManagerId;

   manager->postCurrentEvent(ev);
}

void PlayerRemoveEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(pid);
}

void PlayerRemoveEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&pid);
   address.objectId = PlayerManagerId;
}

IMPLEMENT_PERSISTENT_TAG(PlayerReadyEvent, PlayerReadyEventType);

// reconstruction (retail 1.000, 0x421b90): the unnamed function is the constructor (it stores the vtable 0x6b8bc8 and
// the type 0x456); no static post() follows it.
PlayerReadyEvent::PlayerReadyEvent(int destManagerId, int in_playerId, bool in_ready)
{
   type = PlayerReadyEventType;
   playerId = in_playerId;
   ready = in_ready;
   value = 0;
   flags.set(SimEvent::Guaranteed);
   flags.set(SimEvent::Ordered);
   address.set(PlayerManagerId, destManagerId);
}

void PlayerReadyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
   bs->write(ready);
   bs->write(value);
}

void PlayerReadyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
   bs->read(&ready);
   bs->read(&value);
}

IMPLEMENT_PERSISTENT_TAG(ScoreColumnInfoEvent, ScoreColumnInfoEventType);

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

IMPLEMENT_PERSISTENT_TAG(ScoreRowInfoEvent, ScoreRowInfoEventType);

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

IMPLEMENT_PERSISTENT_TAG(ScoreInfoRequestEvent, ScoreInfoRequestEventType);

// reconstruction (retail 1.000, 0x4222b8)
void ScoreInfoRequestEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(value1);
   bs->write(value2);
}

// reconstruction (retail 1.000, 0x422310): value1 is read in place, value2 through a local.
void ScoreInfoRequestEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&value1);
   int v;
   bs->read(&v);
   value2 = v;
}

// reconstruction (retail 1.000, 0x422364): creates a HostilitiesChangedEvent (vtable 0x6b8b2c, 0x20 B, type 0x468) and
// posts it to the PlayerManager of destManagerId. It precedes HostilitiesChangedEvent::getClass (0x4223e4).
void HostilitiesChangedEvent::post(SimManager *manager, int destManagerId)
{
   HostilitiesChangedEvent *ev = new HostilitiesChangedEvent();
   ev->address.set(PlayerManagerId, destManagerId);
   manager->postCurrentEvent(ev);
}

IMPLEMENT_PERSISTENT_TAG(HostilitiesChangedEvent, HostilitiesChangedEventType);

void HostilitiesChangedEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   packHostilities(bs);
}

void HostilitiesChangedEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   unpackHostilities(bs);
   address.set(PlayerManagerId, 0);
}

IMPLEMENT_PERSISTENT_TAG(HudMapViewOffsetEvent, HudMapViewOffsetEventType);

void HudMapViewOffsetEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(offset.x);
   bs->write(offset.y);
}

void HudMapViewOffsetEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->read(&offset.x);
   bs->read(&offset.y);
   address.set(PlayerManagerId, 0);
}

IMPLEMENT_PERSISTENT_TAG(GameInfoEvent, GameInfoEventType);

// retail 0x4224c0: the length is sent as an int and counts the terminator.
void GameInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   int len = strlen(text) + 1;
   bs->write(len);
   bs->write(len, text);
}

// retail 0x42251c
void GameInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   int len;
   bs->read(&len);
   bs->read(len, text);
   address.set(PlayerManagerId);
}

// retail 0x422578: sends a copy of the event to every client (one per ghost manager in GhostManagerSetId, 0x24).
bool PlayerManager::onSimCameraEasyEvent(const SimCameraEasyEvent *event)
{
   SimSet *set = (SimSet *) manager->findObject(GhostManagerSetId);
   for (int i = 0; i < set->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *) (*set)[i];
      SimCameraEasyEvent *ev = new SimCameraEasyEvent;
      *ev = *event;
      ev->flags.set(SimEvent::Guaranteed | SimEvent::Ordered);
      int id = gm->getOwner()->getId();
      ev->address.set(id, id);
      manager->postCurrentEvent(ev);
   }
   return true;
}

// retail 0x422680: the same for SimCameraOrbitEvent.
bool PlayerManager::onSimCameraOrbitEvent(const SimCameraOrbitEvent *event)
{
   SimSet *set = (SimSet *) manager->findObject(GhostManagerSetId);
   for (int i = 0; i < set->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *) (*set)[i];
      SimCameraOrbitEvent *ev = new SimCameraOrbitEvent;
      *ev = *event;
      ev->flags.set(SimEvent::Guaranteed | SimEvent::Ordered);
      int id = gm->getOwner()->getId();
      ev->address.set(id, id);
      manager->postCurrentEvent(ev);
   }
   return true;
}

IMPLEMENT_PERSISTENT_TAG(CDAudioCommandEvent, CDAudioCommandEventType);

// reconstruction (retail 1.000, 0x422764)
void CDAudioCommandEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(command);
   bs->write(count);
   for (int i = 0; i < count; i++)
      bs->write(ids[i]);
}

// reconstruction (retail 1.000, 0x4227e4): the address is reset to the local PlayerManager after reading.
void CDAudioCommandEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&command);
   bs->read(&count);
   for (int i = 0; i < count; i++)
      bs->read(&ids[i]);
   address.set(PlayerManagerId);
}

IMPLEMENT_PERSISTENT_TAG(PreLoadEvent, PreLoadEventType);

// reconstruction (retail 1.000, 0x422874): the length goes as a whole int (the other events send a BYTE).
void PreLoadEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   int len = strlen(name);
   bs->write(len);
   if (len)
      bs->write(len, name);
   bs->write(value);
}

// reconstruction (retail 1.000, 0x4228f0)
void PreLoadEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   name[0] = 0;
   int len;
   bs->read(&len);
   if (len)
      bs->read(len, name);
   name[len] = 0;
   bs->read(&value);
   address.set(PlayerManagerId, 0);
}

