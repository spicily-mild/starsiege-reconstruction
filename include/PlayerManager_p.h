// Private header of the PlayerManager draft (recon/program/code/PlayerManager.cpp) and its partial files: the declarations that
// stood at the head of the draft until 2026-11-30 (moved so a single function can go into a part; scripts/part_move.py). Nothing
// else includes it. The globals are DEFINED in PlayerManager.cpp (retail _DATA order 0x6b764c-0x6b76df); here they are extern.
#ifndef _PLAYERMANAGER_P_H_
#define _PLAYERMANAGER_P_H_

#include "simBase.h"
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
#include "vehicle_p.h"          // class Vehicle (W-060 step 4; was a stub of 15 members here)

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
extern BYTE hostileMask[4];            // 0x71e074 (the table HostilitiesChangedEvent sends, per team the hostile mask, PROGRESS_LOG 136th; was teamHostility, GUESS 0.5)
extern int sub_4194c4(char team);        // 0x4194c4 (1, 2, 4, 8 -> 0..3, else -1; the name teamHost_p1.cpp defines; was teamIndex, GUESS 0.4)
const char *getTeamName(BYTE team, SimManager *manager);   // 0x4193d0 (GUESS 0.4)
extern void chat41b59cSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay);   // 0x41b59c (chatHelpers_41b59c.cpp; was broadcastMessage, GUESS 0.2)
extern void chat41b5d8SendB(SimManager *manager, int channel, int a, const char *msg, int sound);       // 0x41b5d8 (the name chatHelpers_41b59c.cpp defines, swapped; was broadcastSound (stand-in), 2026-12-04)
extern void flushMapView();              // 0x512b94 (in the HudMapView file; GUESS 0.2)
extern void censorString(char *text);    // 0x5596a4 ($pref::ChatCensor; in the chat file; GUESS 0.3)
namespace SimGui { void hudSetMode(bool a, bool b); }   // 0x509350 (hudManager_p3.cpp, swapped; as hudManager_p.h; was setGuiFlags (stand-in), 2026-12-04)
// 0x55ac80 is stopShellMusic() of cdAudio_p.h (was the stand-in fn55ac80 here; H-006, 2026-12-01)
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
// findVehicleDefinition(int): 0x4670c0, declared once in vehicle_p.h (returns VehicleDef *, GUESS 0.4)

// W-060 step 4 (2026-11-30): the VehicleAI and Vehicle stubs that stood here are merged into vehicle_p.h's Vehicle (offsets and
// members agree; names there kept, the stub's names are was-comments in tables/placeholder_names.csv). Retail 0x4670c0 returns what
// vehicle_p.h calls VehicleDef (no vtable view); the callers here that dynamic_cast it cast it to the polymorphic stub first.
class Herc : public Vehicle              // retail RTTI: Herc 3360 B (stub)
{
public:
   char padHerc[3360 - 2864];            // Vehicle is 2864 B (retail RTTI), Herc 3360 B
   Herc(int definitionId, int unknown);  // 0x49adf4
};
class Tank : public Vehicle              // retail RTTI: Tank 3312 B (stub)
{
public:
   char padTank[3312 - 2864];            // Tank 3312 B
   Tank(int definitionId, int unknown);  // 0x42edd4
};
typedef char PM_Herc_size_check[sizeof(Herc) == 3360 ? 1 : -1];   // retail RTTI Herc 3360 B
typedef char PM_Tank_size_check[sizeof(Tank) == 3312 ? 1 : -1];   // retail RTTI Tank 3312 B
extern Vehicle *loadVehicleFromMemory(int size, const void *data);           // 0x467da0 (retail name)
namespace SimGui { void labUnsuitable(SimManager *manager, Vehicle *v, bool silent); }   // 0x4eedb4 (vehCustController_p.h; was configureVehicle, GUESS 0.2)

// was class SquadTable / gSquadTable (stand-in, 2026-12-04): the object at 0x74c16c is gSaveGame (SaveGame.h); clear 0x556fd4 is
// SaveGame::clearBlob, set 0x557000 is SaveGame::saveVehicle (SaveGameRest_p2.cpp, swapped). SaveGame.h is included by the files that
// call them (PlayerManager.cpp), not here: through this header it drops the Vector<const char *> communals of PlayerManager_e2/e3/pa/p0b.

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

#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)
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
#include "forceScopeHandler_p.h"     // ForceScopeHandler (was the stand-in Object289 declared here; H-018)
// was class Object28e (find 0x45bbb8, fn45c3d0 0x45c3d0) and class ClientObject15 (fn5af408 0x5af408), stand-ins (2026-12-04): they are
// DustManager::get / DustManager::clearPools (dustManager.h) and Sfx::Manager::play (soundFX.h), as the swapped PlayerManager_pb.cpp uses them.

// CDAudio: the stand-in here (base SimObject; play 0x55a69c, stop slot 25, fn55a7d4, fn55a7bc) was replaced by cdAudio_p.h (H-006, 2026-12-01;
// sources.py CDAudio stopShellMusic: no Tribes, fork or June 1999 debug build name; retail RTTI CDAudio 136 B, base Redbook; cdAudio.cpp swapped whole):
// play -> playTracks, fn55a7d4 -> stopFaded, fn55a7bc -> clearPlaylist (names GUESSES 0.3, placeholder_names.csv).
#include "cdAudio_p.h"

namespace SimGui
{
class WaitRoomDelegate : public Delegate     // retail RTTI name; member-function names GUESSES (0.1-0.3)
{
public:
   void focusControl(int tag);           // 0x53de1c (selects a tab by its tag; the name waitRoomDelegate_p4.cpp defines; was wr_53de1c, 160th)
   void checkVehicleAllowed(int id, int state);   // 0x53def4 (waitRoomDelegate_x3.cpp, swapped; was wr_53def4 (stand-in), 2026-12-04)
   void setTabA(int id);                 // 0x53e040 (waitRoomDelegate_x3.cpp; was wr_53e040 (stand-in), 2026-12-04)
   void setTabB(int id);                 // 0x53e0c0 (waitRoomDelegate_x3.cpp; was wr_53e0c0 (stand-in), 2026-12-04)
   void setTabC(int id);                 // 0x53e130 (waitRoomDelegate_x3.cpp; was wr_53e130 (stand-in), 2026-12-04)
   void setTabD(int id);                 // 0x53e188 (waitRoomDelegate_x3.cpp; was wr_53e188 (stand-in), 2026-12-04)
   void setTabE();                       // 0x53e1d0 (waitRoomDelegate_x3.cpp; was wr_53e1d0 (stand-in), 2026-12-04)
   void setHelpTagText(const char *text);   // 0x53e1ec (waitRoomDelegate_x3.cpp; was wr_53e1ec(void *) (stand-in), 2026-12-04)
};
// SimGui::PlayDelegate: playDelegate_p.h (through actionCoordinator.h; was a stand-in with only onEscape here, W-046 2026-11-28)
};

// ---- the draft's globals (defined in PlayerManager.cpp; evidence and confidence in its comments)
struct MapViewOffset { float x, y; };
extern MapViewOffset mapViewOffset;   // 0x6b76c0
extern bool missionStarted;   // 0x6b764c: set when onMissionStart has run (read by Tank, Flyer, Turret, Vehicle)
extern int messageCounter;   // 0x6b7650: the high word of each scheduled message (also PlayDelegate 0x53b7ec)
extern char curMission[64];   // 0x6b7654: the mission being played / cycled to
extern int maxPlayers;   // 0x6b7694: $server::MaxPlayers
extern int spawnLimit;   // 0x6b7698: $server::SpawnLimit
extern int fragLimit;   // 0x6b769c: $server::FragLimit
extern int timeLimit;   // 0x6b76a0: $server::TimeLimit (minutes)
extern int techLevelLimit;   // 0x6b76a4: $server::TechLevelLimit
extern float combatValueLimit;   // 0x6b76a8: $server::CombatValueLimit
extern float massLimit;   // 0x6b76ac: $server::MassLimit
extern float teamCombatValueLimit;   // 0x6b76b0: $server::TeamCombatValueLimit
extern float teamMassLimit;   // 0x6b76b4: $server::TeamMassLimit
extern bool teamPlay;   // 0x6b76b8: $server::TeamPlay
extern bool dropInProgress;   // 0x6b76b9: $server::DropInProgress
extern bool allowMixedTech;   // 0x6b76ba: $server::AllowMixedTech
extern BYTE allowedTeams;   // 0x6b76bb: mask of the teams a player may join
extern bool factoryVehOnly;   // 0x6b76bc: $server::FactoryVehOnly
extern const char *versionFormat;   // 0x6b76c8 (read by ESCSDelegate::gotMasterServer; GUESS 0.3)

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
   return !(hostileMask[sub_4194c4(team1)] & team2);
}

#endif
