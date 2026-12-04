// Reconstruction (retail 1.000), Starsiege-only: ESCSDelegate, the game's client/server delegate. Written as ONE file in retail address
// order; the lead's swaps lines cut it into parts at function starts. Layout and member names: recon/include/esCSDelegate.h.
// Bounds (evidence, a GUESS decided from the code): the file starts with the inline getClass() 0x45c800 (mov eax, t) of the
// IMPLEMENT_PERSISTENT(ESCSDelegate) at the top of the file (the static object t is at 0x71ee50, built by the static constructor
// 0x460630), then the compare function 0x45c808 (twin-integrated as J10J45c808) and processArguments 0x45c838. It ends after the
// type-descriptor blocks that follow the create function (0x4609f0) and the inline virtuals (0x460a28..0x460a60); 0x460cc4 (a timing
// loop with an exception frame) is another file. File name esCSDelegate.cpp is a GUESS (0.4).
// The Tribes counterpart is FearCSDelegate (tribes/program/code/FearCSDelegate.cpp): the structure (ctor / processArguments /
// simConnect / onConnectionRequested / addStreamClients / onGameInfoPacket) follows it, the bodies are Starsiege's.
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
char versionString[] = "V 001.000r";    // 0x6c3b9c: the game version string (sent in the connect request, the query reply and the ping reply)
char protocolTag[] = "es3a";            // 0x6c3ba7: the four bytes that open every connect request and game info reply
// 0x6c3bac: ten vehicle ids a joining client may not use (server side: the client's vehicle definition is marked not allowed); the
// count follows at 0x6c3bd4 (a variable in retail, not a constant: the loop reads it from memory)
int restrictedVehicles[] = { 0x1d, 0x28, 0x2a, 0x2b, 0x2c, 0x2d, 0x85, 0x86, 0x89, 0x8a };
int numRestrictedVehicles = 10;
ESCSDelegate *clientDelegate = 0;       // 0x6c3bd8 (set in onAdd for a client manager, cleared in the destructor)
ESCSDelegate *serverDelegate = 0;       // 0x6c3bdc (server manager)

IMPLEMENT_PERSISTENT(ESCSDelegate);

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
extern ComponentDefinition *findComponent(int id);  // 0x4192a8 (compType_p1.cpp, returns MountableDefinition *: the return type is not mangled; was findComponentDefinition (stand-in), 2026-12-04)
extern WeaponDefinition *findWeaponData(int id);        // 0x49839c (weaponArray_p4.cpp, returns WeaponData *: the return type is not mangled; was findWeaponDefinition (stand-in), 2026-12-04)
extern bool gFlag_74d85c;                // 0x74d85c (as in PlayerManager.cpp, GUESS 0.1)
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
extern void setHostilityAll();          // 0x4195f4, teamHost_p1.cpp (onAdd: teamPlay false); was the stand-in setHostilityMode, 2026-12-04
extern void setHostilityTeamPlay();     // 0x4195d4, teamHost_p1.cpp (onAdd: teamPlay true); was setHostilityModeTeams (stand-in), 2026-12-04

#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)
class Object27c : public SimObject       // the object 0x27c of the manager (GUESS 0.1): +0x84 gets the manager's current time
{
public:
   char pad[0x84 - 0x4c];
   float time;
};
#include "playerPacketStream_p.h"   // PlayerPacketStreamClient (2026-11-29: was the stand-in `class PlayerPSC` with PlayerPSC(bool) 0x4199e4 and sub_41a4dc 0x41a4dc;
                                    // beginRecording 0x41a4dc is swapped as playerPacketStream_p3b; tables/placeholder_names.csv)
extern void clearObject3();                // 0x4022d4 (netStats_p4.cpp; was the stand-in sub_4022d4, 2026-12-04) (called after the loading screen is set)

// ---- the banned-address list (retail 0x71eee8, a global Vector of {address, expiry time}; its static constructor is 0x460630)
struct BanEntry { char *address; float expires; };
Vector<BanEntry> banList;                // 0x71eee8 (name GUESS 0.4: filled by kick, read by onConnectionRequested)
static void addBan(const char *address, SimObject *object, int seconds, float expires);   // 0x4602b8
static void expireBans(float now);                                                         // 0x460350
static bool findBan(const char *address, float &expires);                                  // 0x4603c8

// 0x45c808 (twin-integrated as J10J45c808): the sort order of the id/flag pairs the connect info sends, highest id first
struct SortPair { int id; bool flag; };
static int __cdecl comparePairs(const void *a, const void *b)
{
   SortPair x = *(const SortPair *)a;
   SortPair y = *(const SortPair *)b;
   return y.id - x.id;
}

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

// as in PlayerManager.cpp (retail copies the pointer before pushing strncpy's count, GUESS 0.4)
inline void setCurMission(const char *mission)
{
   strncpy(curMission, mission ? mission : "", 63);
   curMission[63] = 0;
}
inline void setAllowedTeams(BYTE t) { allowedTeams = t; }
inline int positiveOr(int v, int dflt) { return v > 0 ? v : dflt; }     // the limits read back from the connect info (GUESS 0.2)

// the teams a player may join (PlayerManager.cpp has the same inline; retail loads 0xf or the mask into a byte register)
inline BYTE teamMask() { return !teamPlay ? 0xf : allowedTeams; }
inline Point2F getMapViewOffset() { return Point2F(mapViewOffset.x, mapViewOffset.y); }   // retail copies twice (GUESS 0.2)

// 0x45cecc (name GUESS 0.4; Tribes puts this in onConnectionRequested): makes the server side PacketStream for the accepted client
// and sends the connect info: the two ids, the mission name, the server settings, the hostility table and, per definition list
// (vehicles, components, weapons), the allowed flags sorted by id. "connect size: %d" is printed in the console.
void ESCSDelegate::sendConnectInfo(DNet::VC *vc)
{
   Net::PacketStream *ps = new Net::PacketStream(vc, Net::PacketStream::ReplyMode, NULL);
   SimObjectId id = managerIdGenerator.alloc();
   manager->addObject(ps, id);
   BitStream bs(vc->getDataBuffer(), 200);
   bs.writeInt(id, 32);
   bs.writeInt(manager->getId(), 32);
   int len = strlen(curMission);
   bs.write(BYTE(len));
   bs.write(len, curMission);
   bs.write(maxPlayers);
   bs.write(spawnLimit);
   bs.write(fragLimit);
   bs.write(timeLimit);
   bs.write(techLevelLimit);
   bs.write(combatValueLimit);
   bs.write(massLimit);
   bs.write(teamCombatValueLimit);
   bs.write(teamMassLimit);
   bs.write(teamPlay);
   bs.write(dropInProgress);
   bs.write(allowMixedTech);
   bs.write(teamMask());
   bs.write(factoryVehOnly);
   bs.write(getMapViewOffset().x);
   bs.write(getMapViewOffset().y);
   packHostilities(&bs);
   VectorPtr<VehicleDefinition *> *vlist = &vehicleDefs;
   bs.write(BYTE(vlist->size()));
   Vector<SortPair> pairs(5);
   int i;
   for (i = 0; i < vlist->size(); i++)
   {
      SortPair p;
      p.id = (*vlist)[i]->id;
      p.flag = (*vlist)[i]->allowed;
      pairs.push_back(p);
   }
   m_qsort(pairs.address(), pairs.size(), 8, comparePairs);
   for (i = 0; i < pairs.size(); i++)
      bs.writeFlag(pairs[i].flag);
   VectorPtr<ComponentDefinition *> *clist = &componentDefs;
   pairs.clear();
   bs.write(BYTE(clist->size()));
   for (i = 0; i < clist->size(); i++)
   {
      SortPair p;
      p.id = (*clist)[i]->id;
      p.flag = (*clist)[i]->allowed;
      pairs.push_back(p);
   }
   m_qsort(pairs.address(), pairs.size(), 8, comparePairs);
   for (i = 0; i < pairs.size(); i++)
      bs.writeFlag(pairs[i].flag);
   VectorPtr<WeaponDefinition *> *wlist = &weaponDefs;
   pairs.clear();
   bs.write(BYTE(wlist->size()));
   for (i = 0; i < wlist->size(); i++)
   {
      SortPair p;
      p.id = (*wlist)[i]->id;
      p.flag = (*wlist)[i]->allowed;
      pairs.push_back(p);
   }
   m_qsort(pairs.address(), pairs.size(), 8, comparePairs);
   for (i = 0; i < pairs.size(); i++)
      bs.writeFlag(pairs[i].flag);
   Console->printf("connect size: %d", bs.getBytePtr() - vc->getDataBuffer());
   vc->accept(vc->getDataBuffer(), bs.getBytePtr() - vc->getDataBuffer());
   addStreamClients(ps);
   vc->userData = (DWORD) ps;
}

// 0x45d5c8, vtable slot 27 (Tribes FearCSDelegate::onConnectionAccepted): the client side of the connect. Reads the two ids, tells the
// manager its new id (SimGroupObjectIdEvent), makes the PacketStream (a recording one when $recorderFileName is set), then reads the
// server settings and the allowed flags of the definition lists back, and opens the loading screen.
void ESCSDelegate::onConnectionAccepted(DNet::VC *vc, BYTE *data, int datalen)
{
   if (strcmp(vc->getAddressString(), address))
   {
      Console->printf(SimTagDictionary::getString(0x1feed), vc->getAddressString(), address);
      return;
   }
   Console->setBoolVariable("$Gui::LoadedSavedVehicle", true);
   Console->setBoolVariable("$Gui::PlayingDemo", false);
   BitStream bs(data, datalen);
   UInt32 manId = bs.readInt(32);
   UInt32 remoteId = bs.readInt(32);
   SimGroupObjectIdEvent event1(manId);
   manager->processEvent(&event1);
   const char *demoFileName = Console->getVariable("recorderFileName");
   Net::PacketStream *ps;
   if (demoFileName[0])
      ps = new Net::PacketStream(vc, Net::PacketStream::RecordMode, demoFileName);
   else
      ps = new Net::PacketStream(vc, Net::PacketStream::NormalMode, NULL);
   Console->setVariable("recorderFileName", "");
   manager->addObject(ps, remoteId);
   addStreamClients(ps);
   vc->userData = (DWORD) ps;
   BYTE nameLen;
   char mission[64];
   bs.read(&nameLen);
   bs.read(nameLen, mission);
   mission[nameLen] = 0;
   if (mission[0])
      setCurMission(mission);
   int v;
   bs.read(&v);
   maxPlayers = positiveOr(v, 8);
   bs.read(&v);
   spawnLimit = positiveOr(v, 0);
   bs.read(&v);
   fragLimit = positiveOr(v, 0);
   bs.read(&v);
   timeLimit = positiveOr(v, 0);
   bs.read(&v);
   techLevelLimit = positiveOr(v, 0);
   float f;
   bs.read(&f);
   combatValueLimit = (int) f > 0.0f ? (float)(int) f : 0.0f;
   bs.read(&f);
   massLimit = (int) f > 0.0f ? (float)(int) f : 0.0f;
   bs.read(&f);
   teamCombatValueLimit = (int) f > 0.0f ? (float)(int) f : 0.0f;
   bs.read(&f);
   teamMassLimit = (int) f > 0.0f ? (float)(int) f : 0.0f;
   bool b;
   bs.read(&b);
   teamPlay = b;
   bs.read(&b);
   dropInProgress = b;
   bs.read(&b);
   allowMixedTech = b;
   BYTE mask;
   bs.read(&mask);
   allowedTeams = mask;
   bs.read(&b);
   factoryVehOnly = b;
   float x, y;
   bs.read(&x);
   bs.read(&y);
   mapViewOffset.x = x;
   mapViewOffset.y = y;
   unpackHostilities(&bs);
   Vector<SortPair> pairs(5);
   int i;
   for (i = 0; i < vehicleDefs.size(); i++)
   {
      SortPair p;
      p.id = vehicleDefs[i]->id;
      pairs.push_back(p);
   }
   m_qsort(pairs.address(), pairs.size(), 8, comparePairs);
   BYTE count;
   bs.read(&count);
   for (i = 0; i < count; i++)
   {
      VehicleDefinition *def = findVehicleDefinition(pairs[i].id);
      def->allowed = bs.readFlag();
      for (int k = 0; k < numRestrictedVehicles; k++)
      {
         if (def->id == restrictedVehicles[k])
         {
            def->allowed = false;
            break;
         }
      }
   }
   pairs.clear();
   for (i = 0; i < componentDefs.size(); i++)
   {
      SortPair p;
      p.id = componentDefs[i]->id;
      pairs.push_back(p);
   }
   m_qsort(pairs.address(), pairs.size(), 8, comparePairs);
   bs.read(&count);
   for (i = 0; i < count; i++)
      findComponent(pairs[i].id)->allowed = bs.readFlag();
   pairs.clear();
   for (i = 0; i < weaponDefs.size(); i++)
   {
      SortPair p;
      p.id = weaponDefs[i]->id;
      pairs.push_back(p);
   }
   m_qsort(pairs.address(), pairs.size(), 8, comparePairs);
   bs.read(&count);
   for (i = 0; i < count; i++)
      findWeaponData(pairs[i].id)->allowed = bs.readFlag();
   playerManager->removeAllClients();
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   if (!gFlag_74d85c)
   {
      canvas->onMessage(NULL, 0x186b3);
      Console->evaluate("InitQuickChat();", true);
   }
   Console->setBoolVariable("Gui::AllStaticsGhosted", false);
   ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->start();
   ((Object27c *) manager->findObject(0x27c))->time = manager->getCurrentTime();
   playerManager->sendScoreInfoRequest(0);
}

// 0x45dff8 (name GUESS 0.3): a LOOPBACK connection gets its own packet rate and size; the normal values are saved
void ESCSDelegate::useLoopbackPrefs()
{
   prefsChanged = true;
   savedPacketRate = Console->getIntVariable("pref::PacketRate", 10);
   savedPacketSize = Console->getIntVariable("pref::PacketSize", 200);
   Console->setIntVariable("pref::PacketRate", Console->getIntVariable("pref::LoopbackPacketRate", 30));
   Console->setIntVariable("pref::PacketSize", Console->getIntVariable("pref::LoopbackPacketSize", 1024));
}

// 0x45e084 (name GUESS 0.3): puts the saved values back
void ESCSDelegate::restorePrefs()
{
   if (prefsChanged)
   {
      prefsChanged = false;
      Console->setIntVariable("pref::PacketRate", savedPacketRate);
      if (!gFlag_74d85c)
         Console->setIntVariable("pref::PacketSize", savedPacketSize);
   }
}

// 0x45e0cc (Tribes FearCSDelegate::simConnect). The connect request: "es3a", the version, the password, the client's vehicle,
// the three definition counts, name, squad, team and auto-drop.
bool ESCSDelegate::simConnect(const char *transportAddress)
{
   if (isServer)
      return false;
   if (!strcmp("LOOPBACK", transportAddress))
      useLoopbackPrefs();
   char text[23];
   BYTE buffer[DNet::MaxPacketSize];
   text[22] = 0;
   BitStream bs(buffer, 0x5dc);
   bs.write(4, protocolTag);
   bs.writeString(versionString);
   const char *var = Console->getVariable("$client::Password");
   strncpy(text, var ? var : "", 22);
   bs.writeString(text);
   SimObject *vehicle = findFvhObject(Console->getVariable("$client::Vehicle"), manager);
   if (bs.writeFlag(vehicle != NULL))
   {
      BYTE vbuf[256];
      MemRWStream mem(256, vbuf);
      vehicle->store(mem);
      int size = mem.getPosition();
      bs.writeInt(size, 8);
      bs.write(size, vbuf);
      delete vehicle;
   }
   bs.write(BYTE(vehicleDefs.size()));
   bs.write(BYTE(weaponDefs.size()));
   bs.write(BYTE(componentDefs.size()));
   var = Console->getVariable("$client::Name");
   strncpy(text, var ? var : "no name", 22);
   bs.writeString(text);
   var = Console->getVariable("$client::SquadName");
   strncpy(text, var ? var : "no name", 22);
   bs.writeString(text);
   bs.write(BYTE(Console->getIntVariable("$client::Team", 0)));
   bs.writeFlag(Console->getBoolVariable("$client::autoDrop", true));
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   if (canvas->getContentControl()->getTag() != IDBMP_LOADING)
   {
      canvas->onMessage(NULL, IDGUI_LOADING);
      clearObject3();
   }
   if (connect(transportAddress, buffer, bs.getBytePtr() - buffer))
   {
      strcpy(address, transportAddress);
      return true;
   }
   return false;
}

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
      if (gFlag_74d85c)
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
      Point2F origin(-4096.0f, 4096.0f);
      setAllowedTeams(teams);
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
extern CampaignInfo *gCampaignInfo;      // 0x74c2fc (GUESS 0.1)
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
      if (gFlag_74d85c)
      {
         if (gFlag_74d85c && gCampaignInfo->flagFE80)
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

// 0x45eed0 (Tribes FearCSDelegate::onGameInfoPacket handles the GameSpy query: 'p' ping / 'r' status request of 3 bytes). Starsiege's
// answers 'p' with 'q' and 'r' with 's' (+ the two bytes it got, then 'r'), game name, version, host name, the password flag,
// dedicated, drop-in, mission started, the player count and the maximum; 'r' adds the mission, the CPU speed and the settings and one
// name and team byte per player (as many as fit in 1400 bytes).
void ESCSDelegate::onGameInfoPacket(const char *transportAddress, BYTE *data, int datalen)
{
   if ((data[0] == 'p' || data[0] == 'r') && datalen == 3)
   {
      char buf[1500];
      char text[23];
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
      if (!name[0])
         name = SimTagDictionary::getString(IDSTR_NO_NAME);
      strncpy(text, name, 22);
      strm.writeString(text);
      const char *pass = Console->getVariable("$server::Password");
      strm.write(BYTE(pass[0] != 0));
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
   if (!name[0])
      name = SimTagDictionary::getString(IDSTR_NO_NAME);
   strncpy(text, name, 22);
   bs->writeString(text);
   int gameType = 1;
   bs->write(gameType);
   strncpy(text, curMission, 22);
   bs->writeString(text);
   const char *pass = Console->getVariable("$server::Password");
   unsigned flags = pass[0] != 0;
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
   BYTE mode = 2;
   if (!teamPlay)
      mode = 1;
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
   int room = 0x5d2 - (bs->getBytePtr() - start);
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
   int dummy;
   bs.read(&dummy);
   bs.readString(text);
   strncpy(out.mission, text, 22);
   int v;
   bs.read(&v);
   out.flags = v;
   bs.read(&v);
   out.cpuSpeed = v;
   BYTE mode;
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

// 0x45fa54 (Tribes FearCSDelegate has no gotGameInfo): a game info reply arrived: read it and hand it to the join screen
void ESCSDelegate::gotGameInfo(const Parent::GameInfo &gameInfo)
{
   Object281 *screen = (Object281 *) manager->findObject(0x281);
   if (screen)
   {
      GameInfo info;
      if (readGameInfo(gameInfo, info) < 2)
         screen->sub_537104(&info);
   }
}

// 0x45fb84
int ESCSDelegate::getGameInfo(Parent::GameInfo &gameInfo, int maxDataSize, int dataLeftToRead)
{
   BitStream bs(gameInfo.data, maxDataSize);
   writeGameInfo(&bs, gameInfo.data);
   gameInfo.dataSize = bs.getBytePtr() - gameInfo.data;
   return 0;
}

// 0x45fbf8: a ping reply arrived (the first byte 0xfd, the name area holds "es3a", the status flags, the version and the host name):
// copy what it says into a GameInfo, ask for the full game info when the version matches, and hand it to the join screen
void ESCSDelegate::gotPingInfo(const PingInfo &pingInfo)
{
   if (pingInfo.gameType == 0xfd)
   {
      const char *name = pingInfo.name;
      if (!memcmp(name, protocolTag, 4))
      {
         GameInfo info;
         memcpy(info.version, name + 5, 10);
         info.version[10] = 0;
         memcpy(info.serverName, name + 0xf, 0x11);
         strcpy(info.address, pingInfo.address);
         info.ping = pingInfo.ping;
         info.numPlayers = pingInfo.playerCount;
         info.maxPlayers = pingInfo.maxPlayers;
         info.flags = (BYTE) name[4];
         info.pingOnly = true;
         if (!strcmp(info.version, versionString))
         {
            pushGameInfoRequest(pingInfo.address, pingInfo.ping);
            info.match = true;
         }
         else
            info.match = false;
         Object281 *screen = (Object281 *) manager->findObject(0x281);
         if (screen)
            screen->sub_537104(&info);
      }
   }
}

// 0x45fdf8: the ping reply: 0xfd, the player and maximum counts, a status byte (bit 0 password, 1 dedicated, 2 drop in progress,
// 3 mission started, 4 dynamix, 5 won), the version and the host name in the name area (see gotPingInfo)
void ESCSDelegate::getPingInfo(PingInfo &pingInfo)
{
   pingInfo.gameType = 0xfd;
   pingInfo.maxPlayers = maxPlayers;
   pingInfo.playerCount = playerManager->clients.size();
   pingInfo.name[4] = 0;
   pingInfo.name[4] |= Console->getVariable("$server::Password")[0] != 0;
   pingInfo.name[4] |= Console->getBoolVariable("$server::Dedicated", false) ? 2 : 0;
   pingInfo.name[4] |= dropInProgress ? 4 : 0;
   pingInfo.name[4] |= playerManager->missionStartRun ? 8 : 0;
   pingInfo.name[4] |= Console->getBoolVariable("$server::dynamix", false) ? 0x10 : 0;
   pingInfo.name[4] |= Console->getBoolVariable("$server::wonnet", false) ? 0x20 : 0;
   memcpy(pingInfo.name, protocolTag, 4);
   memcpy(pingInfo.name + 5, versionString, 10);
   const char *host = Console->getVariable("$server::HostName");
   if (strlen(host) < 0x11)
      strcpy(pingInfo.name + 0xf, host);
   else
      memcpy(pingInfo.name + 0xf, host, 0x10);
   pingInfo.name[0x1f] = 0;
}

// 0x45ff3c (Tribes FearCSDelegate has none): a master server answered with its message of the day. Its first packet carries the
// newest game version ("V 001.000r" style) in the motd: when that is newer than ours the player is told; the rest of the motd is shown
extern const char *versionFormat;        // 0x6b76c8 (PlayerManager.cpp, GUESS 0.3)
void ESCSDelegate::gotMasterServer(const char *address, const char *name, const char *motd, bool firstPacket)
{
   if (firstPacket)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager && motd)
      {
         int major, minor, newMajor, newMinor;
         if (sscanf(versionString, versionFormat, &major, &minor) == 2)
         {
            if (sscanf(motd, versionFormat, &newMajor, &newMinor) == 2)
            {
               if (newMajor > major || (newMajor == major && newMinor > minor))
                  playerManager->showPriorityMessage(SimTagDictionary::getString(IDSTR_NEWER_VER_OF_STARSIEGE));
            }
            if (strlen(motd) >= 10)
            {
               char buf[512];
               if (!name)
                  name = SimTagDictionary::getString(manager, IDSTR_UNKNOWN);
               sprintf(buf, SimTagDictionary::getString(manager, IDSTR_MASTER_MOTD), name);
               int len = strlen(buf);
               const char *p = motd + 10;
               while (*p && isspace(*p))
                  p++;
               if (*p)
               {
                  strncpy(buf + len, p, 511 - len);
                  buf[511] = 0;
                  playerManager->showPriorityMessage(buf);
               }
            }
         }
      }
   }
}

// 0x46009c, slot 37 (Tribes has kick(playerId, reason)): disconnect a player with a message; the server only
void ESCSDelegate::kick(int playerId, const char *reason)
{
   if (isServer)
   {
      SimObject *obj = manager->findObject(playerId);
      Net::PacketStream *ps = dynamic_cast<Net::PacketStream *>(obj);
      if (ps)
      {
         playerManager->removeClient(playerId);
         if (!reason || !*reason)
            reason = SimTagDictionary::getString(IDSTR_NONE_GIVEN);
         char buf[512];
         sprintf(buf, SimTagDictionary::getString(IDSTR_KICKED_MESG), reason);
         ps->getVC()->disconnect((BYTE *) buf, strlen(buf) + 1);
         ps->connectionDied();
         ps->deleteObject();
      }
   }
   else
      Console->printf(SimTagDictionary::getString(IDSTR_NOT_SERVER));
}

// 0x460180 (name GUESS 0.4): kick and ban the player's address for the given minutes
void ESCSDelegate::banKick(int playerId, int minutes, const char *reason)
{
   if (minutes >= 0)
   {
      if (isServer)
      {
         SimObject *obj = manager->findObject(playerId);
         Net::PacketStream *ps = dynamic_cast<Net::PacketStream *>(obj);
         if (ps)
         {
            playerManager->removeClient(playerId);
            const char *why = (reason && *reason) ? reason : SimTagDictionary::getString(IDSTR_NONE_GIVEN);
            char buf[512];
            sprintf(buf, SimTagDictionary::getString(IDSTR_BANNED_MSG), why, minutes);
            addBan(ps->getVC()->getAddressString(), ps, minutes * 60, minutes * 60 + manager->getCurrentTime());
            ps->getVC()->disconnect((BYTE *) buf, strlen(buf) + 1);
            ps->connectionDied();
            ps->deleteObject();
         }
      }
      else
         Console->printf(SimTagDictionary::getString(IDSTR_NOT_SERVER));
   }
}

// 0x4602b8 (name GUESS 0.4; the second and third arguments are not used by the body)
static void addBan(const char *address, SimObject *object, int seconds, float expires)
{
   BanEntry e;
   if (address)
   {
      e.address = new char[strlen(address) + 1];
      strcpy(e.address, address);
   }
   else
      e.address = 0;
   e.expires = expires;
   banList.push_back(e);
}

// 0x460350 (GUESS 0.4): removes the bans that ran out
static void expireBans(float now)
{
   for (int i = banList.size() - 1; i >= 0; i--)
   {
      if (banList[i].expires <= now)
      {
         delete [] banList[i].address;
         banList.erase(i);
      }
   }
}

// 0x4603c8 (GUESS 0.4): is the address banned (the expiry time comes back)
static bool findBan(const char *address, float &expires)
{
   for (int i = 0; i < banList.size(); i++)
   {
      if (!stricmp(banList[i].address, address))
      {
         expires = banList[i].expires;
         return true;
      }
   }
   return false;
}

// 0x46040c (name GUESS 0.3; called by the recruit and join screens): is a transport of that name active
bool ESCSDelegate::findTransport(const char *name)
{
   for (int i = 0; i < transportList.size(); i++)
   {
      if (!strcmp(name, transportList[i]->getName()))
         return true;
   }
   return false;
}

// 0x460454 (name GUESS 0.3): Session::activate with an error message in the console when it fails
bool ESCSDelegate::activateTransport(const char *name, int port)
{
   bool ok = Parent::activate(name, port) != 0;
   if (!ok)
   {
      Console->printf(SimTagDictionary::getString(IDSTR_SESSION_OPEN),
                      SimTagDictionary::getString(isServer ? IDSTR_LWRCASE_SERVER : IDSTR_UPPER_CLIENT), name, port,
                      SimTagDictionary::getString(ok ? IDSTR_OKAY : IDSTR_ERROR));
   }
   return ok;
}

// 0x4604cc: the master server the delegate pinged ($Inet::Master1..3) did not answer: poll the next one
void ESCSDelegate::serverPingTimeout(const char *address)
{
   char var[256];
   for (int i = 1; i <= 3; i++)
   {
      sprintf(var, "$Inet::Master%d", i);
      const char *master = Console->getVariable(var);
      if (!strcmp(address, master))
      {
         Console->printf(SimTagDictionary::getString(IDSTR_MASTER_SERVER_NOT_RESPOND), i, master);
         if (i < 3)
         {
            for (;;)
            {
               i++;
               if (i > 3)
                  return;
               sprintf(var, "$Inet::Master%d", i);
               const char *next = Console->getVariable(var);
               if (next && *next)
               {
                  Console->printf(SimTagDictionary::getString(IDSTR_POLLING_MASTER));
                  pushPingInfoRequest(next, 0);
                  return;
               }
            }
         }
         Console->printf(SimTagDictionary::getString(IDSTR_END_MASTER_LIST));
      }
   }
}

// 0x4605e4
ESCSDelegate::~ESCSDelegate()
{
   if (isServer)
      serverDelegate = 0;
   else
      clientDelegate = 0;
}
