// Reconstruction (retail 1.000), Starsiege-only, PART esCSDelegate_q1 of esCSDelegate.cpp (0x45c838 processArguments, onConnectionRequested, addStreamClients, playDemo; exact; 152nd we_escs). Names are GUESSES.
// lead 2026-11-30). The whole file is recon/program/code/esCSDelegate.cpp (bounds evidence, layout, the functions that do not match yet). Names are GUESSES.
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
void addBan(const char *address, SimObject *object, int seconds, float expires);   // 0x4602b8
void expireBans(float now);                                                         // 0x460350
bool findBan(const char *address, float &expires);                                  // 0x4603c8

// 0x45c838. Tribes FearCSDelegate::processArguments creates the managers (sensor, decal, data block, path, player); Starsiege's
// creates only the PlayerManager (the other objects are made elsewhere).
bool ESCSDelegate::processArguments(int argc, const char **argv)
{
   if (Parent::processArguments(argc, argv))
   {
      playerManager = new PlayerManager;
      manager->addObject(playerManager);
      return true;
   }
   Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, IDSTR_INVALID_SERVER_PORT));
   return false;
}

// 0x45c8a0. Tribes FearCSDelegate::onConnectionRequested checks the packet version, game string, version, password and the number
// of clients, then makes a PacketStream and a PlayerManager client. Starsiege's reads: "es3a" tag, version string, password, the
// three definition counts (vehicles, weapons, components: a mismatch rejects the client), the sent vehicle, name, squad, team and
// auto-drop flag. A banned address, a full server, "no drop in progress" and a wrong password reject first.
void ESCSDelegate::onConnectionRequested(DNet::VC *vc, BYTE *data, int datalen)
{
   const char *rejectString = 0;
   if (!isServer)
      rejectString = SimTagDictionary::getString(manager, IDSTR_CN_ERR_CONNECT_TO_CLIENT);
   char message[256];
   char name[23];
   float expires;
   if (!rejectString)
   {
      expireBans(manager->getCurrentTime());
      if (findBan(vc->getAddressString(), expires))
      {
         sprintf(message, "You have been banned from this server for %d minutes.", (int)((expires - manager->getCurrentTime()) / 60.0) + 1);
         rejectString = stringTable.insert(message, false);
      }
   }
   name[22] = 0;
   BitStream bs(data, datalen);
   char squad[23];
   if (!rejectString)
   {
      bs.read(4, name);
      name[4] = 0;
      if (strcmp(name, protocolTag))
         rejectString = SimTagDictionary::getString(manager, IDSTR_CN_ERR_FAILED_VALIDATION);
   }
   if (!rejectString)
   {
      bs.readString(name);
      if (strcmp(name, versionString))
         rejectString = SimTagDictionary::getString(manager, IDSTR_CN_ERR_BAD_VERSION);
   }
   if (!rejectString && playerManager->clients.size() >= maxPlayers)
      rejectString = SimTagDictionary::getString(manager, IDSTR_CN_ERR_SERVER_FULL);
   if (!rejectString)
   {
      const char *password = Console->getVariable("$server::Password");
      bs.readString(name);
      const char *address = vc->getAddressString();
      if (address && strnicmp(address, "COM", 3) && password[0] && strcmp(password, name))
         rejectString = "Invalid Password";
   }
   if (!dropInProgress && playerManager->missionStartRun)
      rejectString = SimTagDictionary::getString(manager, IDSTR_SERVER_NO_DROP_ERROR);
   int vehicleSize = 0;
   void *vehicleData = 0;
   if (!rejectString)
   {
      if (bs.readFlag())
      {
         vehicleSize = bs.readInt(8);
         vehicleData = new char[vehicleSize];
         bs.read(vehicleSize, vehicleData);
         Vehicle *v = loadVehicleFromMemory(vehicleSize, vehicleData);
         if (!v)
         {
            vehicleSize = 0;
            delete [] (char *) vehicleData;
            vehicleData = 0;
         }
         else
            delete v;
      }
      else
      {
         vehicleSize = 0;
         vehicleData = 0;
      }
   }
   if (!rejectString)
   {
      BYTE count;
      bs.read(&count);
      if (count != vehicleDefs.size())
         rejectString = SimTagDictionary::getString(IDSTR_CN_ERR_BAD_NUM_VEHICLES);
   }
   if (!rejectString)
   {
      BYTE count;
      bs.read(&count);
      if (count != weaponDefs.size())
         rejectString = SimTagDictionary::getString(IDSTR_CN_ERR_BAD_NUM_WEAPONS);
   }
   if (!rejectString)
   {
      BYTE count;
      bs.read(&count);
      if (count != componentDefs.size())
         rejectString = SimTagDictionary::getString(IDSTR_CN_ERR_BAD_NUM_COMPONENTS);
   }
   if (!rejectString)
   {
      sendConnectInfo(vc);
      bs.readString(name);
      name[22] = 0;
      bs.readString(squad);
      squad[22] = 0;
      BYTE team;
      bs.read(&team);
      bool autoDrop = bs.readFlag();
      Net::PacketStream *ps = (Net::PacketStream *) vc->userData;
      playerManager->clientAdded(ps->getId(), name, squad, team, vehicleSize, vehicleData, autoDrop);
   }
   else
      vc->reject((BYTE *) rejectString, strlen(rejectString) + 1);
}

// 0x45cd58. Tribes FearCSDelegate::addStreamClients adds a PlayerPSC and a GhostManager to the stream.
void ESCSDelegate::addStreamClients(Net::PacketStream *ps)
{
   Parent::addStreamClients(ps);
   PlayerPacketStreamClient *psc = new PlayerPacketStreamClient(SimGame::get()->getManager(SimGame::SERVER) == manager);
   manager->registerObject(psc);
   ps->addObject(psc);
   ps->assignName(psc, "PlayerPSC");
   psc->beginRecording();
   Net::GhostManager *gm = new Net::GhostManager(true);
   manager->addObject(gm);
   ps->addObject(gm);
   ps->assignName(gm, "GhostManager");
   if (isServer)
      gm->activate();
}

// 0x45ce20 (the demo is played through the loading screen; the PlayerManager's clients are dropped first)
bool ESCSDelegate::playDemo(const char *fileName)
{
   Console->evaluate("cdAudioStop();", true);
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   Console->evaluate("clientCursorOff();", true);
   Console->setBoolVariable("$Gui::PlayingDemo", true);
   canvas->onMessage(NULL, IDGUI_LOADING);
   clearObject3();
   playerManager->removeAllClients();
   if (!Parent::playDemo(fileName))
      return false;
   ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->start();
   return true;
}

