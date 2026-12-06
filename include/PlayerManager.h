// Reconstruction (retail 1.000): declarations of the Starsiege PlayerManager file (recon/program/code/PlayerManager.cpp, retail
// .text 0x41b64c-0x424090). Not a 1999 header: in the 1999 file these classes were probably declared in the .cpp or in a game
// header (unknown; the file name itself is a GUESS, 0.4). Merged from the member files PlayerManager_wpm*.cpp / _wip.cpp and
// the event headers PlayerManagerEvents.h / PlayerManager_e1..e7.h / _pl.h (those stay for the partial files).
// Class names of the events and of PlayerManager, and the member functions named "retail", are from the retail RTTI and
// vtable-override names; every other name (data members, member functions, defines) is a GUESS (confidence in the comments
// of the member files and below). Offsets and sizes are from retail (RTTI: PlayerManager 1260 B, events per class).
#ifndef _PLAYERMANAGER_H_
#define _PLAYERMANAGER_H_
#include "simBase.h"
#include "simEv.h"
#include "tVector.h"
#include "m_point.h"
#include "bitstream.h"
#include "netPacketStream.h"

#define PlayerManagerId                 SimRangeNum(AppIdRange, 115)     // 0x273, guessed name
#define ServerManagerId                 2048                             // 0x800, guessed name

// event types (tables/event_types.csv; names after the classes, GUESS 0.5)
#define SimCameraOrbitEventType         SimRangeNum(AppTypeRange, 19)    // 0x445
#define SimCameraEasyEventType          SimRangeNum(AppTypeRange, 21)    // 0x447
#define VehicleCreateRequestEventType   SimRangeNum(AppTypeRange, 26)    // 0x44c
#define PlayerAddEventType              SimRangeNum(AppTypeRange, 27)    // 0x44d (Tribes: AppTypeRange + 9)
#define PlayerRemoveEventType           SimRangeNum(AppTypeRange, 28)    // 0x44e (Tribes: AppTypeRange + 10)
#define PlayerReadyEventType            SimRangeNum(AppTypeRange, 36)    // 0x456
#define PlayerSelectVehicleEventType    SimRangeNum(AppTypeRange, 37)    // 0x457
#define PlayerInfoEventType             SimRangeNum(AppTypeRange, 38)    // 0x458
#define MissionInfoEventType            SimRangeNum(AppTypeRange, 41)    // 0x45b
#define GameStatusEventType             SimRangeNum(AppTypeRange, 43)    // 0x45d
#define MissionEndNotifyEventType       SimRangeNum(AppTypeRange, 44)    // 0x45e
#define ScoreColumnInfoEventType        SimRangeNum(AppTypeRange, 45)    // 0x45f
#define ScoreRowInfoEventType           SimRangeNum(AppTypeRange, 46)    // 0x460
#define ScoreInfoRequestEventType       SimRangeNum(AppTypeRange, 47)    // 0x461
#define PlayerResumeEventType           SimRangeNum(AppTypeRange, 48)    // 0x462
#define PlayerSuicideEventType          SimRangeNum(AppTypeRange, 49)    // 0x463
#define ServerPriorityMessageEventType  SimRangeNum(AppTypeRange, 51)    // 0x465
#define HostilitiesChangedEventType     SimRangeNum(AppTypeRange, 54)    // 0x468
#define HudMapViewOffsetEventType       SimRangeNum(AppTypeRange, 60)    // 0x46e
#define GameInfoEventType               SimRangeNum(AppTypeRange, 61)    // 0x46f
#define CDAudioCommandEventType         SimRangeNum(AppTypeRange, 63)    // 0x471
#define PreLoadEventType                SimRangeNum(AppTypeRange, 64)    // 0x472

class Vehicle;
class PlayerPSC;
class PlayerManager;
class ScoreRowInfoEvent;
class ScoreColumnInfoEvent;
class PlayerReadyEvent;
class SimCameraEasyEvent;
class SimCameraOrbitEvent;

// retail 0x41b64c alloc / 0x41b68c free; out-of-line ctor/dtor copies 0x422fd0 / 0x422fe0 (array of PlayerManager::teams).
// One score record: a column string per score column (a player's at PlayerRep+0xcc, a team's at PlayerManager+0x4a8).
// Name GUESS (0.3); scoreSequence is Tribes' name (0.6). The ctor clears +4, +8, +0 in that order (retail 0x422fd0).
struct ScoreRep
{
   int numColumns;                       // +0
   char **scoreColumns;                  // +4
   int scoreSequence;                    // +8

   ScoreRep() { scoreColumns = NULL; scoreSequence = 0; numColumns = 0; }
   ~ScoreRep() { free(); }
   void alloc(int columns);              // 0x41b64c
   void free();                          // 0x41b68c
};

// ---- the events (class names from the retail RTTI / vtable-override names; members GUESSES; SimEvent is 0x20 B)

class GameStatusEvent : public SimEvent  // 32 B, vtable 0x6b8e38; ctor inline (0x41cac8)
{
public:
   GameStatusEvent() { type = GameStatusEventType; flags |= Guaranteed; flags |= Ordered; }
   DECLARE_PERSISTENT(GameStatusEvent);
};

class PlayerResumeEvent : public SimEvent
{
public:
   PlayerResumeEvent() {}
   // inline in retail 0x41fbd8: type 0x462, guaranteed, ordered, to the PlayerManager of `managerId`
   PlayerResumeEvent(int managerId)
   {
      type = 0x462;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(PlayerManagerId, managerId);
   }
   DECLARE_PERSISTENT(PlayerResumeEvent);
};

class ServerPriorityMessageEvent : public SimEvent
{
public:
   char message[256];                    // +0x20

   ServerPriorityMessageEvent() {}
   // inline in retail 0x41bb3c and 0x41bc94
   ServerPriorityMessageEvent(int managerId, const char *msg)
   {
      type = 0x465;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(PlayerManagerId, managerId);
      strncpy(message, msg, 255);
   }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ServerPriorityMessageEvent);
};

class MissionEndNotifyEvent : public SimEvent
{
public:
   char *message;                        // +0x20, allocated by the ctor and unpack; freed by the dtor (0x423ef4)

   MissionEndNotifyEvent(int destManagerId = 0, const char *msg = NULL);
   ~MissionEndNotifyEvent() { delete [] message; }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(MissionEndNotifyEvent);
};

class VehicleCreateRequestEvent : public SimEvent   // 40 B, vtable 0x6b8e04
{
public:
   int vehicleId;                        // +0x20, sent as an 8-bit int biased by 2 (so -2..253)
   int sourceId;                         // +0x24, the client's manager id

   // inline in retail 0x41cac8 (PlayerManager_wpmm.cpp)
   // run H hb (2026-12-05): the heap copy at ActionCoordinator::onSimActionEvent (0x459d84-0x459dbd, inside the new's null check) stores
   // the address (0x273, 0x800) right after sourceId, so the inline constructor sets it (blockers.csv row actionCoordinator; the
   // stack copy at 0x41cb.. in PlayerManager::onGameStart shows the same; sources.py: PlayerSuicideEvent below does the same).
   VehicleCreateRequestEvent(int id = 0) { type = VehicleCreateRequestEventType; vehicleId = -2; sourceId = id; address.set(0x273, 0x800); }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(VehicleCreateRequestEvent);
};

class PlayerSuicideEvent : public SimEvent   // 36 B, vtable 0x6b8d34
{
public:
   int playerId;                         // +0x20

   // inline in retail 0x420354
   PlayerSuicideEvent(int in_playerId = 0)
   {
      type = 0x463;
      playerId = in_playerId;
      flags.set(Guaranteed);
      flags.set(Ordered);
      address.set(0x273, 0x800);
   }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerSuicideEvent);
};

class PlayerSelectVehicleEvent : public SimEvent   // 0x2c B
{
public:
   int dataSize;                         // +0x20
   char *data;                           // +0x24 (at most 255 bytes: the size is sent in 8 bits)
   int vehicle;                          // +0x28 (the player's manager id in every use seen)

   PlayerSelectVehicleEvent(int destManagerId = 0, int vehicle = 0, const void *data = NULL, int size = 0);
   ~PlayerSelectVehicleEvent() { delete [] data; }
   // retail 0x421370: a static post() (GUESS 0.55)
   static void post(SimManager *manager, int destManagerId, int vehicle, const void *data, int size);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerSelectVehicleEvent);
};

class MissionInfoEvent : public SimEvent   // 0x60 B
{
public:
   char name[64];                        // +0x20

   MissionInfoEvent(int destManagerId = 0, const char *name = NULL);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(MissionInfoEvent);
};

class PlayerInfoEvent : public SimEvent   // 0xa8 B
{
public:
   char name[64];                        // +0x20
   char name2[64];                       // +0x60 (the squad)
   BYTE byteValue;                       // +0xa0 (the team)
   int playerId;                         // +0xa4

   PlayerInfoEvent(int destManagerId = 0, int playerId = 0, const char *name = NULL, const char *name2 = NULL, BYTE byteValue = 0);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerInfoEvent);
};

// ---- the PlayerManager (1260 B, vtable 0x6b8f3c). Layout from retail; evidence per member in the member files.

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   // the player record (0xe4 B). Tribes: MainPlayerManager::PlayerRep {id, name, player}. Names GUESSES (0.3-0.6).
   struct PlayerRep
   {
      int id;                            // +0 (the client's manager id)
      char name[64];                     // +0x04
      char address[32];                  // +0x44 (CSDelegate::getConnectionString, cut to 31)
      char squad[64];                    // +0x64 (sent as PlayerAddEvent::name2)
      BYTE team;                         // +0xa4 (a one-bit team mask: 1, 2, 4 or 8)
      int kills;                         // +0xa8
      int deaths;                        // +0xac
      int spawns;                        // +0xb0 (compared with $server::SpawnLimit)
      int ping;                          // +0xb4
      bool flagB8;                       // +0xb8 (1 in the ctor, then clientAdded's last argument; at mission start such a
                                         //        client gets a VehicleCreateRequestEvent)
      Vehicle *playerObj;                // +0xbc
      int vehicleDefinition;             // +0xc0
      PlayerPSC *psc;                    // +0xc4 (the stream's object named "PlayerPSC")
      bool ready;                        // +0xc8
      ScoreRep scores;                   // +0xcc
      int lastScoreSequence;             // +0xd8 (Tribes name)
      int vehicleDataSize;               // +0xdc
      char *vehicleData;                 // +0xe0 (the saved vehicle, sent in PlayerSelectVehicleEvent)

      PlayerRep();
      ~PlayerRep() { delete [] vehicleData; }
   };

   int missionSequence;                  // +0x4c (bumped by startTimeLimit and missionEnd; the high word of the timer messages)
   bool missionEnded;                    // +0x50
   bool missionStartRun;                 // +0x51 (the script onMissionStart has run)
   char pad52[0x58 - 0x52];
   char gameInfo[0x400];                 // +0x58 (text sent to a joining player in a GameInfoEvent; setText 0x420e34)
   Vector<int> cdTracks;                 // +0x458 (sent in CDAudioCommandEvent; its template code is this file's, 0x42331c)
   Vector<PlayerRep *> clients;          // +0x468
   int numTeamColumns;                   // +0x478
   Vector<char *> teamColumnHeaders;     // +0x47c
   int numPlayerColumns;                 // +0x48c
   Vector<char *> playerColumnHeaders;   // +0x490
   int curScoreSequence;                 // +0x4a0 (Tribes name)
   bool flag4a4;                         // +0x4a4 (set when a scoreboard event has been received)
   bool flag4a5;                         // +0x4a5 (set by enterWaitRoom, cleared by clearScoreBoard)
   ScoreRep teams[4];                    // +0x4a8
   bool unknown4d8;                      // +0x4d8 (set by the constructor, removeAllClients and enterWaitRoom)
   VectorPtr<char *> messageQueue;       // +0x4dc (its template code is Vector<void*>'s, 0x402558)

   // retail posts some events with a virtual call (slot 0x54 = SimObject::postCurrentEvent); Tribes' SimManager hides it
   // with non-virtual overloads, hence the cast (PlayerManager_wpms.cpp).
   SimObject *eventTarget() { return (SimObject *)manager; }

   PlayerManager();                      // 0x41b6cc
   ~PlayerManager();                     // 0x41b79c (retail name)
   bool onAdd();                         // 0x41bdb0 (retail name)
   void onRemove();                      // 0x41bec4 (retail name)
   bool processEvent(const SimEvent *event);   // 0x41e00c (retail name)
   void onDeleteNotify(SimObject *obj);  // 0x4209e4 (retail name)

   void scheduleMessage(SimTime delay);  // 0x41b8a8
   void queueMessage(const char *msg);   // 0x41b940
   void dequeueMessage();                // 0x41b9a0
   void setMapViewOffset(Point2F offset);    // 0x41b9e8
   void sendPriorityMessage(const char *msg, unsigned char teamMask, int playerId, bool excludeLocal);   // 0x41bb3c
   void showPriorityMessage(const char *msg);  // 0x41bc94
   void removeAllClients();              // 0x41bd1c
   void clearScoreBoard();               // 0x41bef4
   void sendPlayerInfo(PlayerRep *cr);   // 0x41bfd0
   void initScoreBoard();                // 0x41c03c
   void sendScoreBoard(int id);          // 0x41c248
   void onScoreEvent(const ScoreRowInfoEvent *ev);         // 0x41c2f8
   void sendScores(int id);              // 0x41c340
   void sendScoreInfoRequest(int id);    // 0x41c460
   void sendPreLoadEvent();              // 0x41c51c
   void updateScores();                  // 0x41c5e4
   void onScoreBoardEvent(const ScoreColumnInfoEvent *ev); // 0x41ca2c
   void missionStart(int id);            // 0x41cac8
   BYTE chooseTeam(BYTE team);           // 0x41ccc0
   void clientAdded(int id, const char *name, const char *squad, BYTE team, int vehicleSize, const void *vehicleData, bool flag);  // 0x41cd88
   void makeUniqueName(const char *name, char *out);   // 0x41d54c
   void removeClient(int id);            // 0x41d61c
   PlayerRep *findClient(int id);        // 0x41d760 (Tribes name)
   PlayerRep *findClient(SimObject *obj);    // 0x41d794
   PlayerRep *findClient(const char *name);  // 0x41d7cc
   void sendReady(bool ready);           // 0x41d818
   void missionReset();                  // 0x41d86c
   void resetKills();                    // 0x41d98c
   void startTimeLimit();                // 0x41d9c0
   void missionEnd();                    // 0x41dbd4
   void enterWaitRoom();                 // 0x41dcdc
   void cycleToNextMission();            // 0x41de4c (name from the project's tables)
   void showPriorityMessageDialog();     // 0x41fa10
   void onPriorityMessageClosed();       // 0x41fb34
   void onPlayerReady(const PlayerReadyEvent *ev);   // 0x41fbd8
   void selectVehicle();                 // 0x4201bc
   static void refreshSquad();           // 0x4201e0 (static: its body never reads this, PlayDelegate 0x53b86d calls it with no object)
   void sendSelectVehicle(const void *data, int size);     // 0x4202b0 (name from the project's name table)
   void sendPlayerInfo(const char *name, const char *name2, BYTE value);   // 0x4202f0
   void suicide();                       // 0x420354
   void wait_4203f0(int id, int state);
   void wait_4204f0(int id);
   void wait_42055c(int id);
   void wait_4205d4(int id);
   void wait_420640(int id);
   void wait_4206ac();
   void wait_420710();
   void setPlayerVehicle(const void *data, int size, int playerId);   // 0x420778 (retail name)
   void onPlayerKilled(int killerId, int victimId);   // 0x420a18
   void listPlayers();                   // 0x420d6c
   void missionEndNotify(const char *msg);   // 0x420de0
   void setText(const char *in_text);    // 0x420e34
   bool onSimCameraEasyEvent(const SimCameraEasyEvent *event);     // 0x422578
   bool onSimCameraOrbitEvent(const SimCameraOrbitEvent *event);   // 0x422680
};

// retail 0x41cd88 / 0x41e00c (inline at both): the fields in this order.
inline PlayerManager::PlayerRep::PlayerRep()
{
   id = 0;
   name[0] = 0;
   address[0] = 0;
   squad[0] = 0;
   team = 0;
   kills = 0;
   deaths = 0;
   spawns = 0;
   ping = 0;
   ready = false;
   flagB8 = true;
   playerObj = NULL;
   vehicleDefinition = 0;
   psc = NULL;
   vehicleDataSize = 0;
   vehicleData = 0;
   lastScoreSequence = -1;
}

class PlayerAddEvent : public SimEvent   // 0xb4 B
{
public:
   int pid;                              // +0x20 (Tribes name)
   char name[64];                        // +0x24 (Tribes name)
   char name2[64];                       // +0x64 (the squad)
   int value1;                           // +0xa4 (kills)
   int value2;                           // +0xa8 (deaths)
   int unused;                           // +0xac, neither sent nor set here
   BYTE byteValue;                       // +0xb0 (the team)

   PlayerAddEvent();

   static void post(SimManager *manager, PlayerManager::PlayerRep *pr, int destManagerId);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerAddEvent);
};

class PlayerRemoveEvent : public SimEvent
{
public:
   int pid;

   PlayerRemoveEvent();

   static void post(SimManager *manager, int removeId, int destManagerId);

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerRemoveEvent);
};

class PlayerReadyEvent : public SimEvent   // 0x2c B
{
public:
   int playerId;                         // +0x20
   bool ready;                           // +0x24
   int value;                            // +0x28 (the reason sent back: 1..4)

   PlayerReadyEvent(int destManagerId = 0, int playerId = 0, bool ready = false);   // 0x421b90

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PlayerReadyEvent);
};

// the scoreboard's column headers (0x1c4 B). isPlayer set: player columns (+0x48c / +0x490), else team columns.
class ScoreColumnInfoEvent : public SimEvent
{
public:
   enum { MaxDataSize = 400 };

   bool isPlayer;                        // +0x20
   int numColumns;                       // +0x24
   int firstColumn;                      // +0x28
   int columnCount;                      // +0x2c
   int dataSize;                         // +0x30
   char data[MaxDataSize];               // +0x34

   ScoreColumnInfoEvent(int destManagerId = 0, PlayerManager *pm = NULL, bool isPlayer = false, int firstColumn = 0);
   void addColumns(PlayerManager *pm) const;   // 0x421df0

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ScoreColumnInfoEvent);
};

// one score record (a player's or a team's) for one client (0x34c B)
class ScoreRowInfoEvent : public SimEvent
{
public:
   enum { MaxTextSize = 800 };

   bool isPlayer;                        // +0x20
   int id;                               // +0x24 (player id or team index)
   int textSize;                         // +0x28
   char text[MaxTextSize];               // +0x2c

   ScoreRowInfoEvent() {}
   ScoreRowInfoEvent(int destManagerId, bool isPlayer, int id, ScoreRep *row);
   void getRow(ScoreRep *row) const;     // 0x422114

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ScoreRowInfoEvent);
};

class ScoreInfoRequestEvent : public SimEvent   // 0x28 B, vtable 0x6b8ea0
{
public:
   int value1;                           // +0x20 (the requesting manager)
   int value2;                           // +0x24 (the player asked about)

   ScoreInfoRequestEvent() {}
   // inline in retail 0x41c460
   ScoreInfoRequestEvent(int _targetId, int _playerId)
   {
      value1 = _targetId;
      value2 = _playerId;
      type = 0x461;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(0x273, ServerManagerId);
   }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(ScoreInfoRequestEvent);
};

// retail 0x419694 / 0x4196bc (the file before this one): the 4-byte table at 0x71e074, 4 bits each. Names GUESS (0.3).
extern void packHostilities(BitStream *bs);
extern void unpackHostilities(BitStream *bs);

class HostilitiesChangedEvent : public SimEvent   // 0x20 B, vtable 0x6b8b2c
{
public:
   HostilitiesChangedEvent()
   {
      type = HostilitiesChangedEventType;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
   }

   static void post(SimManager *manager, int destManagerId);   // 0x422364 (GUESS 0.6)

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(HostilitiesChangedEvent);
};

class HudMapViewOffsetEvent : public SimEvent
{
public:
   Point2F offset;                       // +0x20

   HudMapViewOffsetEvent() {}
   // inline in retail 0x41b9e8
   HudMapViewOffsetEvent(int managerId, Point2F _offset)
   {
      type = 0x46e;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
      address.set(0x273, managerId);
      offset = _offset;
   }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(HudMapViewOffsetEvent);
};

class GameInfoEvent : public SimEvent    // 1056 B, vtable 0x6b8d9c
{
public:
   char text[0x400];                     // +0x20

   // inline in retail 0x41cd88 and 0x420e34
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

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(GameInfoEvent);
};

// the camera events the handlers 0x422578 / 0x422680 copy (RTTI: SimCameraOrbitEvent 48 B, SimCameraEasyEvent 76 B): simCameraEvents_p.h. Until W-049
// (2026-11-28) same-size stand-ins stood here (int m20..m2c and m20..m48, "constructors inline in a 1999 header that is not reconstructed"); they
// clashed with the real classes once a file included this header and a camera header together.
#include "simCameraEvents_p.h"

class CDAudioCommandEvent : public SimEvent   // 296 B, vtable 0x6b8dd0
{
public:
   int command;                          // +0x20: 1 in the ctor, 0 when the server sends its track list
   int count;                            // +0x24: number of entries of ids that are sent
   int ids[64];                          // +0x28

   CDAudioCommandEvent() { type = CDAudioCommandEventType; command = 1; count = 0; }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(CDAudioCommandEvent);
};

class PreLoadEvent : public SimEvent     // 0xa8 B
{
public:
   char name[132];                       // +0x20
   int value;                            // +0xa4

   PreLoadEvent() {}
   // inline in retail 0x41c51c and 0x41e00c
   PreLoadEvent(int managerId, const char *in_name)
   {
      type = PreLoadEventType;
      strncpy(name, in_name, 0x80);
      name[0x80] = 0;
      value = managerId;
      flags.set(SimEvent::Guaranteed);
      flags.set(SimEvent::Ordered);
   }

   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(PreLoadEvent);
};

#endif
