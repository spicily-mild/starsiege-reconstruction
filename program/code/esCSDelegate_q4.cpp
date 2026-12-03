// Reconstruction (retail 1.000), Starsiege-only, PART q4 of esCSDelegate.cpp (retail 0x45e444-0x45eed0: p4 + onAdd + p5 merged, because onAdd's literals sit between p4's and p5's data and p4/p5 own those bytes; exact; 152nd we_escs). Names are GUESSES.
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


// 0x45e444 (Tribes FearCSDelegate::simDisconnect)
void ESCSDelegate::simDisconnect()
{
   if (manager->findObject(ServerManagerId))
   {
      Console->evaluate("cdAudioStop();", true);
      Parent::simDisconnect();
      SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
      ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->stop();
   }
   address[0] = 0;
}

// 0x45e4b0, slot 26 (Tribes FearCSDelegate::onGhostAlwaysDone): the client side is done receiving the always-ghosted objects
void ESCSDelegate::onGhostAlwaysDone(Net::PacketStream *pstream)
{
   if (!isServer)
   {
      Console->setBoolVariable("$Gui::RebuildMap", true);
      Console->setBoolVariable("Gui::AllStaticsGhosted", true);
      if (SimGame::isRecording)
         playerManager->sendPreLoadEvent();
      if (gSaveGame.flag16f0)
      {
         if (!Console->getBoolVariable("$Gui::PlayingDemo", false))
         {
            Console->setBoolVariable("$Gui::RebuildMap", true);
            playerManager->selectVehicle();
         }
      }
      Console->evaluate("setHudTimer(-1,1,\"\",1);", true);
      Console->evaluate("setHudTimer(-1,1,\"\",2);", true);
      Console->evaluate("setHudTimer(-1,1,\"\",3);", true);
      restorePrefs();
   }
}



// as in PlayerManager.cpp (retail copies the pointer before pushing strncpy's count, GUESS 0.4)
inline void setCurMission(const char *mission)
{
   strncpy(curMission, mission ? mission : "", 63);
   curMission[63] = 0;
}
inline void setAllowedTeams(BYTE t) { allowedTeams = t; }
// 0x45e57c: reads the $server:: settings into the PlayerManager file's globals (see PlayerManager.cpp) on the server, or notes the
// client delegate; the Version variable defaults to the game version; the last call measures the CPU speed (0x460cc4, another file)
extern void measureCpuSpeed(float *mhz, UInt32 *ticks, int a, bool *ok);   // 0x460cc4 (GUESS 0.2; a timing loop, not in this file)
inline void setOffset(Point2F offset) { mapViewOffset.x = offset.x; mapViewOffset.y = offset.y; }   // as in PlayerManager.cpp (GUESS 0.2)
bool ESCSDelegate::onAdd()
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      serverDelegate = this;
      setCurMission(Console->getVariable("$server::Mission"));
      int v = Console->getIntVariable("$server::MaxPlayers", 8);
      if (v <= 0)
         v = 8;
      maxPlayers = v;
      v = Console->getIntVariable("$server::SpawnLimit", 0);
      if (v <= 0)
         v = 0;
      spawnLimit = v;
      v = Console->getIntVariable("$server::FragLimit", 0);
      if (v <= 0)
         v = 0;
      fragLimit = v;
      v = Console->getIntVariable("$server::TimeLimit", 0);
      if (v <= 0 || v > 0x5a0)
         v = 0x5a0;
      if (v <= 0)
         v = 0;
      timeLimit = v;
      v = Console->getIntVariable("$server::TechLevelLimit", 0);
      if (v <= 0)
         v = 0;
      techLevelLimit = v;
      int t = Console->getFloatVariable("$server::CombatValueLimit", 0);
      combatValueLimit = t > 0.0f ? (float) t : 0.0f;
      t = Console->getFloatVariable("$server::MassLimit", 0);
      massLimit = t > 0.0f ? (float) t : 0.0f;
      t = Console->getFloatVariable("$server::TeamCombatValueLimit", 0);
      teamCombatValueLimit = t > 0.0f ? (float) t : 0.0f;
      t = Console->getFloatVariable("$server::TeamMassLimit", 0);
      teamMassLimit = t > 0.0f ? (float) t : 0.0f;
      dropInProgress = Console->getBoolVariable("$server::DropInProgress", true);
      teamPlay = Console->getBoolVariable("$server::TeamPlay", false);
      allowMixedTech = Console->getBoolVariable("$server::AllowMixedTech", true);
      factoryVehOnly = Console->getBoolVariable("$server::FactoryVehOnly", false);
      BYTE teams = 0;
      if (Console->getBoolVariable("$server::AllowTeamRed", true))
         teams |= 4;
      if (Console->getBoolVariable("$server::AllowTeamYellow", true))
         teams |= 1;
      if (Console->getBoolVariable("$server::AllowTeamBlue", true))
         teams |= 2;
      if (Console->getBoolVariable("$server::AllowTeamPurple", true))
         teams |= 8;
      setAllowedTeams(teams);
      Point2F origin(-4096.0f, 4096.0f);
      setOffset(origin);
      if (teamPlay)
         setHostilityTeamPlay();
      else
         setHostilityAll();
   }
   else
      clientDelegate = this;
   address[0] = 0;
   const char *version = Console->getVariable("Version");
   if (!version || !*version)
      Console->setVariable("Version", versionString);
   measureCpuSpeed(0, &cpuSpeed, 0, 0);
   return Parent::onAdd();
}



// 0x45e8e0 (Tribes FearCSDelegate::onConnectionRejected): the server refused the connect: back to the shell, show the reason in Error.dlg
void ESCSDelegate::onConnectionRejected(DNet::VC *vc, BYTE *data, int datalen)
{
   if (strcmp(vc->getAddressString(), address))
   {
      Console->printf(SimTagDictionary::getString(IDSTR_IGNORE_REJECT), vc->getAddressString(), address);
      return;
   }
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   Console->evaluate("GoToShellRes();", false);
   Console->evaluate(Console->getVariable("Gui::OnErrScreen"), false);
   char buf[256];
   sprintf(buf, SimTagDictionary::getString(manager, IDSTR_CONNECTION_REJECTED), data);
   Console->setVariable("Dlg::Error", buf);
   Console->evaluate("clientCursorOn();", true);
   canvas->onMessage(NULL, IDDLG_ERROR);
   ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->stop();
   Parent::onConnectionRejected(vc, data, datalen);
}

// 0x45ea20, slot 28 (Tribes FearCSDelegate::onConnectionError)
void ESCSDelegate::onConnectionError(Net::PacketStream *stream, const char *errorString)
{
   Parent::onConnectionError(stream, errorString);
   SimGroupObjectIdEvent event1(0);
   manager->processEvent(&event1);
   playerManager->removeAllClients();
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   Console->evaluate("GoToShellRes();", false);
   Console->evaluate("clientCursorOn();", true);
   ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->stop();
   if (Console->getBoolVariable("$Gui::ServerCreated", false))
      Console->evaluate("deleteServer();", false);
   Console->setVariable("$Dlg::Error", errorString);
   canvas->onMessage(NULL, IDGUI_MAIN_MENU);
   canvas->onMessage(NULL, IDDLG_ERROR);
}

// 0x45eb44 (Tribes FearCSDelegate::onConnectionDropped). Client: back to the shell with the right dialog (connection lost, debrief, training);
// server: the player is removed.
struct MissionBriefInfo { char pad[0x50]; const char *debriefCinematic; };   // as in PlayerManager.cpp (GUESS 0.1)
extern MissionBriefInfo *gMissionBriefInfo;   // 0x6e8448
extern void missionBriefReload();         // 0x552bc8 (was sub_552bc8; missionBrief_p1.cpp, GUESS 0.3)
struct CampaignInfo { char pad[0xfe80]; bool flagFE80; };
//extern CampaignInfo *gCampaignInfo;      // 0x74c2fc (GUESS 0.1)
void ESCSDelegate::onConnectionDropped(DNet::VC *vc, BYTE *data, int datalen, bool timeout)
{
   Net::PacketStream *ps = (Net::PacketStream *) vc->userData;
   if (isServer)
   {
      if (ps)
         playerManager->removeClient(ps->getId());
   }
   else
   {
      Console->evaluate("cdAudioStop();", true);
      if (strcmp(vc->getAddressString(), address))
      {
         Console->printf(SimTagDictionary::getString(IDSTR_IGNORE_CONNECT_DROP), vc->getAddressString(), address);
         return;
      }
      SimGroupObjectIdEvent event1(0);
      manager->processEvent(&event1);
      playerManager->removeAllClients();
      SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
      Console->evaluate("GoToShellRes();", false);
      Console->evaluate("clientCursorOn();", true);
      ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->stop();
      if (gSaveGame.flag16f0)
      {
         if (gSaveGame.flag16f0 && ((CampaignInfo *)gSaveGame.campaign)->flagFE80)
            canvas->onMessage(NULL, IDGUI_TRAINING);
         else
         {
            missionBriefReload();
            bool completed = !stricmp(Console->evaluate("missionObjStatus();", true, 0, 0), "ALL_COMPLETED");
            if (completed && gMissionBriefInfo->debriefCinematic && gMissionBriefInfo->debriefCinematic[0])
               SimMessageEvent::post(playerManager, 0xe);
            else
               canvas->onMessage(NULL, IDGUI_DEBRIEF);
         }
      }
      else
      {
         if (!Console->getBoolVariable("$Gui::ServerCreated", false))
         {
            char buf[512];
            if (datalen)
               sprintf(buf, "%s %s", SimTagDictionary::getString(IDSTR_CONNECTION_LOST), data);
            else
               strcpy(buf, SimTagDictionary::getString(IDSTR_CONNECTION_LOST));
            Console->setVariable("$Dlg::Error", buf);
            canvas->onMessage(NULL, IDGUI_MAIN_MENU);
            canvas->onMessage(NULL, IDDLG_ERROR);
         }
         else
         {
            if (Console->getBoolVariable("$Gui::AbortCampaign", false))
               canvas->onMessage(NULL, IDGUI_MAIN_MENU);
         }
      }
      if (!ps && timeout)
         Console->printf(SimTagDictionary::getString(IDSTR_CANNOT_CONNECT_TIME), vc->getAddressString());
   }
   Parent::onConnectionDropped(vc, data, datalen, timeout);
}

