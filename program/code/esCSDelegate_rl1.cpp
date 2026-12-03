// Reconstruction (retail 1.000), Starsiege-only, PART esCSDelegate_rl1 of esCSDelegate.cpp (0x45eed0 onGameInfoPacket, 0x45f380 writeGameInfo, 0x45f6c8 readGameInfo; 153rd wf_escs). Names are GUESSES.
// New spellings: a name pointer reused for HostName and Password, `strncpy(text, name[0] ? name : getString(..), 22)`, locals declared in retail slot order (BYTE mode, int v, int dummy).
// ---- the whole file's includes and declarations (its definitions made extern here)
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal of the code (C38)
#include "grdFile.h"
#include "simAction.h"
#include "simBase.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "tString.h"
#include "stringTable.h"
#include "m_point.h"
#include "m_qsort.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"
#include "netCSDelegate.h"
#include "netGhostManager.h"
#include "simNetObject.h"
#include "PlayerManager.h"
#include "esCSDelegate.h"
#include "memstrm.h"
#include <string.h>
#include <stdlib.h>

// string and object tags (tables/tag_refs_retail.csv; names from the 1999 Gui.Strings.cs / the tag table)
#define IDSTR_INVALID_SERVER_PORT       0x1fc5b
#define IDSTR_CN_ERR_CONNECT_TO_CLIENT  0x1fd65
#define IDSTR_CN_ERR_FAILED_VALIDATION  0x1fd66
#define IDSTR_CN_ERR_BAD_VERSION        0x1fd67
#define IDSTR_CN_ERR_SERVER_FULL        0x1fd68
#define IDSTR_SERVER_NO_DROP_ERROR      0x1fcde
#define IDSTR_CN_ERR_BAD_NUM_VEHICLES   0x1fd69
#define IDSTR_CN_ERR_BAD_NUM_WEAPONS    0x1ff22
#define IDSTR_CN_ERR_BAD_NUM_COMPONENTS 0x1ff23
#define IDSTR_IGNORE_CONNECT_REQUEST    0x1fd65
#define IDGUI_LOADING                   0x186ae
#define IDGUI_MAIN_MENU                 0x186ad
#define IDGUI_DEBRIEF                   0x186bd
#define IDGUI_TRAINING                  0x186c1
#define IDDLG_ERROR                     0x1adb4
#define IDBMP_LOADING                   0x2712c
#define IDSTR_IGNORE_REJECT             0x1feee
#define IDSTR_CONNECTION_REJECTED       0x2003b
#define IDSTR_IGNORE_CONNECT_DROP       0x1feef
#define IDSTR_CONNECTION_LOST           0x1ff0d
#define IDSTR_CANNOT_CONNECT_TIME       0x1ff0e
#define IDSTR_NO_NAME                   0x1ff0f
#define IDSTR_SENDING_PLAYERS           0x1ff10
#define IDSTR_KICKED_MESG               0x1ff11
#define IDSTR_NONE_GIVEN                0x1ff12
#define IDSTR_NOT_SERVER                0x1ff13
#define IDSTR_BANNED_MSG                0x1ff14
#define IDSTR_SESSION_OPEN              0x1ff15
#define IDSTR_LWRCASE_SERVER            0x1ff16
#define IDSTR_UPPER_CLIENT              0x1ff17
#define IDSTR_ERROR                     0x1fbde
#define IDSTR_OKAY                      0x1fbdc
#define IDSTR_MASTER_SERVER_NOT_RESPOND 0x1ff19
#define IDSTR_POLLING_MASTER            0x1ff1a
#define IDSTR_END_MASTER_LIST           0x1ff1b
#define IDSTR_NEWER_VER_OF_STARSIEGE    0x1fd83
#define IDSTR_MASTER_MOTD               0x1fd84
#define IDSTR_UNKNOWN                   0x1fc77

// ---- the file's own globals, in retail _DATA order (0x6c3b9c-0x6c3be0). Names GUESSES (0.3).
extern char versionString[];    // 0x6c3b9c: the game version string (sent in the connect request, the query reply and the ping reply)
extern char protocolTag[];            // 0x6c3ba7: the four bytes that open every connect request and game info reply
// 0x6c3bac: ten vehicle ids a joining client may not use (server side: the client's vehicle definition is marked not allowed); the
// count follows at 0x6c3bd4 (a variable in retail, not a constant: the loop reads it from memory)
extern int restrictedVehicles[];   // defined in esCSDelegate.cpp
extern int numRestrictedVehicles;
extern ESCSDelegate *clientDelegate;   // 0x6c3bd8
extern ESCSDelegate *serverDelegate;   // 0x6c3bdc


// ---- other files' functions and globals (names GUESSES; retail addresses)
class Vehicle : public SimNetObject { };   // stub (as in PlayerManager.cpp)
extern SimObject *findFvhObject(const char *name, SimManager *manager);   // 0x467dc8 (SaveGame.h)
extern Vehicle *loadVehicleFromMemory(int size, const void *data);   // 0x467da0
struct VehicleDefinition                 // retail RTTI VehicleDefinition 392 B (the Dat plugin's list entries)
{
   int id0;                              // +0
   int id;                               // +4
   char pad08[0x17c - 0x8];
   bool allowed;                         // +0x17c (a vehicle a joining client may use; GUESS 0.3)
};
struct ComponentDefinition { int id; char pad04[0xb0 - 4]; bool allowed; };   // +0xb0 (GUESS 0.2); first dword the id
struct WeaponDefinition { int id; char pad04[0x178 - 4]; bool allowed; };      // +0x178 (GUESS 0.2)
extern VectorPtr<VehicleDefinition *> vehicleDefs;      // 0x71f860 (count; array at 0x71f86c): defined by the Dat plugin file (GUESS 0.4)
extern VectorPtr<ComponentDefinition *> componentDefs;  // 0x71e064 (array 0x71e070)
extern VectorPtr<WeaponDefinition *> weaponDefs;        // 0x7208c0 (array 0x7208cc; Weapon.h calls them weaponDataCount / weaponDataList)
extern VehicleDefinition *findVehicleDefinition(int id);      // 0x4670c0
extern ComponentDefinition *findComponentDefinition(int id);  // 0x4192a8
extern WeaponDefinition *findWeaponDefinition(int id);        // 0x49839c
#include "SaveGame.h"   // gSaveGame (0x74c16c): retail 0x74d85c is its flag16f0, 0x74c2fc its campaign (the parts name them through it: the
                         // whole file's gFlag_74d85c / gCampaignInfo would be unresolved externals inside the swapped SaveGameRest_p3 BSS)
//extern bool gFlag_74d85c;                // 0x74d85c (as in PlayerManager.cpp, GUESS 0.1)
extern int maxPlayers;                   // 0x6b7694 ... the PlayerManager file's globals (PlayerManager.cpp, GUESS names there)
extern int spawnLimit, fragLimit, timeLimit, techLevelLimit;
extern float combatValueLimit, massLimit, teamCombatValueLimit, teamMassLimit;
extern bool teamPlay, dropInProgress, allowMixedTech;
extern BYTE allowedTeams;
extern bool factoryVehOnly;
extern char curMission[64];
struct MapViewOffset { float x, y; };
extern MapViewOffset mapViewOffset;
extern void packHostilities(BitStream *bs);
extern void unpackHostilities(BitStream *bs);
extern void setHostilityAll();          // 0x4195f4, teamHost_p1.cpp (onAdd: teamPlay false); was the stand-in setHostilityMode
extern void setHostilityTeamPlay();     // 0x4195d4, teamHost_p1.cpp (onAdd: teamPlay true); was setHostilityModeTeams

#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)
class Object27c : public SimObject       // the object 0x27c of the manager (GUESS 0.1): +0x84 gets the manager's current time
{
public:
   char pad[0x84 - 0x4c];
   float time;
};
#include "playerPacketStream_p.h"   // PlayerPacketStreamClient (2026-11-29: was the stand-in `class PlayerPSC` with PlayerPSC(bool) 0x4199e4 and sub_41a4dc 0x41a4dc;
                                    // beginRecording 0x41a4dc is swapped as playerPacketStream_p3b; tables/placeholder_names.csv)
extern void clearObject3();                // 0x4022d4 (netStats_p4.cpp; was the stand-in sub_4022d4) (called after the loading screen is set; GUESS 0.1)

// ---- the banned-address list (retail 0x71eee8, a global Vector of {address, expiry time}; its static constructor is 0x460630)
struct BanEntry { char *address; float expires; };
extern Vector<BanEntry> banList;   // 0x71eee8
static void addBan(const char *address, SimObject *object, int seconds, float expires);   // 0x4602b8
static void expireBans(float now);                                                         // 0x460350
static bool findBan(const char *address, float &expires);                                  // 0x4603c8


// 0x45eed0 (Tribes FearCSDelegate::onGameInfoPacket handles the GameSpy query: 'p' ping / 'r' status request of 3 bytes). Starsiege's
// answers 'p' with 'q' and 'r' with 's' (+ the two bytes it got, then 'r'), game name, version, host name, the password flag,
// dedicated, drop-in, mission started, the player count and the maximum; 'r' adds the mission, the CPU speed and the settings and one
// name and team byte per player (as many as fit in 1400 bytes).
void ESCSDelegate::onGameInfoPacket(const char *transportAddress, BYTE *data, int datalen)
{
   if ((data[0] == 'p' || data[0] == 'r') && datalen == 3)
   {
      char text[23];
      char buf[1500];
      text[22] = 0;
      MemRWStream strm(1400, buf);
      if (data[0] == 'p')
         strm.write(BYTE('q'));
      else
         strm.write(BYTE('s'));
      strm.write(BYTE(data[1]));
      strm.write(BYTE(data[2]));
      strm.write(BYTE('r'));
      strm.writeString("Starsiege");
      strm.writeString(versionString);
      const char *name = Console->getVariable("$server::HostName");
      strncpy(text, name[0] ? name : SimTagDictionary::getString(IDSTR_NO_NAME), 22);
      strm.writeString(text);
      name = Console->getVariable("$server::Password");
      strm.write(BYTE(name[0] != 0));
      strm.write(BYTE(Console->getBoolVariable("$server::Dedicated", false)));
      strm.write(BYTE(dropInProgress));
      strm.write(BYTE(playerManager->missionStartRun));
      ((StreamIO &) strm).write(playerManager->clients.size());
      ((StreamIO &) strm).write(maxPlayers);
      strm.write(BYTE(teamPlay));
      if (data[0] == 'r')
      {
         strncpy(text, curMission, 22);
         strm.writeString(text);
         strm.write(UInt16(cpuSpeed));
         strm.write(BYTE(factoryVehOnly));
         strm.write(BYTE(allowMixedTech));
         ((StreamIO &) strm).write(spawnLimit);
         ((StreamIO &) strm).write(fragLimit);
         ((StreamIO &) strm).write(timeLimit);
         ((StreamIO &) strm).write(techLevelLimit);
         ((StreamIO &) strm).write(combatValueLimit);
         ((StreamIO &) strm).write(massLimit);
         unsigned count = playerManager->clients.size();
         int room = 1400 - strm.getPosition();
         unsigned fit = room / 0x18;
         Console->printf(SimTagDictionary::getString(IDSTR_SENDING_PLAYERS), count);
         if (fit < count)
            count = fit;
         ((StreamIO &) strm).write(count);
         for (unsigned i = 0; i < count; i++)
         {
            PlayerManager::PlayerRep *rep = playerManager->clients[i];
            strncpy(text, rep->name, 22);
            strm.writeString(text);
            strm.write(BYTE(rep->team));
         }
      }
      send(transportAddress, (BYTE *) buf, strm.getPosition());
   }
   else
      Parent::onGameInfoPacket(transportAddress, data, datalen);
}

// 0x45f380 (name GUESS 0.4): the game info reply (the server's answer to a GameInfoQuery): tag, version, host name, the game type (1),
// the mission, the status flags, the CPU speed, team play, the limits and the players (name, team, vehicle) that still fit
void ESCSDelegate::writeGameInfo(BitStream *bs, BYTE *start)
{
   char text[23];
   text[22] = 0;
   bs->write(4, protocolTag);
   bs->writeString(versionString);
   const char *name = Console->getVariable("$server::HostName");
   strncpy(text, name[0] ? name : SimTagDictionary::getString(IDSTR_NO_NAME), 22);
   bs->writeString(text);
   int gameType = 1;
   bs->write(gameType);
   strncpy(text, curMission, 22);
   bs->writeString(text);
   unsigned flags = 0;
   name = Console->getVariable("$server::Password");
   if (name[0])
      flags |= 1;
   if (Console->getBoolVariable("$server::Dedicated", false))
      flags |= 2;
   if (dropInProgress)
      flags |= 4;
   if (playerManager->missionStartRun)
      flags |= 8;
   if (Console->getBoolVariable("$server::dynamix", false))
      flags |= 0x10;
   if (Console->getBoolVariable("$server::wonnet", false))
      flags |= 0x20;
   bs->write(flags);
   bs->write(cpuSpeed);
   BYTE mode = teamPlay ? 2 : 1;
   bs->write(mode);
   bs->write(spawnLimit);
   bs->write(fragLimit);
   bs->write(timeLimit);
   bs->write(maxPlayers);
   bs->write(techLevelLimit);
   bs->write(combatValueLimit);
   bs->write(massLimit);
   bs->write(playerManager->clients.size());
   int count = playerManager->clients.size();
   unsigned room = 0x5dc - (bs->getBytePtr() - start) - 10;
   int fit = room / 0x1c;
   Console->printf(SimTagDictionary::getString(IDSTR_SENDING_PLAYERS), count);
   if (fit < count)
      count = fit;
   int sent = count;
   bs->write(sent);
   for (int i = 0; i < count; i++)
   {
      PlayerManager::PlayerRep *rep = playerManager->clients[i];
      strncpy(text, rep->name, 22);
      bs->writeString(text);
      BYTE team = rep->team;
      bs->write(team);
      int vehicle = rep->vehicleDefinition;
      bs->write(vehicle);
   }
}

// 0x45f6c8 (name GUESS 0.4): the client side of writeGameInfo. Returns 0 (read), 1 (the version differs: only the header is read) or
// 2 (the reply is not a game info reply)
int ESCSDelegate::readGameInfo(const Parent::GameInfo &in, GameInfo &out)
{
   BitStream bs((void *) in.data, in.dataSize);
   char text[256];
   bs.read(4, text);
   text[4] = 0;
   if (strcmp(text, protocolTag))
      return 2;
   bs.readString(text);
   strncpy(out.version, text, 22);
   bs.readString(text);
   strncpy(out.serverName, text, 22);
   strncpy(out.address, in.address, 40);
   out.ping = in.ping;
   out.match = !strcmp(out.version, versionString);
   if (!out.match)
      return 1;
   BYTE mode;
   int v;
   int dummy;
   bs.read(&dummy);
   bs.readString(text);
   strncpy(out.mission, text, 22);
   bs.read(&v);
   out.flags = v;
   bs.read(&v);
   out.cpuSpeed = v;
   bs.read(&mode);
   out.teamPlay = mode == 2 ? 2 : 1;
   bs.read(&v);
   out.spawnLimit = v;
   bs.read(&v);
   out.fragLimit = v;
   bs.read(&v);
   out.timeLimit = v;
   bs.read(&v);
   out.maxPlayers = v;
   bs.read(&v);
   out.techLevelLimit = v;
   bs.read(&v);
   out.combatValueLimit = v;
   bs.read(&v);
   out.massLimit = v;
   bs.read(&v);
   out.numPlayers = v;
   int count;
   bs.read(&count);
   for (int i = 0; i < count; i++)
   {
      GameInfo::PlayerInfo p;
      bs.readString(text);
      strncpy(p.name, text, 23);
      BYTE team;
      bs.read(&team);
      p.team = team;
      bs.read(&p.vehicle);
      out.players.push_back(p);
   }
   return 0;
}

class Object281 : public SimObject       // the object 0x281 of the manager: the join / recruit screen's delegate (GUESS 0.2)
{
public:
   void sub_537104(ESCSDelegate::GameInfo *info);   // 0x537104
};

