// Reconstruction (cc_skel, 2026-12-03): ESBasePlugin::consoleCallback, retail 1.000 0x4afd38-0x4bb71d (+ default exit), ONE function of 47,668 B.
// SKELETON: the head and the 159 case labels in retail SOURCE (address) order; every case body is an include file fearCC/NNN_name.inc
// (NNN = source order of recon/notes/fearplug_cases_2026-12-03.csv). Stubs are `break;`. How to score a case: fearCC/README.txt.
// Names of the commands: the addCommand(id, "name") calls of ESBasePlugin::init (fearPlugin.cpp, 1.000 ids). Head from retail 0x4afd38.
// NOT a swap candidate until every case is written (frame size, registers and literal order are function-wide).
#include "fearPlugin_p.h"
#include "staticShape_p.h"   // cc_int: the real StaticShape (typeid 0x447380); must come right after fearPlugin_p.h (cc04/05/06/07 asked)
#include <string.h>
#include "simBase.h"
#include "simGame.h"
#include "PlayerManager.h"
#include <typeinfo.h>
#include "playDelegate_p.h"   // cc01: PlayDelegate for the dynamic_cast typeids of cases 012/013
namespace SimGui { class MapViewDelegate : public Delegate {}; }   // cc01 STAND-IN (GUESS): mapViewDelegate_p.h cannot be included with PlayerManager_p.h (guiButton_p.h vs cdAudio_p.h getRedbookObj); only its typeid (0x4bb864) is used: header request
#include "simConsoleEvent.h"   // cc01: SimConsoleScheduler (case 003)
#include "esCSDelegate.h"      // cc01: ESCSDelegate::banKick (case 020)
#include "simdebris.h"         // cc01: the three tables of cases 027/028
#include "simExplosionTable.h"
#include "simFire.h"

#include "simGuiHudCommand.h"
#include "playerPacketStream_p.h"
#include "navigation.h"
#include "vehicle_p.h"
#include "dustManager.h"   // DustManager::clearPools 0x45c3d0 (was the stand-in flushDust, 2026-12-04)
#include "console.h"
#include "PlayerManager_p.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
// DRAFT casts/stand-ins (header requests in fearCC/README.txt): SimManager::eventQueue (+0x70) is private in simBase.h
#define EQ(m) ((SimEventQueue *)((char *)(m) + 0x70))
bool isMultiplayerFlag;     // 0x74d85c (GUESS name 0.2, as in the scout draft; byte)
bool squawkChat;            // 0x6c5b12 (GUESS name 0.2)
bool squawkAll;             // 0x6c5b11 (GUESS name 0.2, cc01: byte set by squawkEnabled(t/f), next to squawkChat)
extern void setupServerManager();  // 0x402004 (name from tables/function_names_retail.csv)
extern void clearObject3();        // 0x4022d4 (recruitDelegate_p.h: dismissLoading_4022d4, GUESS)
bool viewFlagByte;          // 0x6b7324 (byte read by cycleCamera; GUESS name 0.2)

// Retail spills the argument copies of the HudMtrCommand calls into frame temporaries ([ebp-0x94], -0x98, ...): the form of an inline
// function's parameters (GUESS: the wrappers were inline functions of the 1999 file; names 0.2)
inline void hudAddCommand(const char *name, const char *command, bool all) { SimGui::HudMtrCommand::addCommand(name, command, all); }
inline void hudRemoveCommand(const char *name, bool all) { SimGui::HudMtrCommand::removeCommand(name, all); }

// Stand-ins for retail functions outside this file (names GUESSES 0.2; evidence: the call shapes at the retail addresses; fearCC/README.txt)
extern CMDConsole *globalConsole;            // 0x6fb57c (the console object the plugin prints on without the CMDConsole argument)
extern void printHostilities(SimManager *m);                 // 0x41977c (retail table name printHostilities)
extern void missionBriefSetVolumes(SimManager *m);           // 0x5528b8
extern bool isVolumeOpen(SimManager *m, StringTableEntry e); // 0x460ed4 (eax = manager, edx = entry)
extern void *findDustManager(SimManager *m);                 // 0x45bbb8
extern void sub_406f34(SimObject *cam, SimObject *group); extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406f34 (empty in retail; simCameraOrbit.h declares it without the two register args), 0x406cc0 (simCameraOrbit.h) (cc01)
// was extern void flushDust(void *dust) (stand-in, 0x45c3d0): now DustManager::clearPools (dustManager.h), 2026-12-04
extern int sub_419414(const char *teamName, SimManager *manager); extern bool sideClear(int code, SimObject *obj, bool anyKind, float radius);   // 0x419414 (teamHost_p1.cpp), 0x4bd2a4 (esShapeInstance2.cpp) (cc01)

// cc_int (2026-12-03) stand-ins and includes collected from the batch requests (cc01-cc08); every name a GUESS 0.2-0.3
#include "actionCoordinator.h"   // FadeEvent / RecordTimeEvent (cases 053/054)
#include "gOGLSfc.h"             // OpenGL::Surface (case 050)
#include "snowfall.h"            // case 044
#include "simDamageEv.h"
#include <registry.h>            // case 159
#include "filstrm.h"
#include "tVector.h"
#include "m_dot.h"
#include "m_qsort.h"
#include "simGuiHudTimerEvent.h"
#include "soundFX.h"   // cc_s3: Sfx::SoundEvent (case 085 playSound)
#include <ddraw.h>   // cc_s3: IDirectDraw (case 152 checkDirectXVersion)
// esNavMarker_p.h cannot be included next to playerPacketStream_p.h (it declares a stand-in PlayerPacketStreamClient): the members the cases use.
class ESNavMarker : public SimMarker { public: char pad194[0x1f0 - 0x194]; const char *name; /* +0x1f0 */ char pad1f4[0x224 - 0x1f4]; bool enabled; /* +0x224 */
   void setEnabled(bool on); /* 0x488e48 */ void setNavType(unsigned char v); /* 0x488ed0 */ };
class ESNavMarkerEvent { public: static void post(SimObject *to, ESNavMarker *marker, int *managerId, bool enabled); /* 0x489610 */ };
extern const char *redbookName;      // 0x6c9a34
#include "cdInfo_p.h"
#include <alloc.h>
extern float cdAudioVolumeGetter();   // 0x4bb9c0 (stand-in name, GUESS 0.3: Redbook::desiredVolume getter, one line fld [0x6f4bc4])
extern float shieldGetFocus(ShieldState *s);   // 0x465840 ShieldState::getFocus (stand-in free function: eax = this). Still a stand-in: vehicle_p.h declares its own ShieldState without getFocus (REQUEST headers: add `float getFocus();` // 0x465840); then call veh->sub0a04.getFocus(), 2026-12-04
extern char cdTrackNames[32][32];    // 0x720900 (GUESS)
extern int _USERENTRY compareNames(const void *a, const void *b);   // 0x4aedb4 (fearPlugin_p1.cpp)
extern void collectObjects(SimObject *obj, VectorPtr<SimObject *> &list, int mode);   // 0x4bb76c (fearPlugin_p1.cpp)
struct MissionBriefObjective { char pad[0x18]; const char *status; };   // stand-in (missionBriefInfo_p.h clashes with PlayerManager_p.h)
extern Vector<MissionBriefObjective *> primaryObjectives;    // 0x74c11c
void stripBlanks(char *dst, const char *src);                // 0x4bb840
// was vehPlayAnim(SimObject *, int, char) (stand-in, 0x479640): now Vehicle::sub_479640 (vehicle_p.h), 2026-12-04
// was vehStopAnim(SimObject *, int) (stand-in, 0x479718): now Vehicle::sub_479718 (vehicle_p.h), 2026-12-04
class ObjPos : public SimObject { public: char pad[0xbc - sizeof(SimObject)]; Point2F pos; };   // stand-in, typeid 0x4075e8 class unknown
class NavHolder : public SimObject { public: char pad[0x68 - sizeof(SimObject)]; void *nav; };  // stand-in, typeid 0x41b388
void dropNavMarker(void *nav, Point2F p);   // fc_int2: by-value Point2F (retail add esp,-8 + two stores), was (float,float)          // 0x4692b0 (stand-in)
extern unsigned char sub_4194f0(unsigned char team);   // 0x4194f0 (old marker kind -> side code)
void clearHostility(BYTE team); void setHostility(BYTE a, BYTE b, char on);
// was shapePlayAnim 0x4508a4 / shapeStopAnim 0x450914 / shapeSetAnim 0x450948 (stand-ins): now StaticShape::playAnimSequence / stopAnimSequence / setAnimSequence (staticShape_p.h), 2026-12-04

inline PlayerManager *findPlayerManager(SimManager *m)
{
   return dynamic_cast<PlayerManager *>(m->findObject(0x273));
}

const char *ESBasePlugin::consoleCallback(CMDConsole *con, int id, int argc, const char *argv[])
{
   // retail 0x4afd5d: getManager(2) -> [ebp-0x10], getManager(1) -> [ebp-0x14]; the enum is FOCUSED=0, SERVER=1, CLIENT=2 (simGame.h), so
   // [ebp-0x10] is the CLIENT manager (the scout note had the two swapped; case 015 compares getManager(1) with this->manager: "focus server first")
   SimManager *clientManager = SimGame::get()->getManager(SimGame::CLIENT);   // [ebp-0x10]
   SimManager *serverManager = SimGame::get()->getManager(SimGame::SERVER);   // [ebp-0x14]
   PlayerManager *pm = findPlayerManager(manager);   // [ebp-0x18], no null test of manager
   PlayerManager *clientPM = clientManager ? findPlayerManager(clientManager) : 0;   // [ebp-0x24]
   PlayerManager *serverPM = serverManager ? findPlayerManager(serverManager) : 0;   // [ebp-0x30]
   bool flag = false;                                                                  // [ebp-0x39]
   switch (id)
   {
      // order 001: squawkChatEnabled (ids 114) retail 0x4b0119, 51 B
      case 114:
#include "code/fearCC/001_squawkChatEnabled.inc"
      // order 002: squawkEnabled (ids 113) retail 0x4b014c, 189 B
      case 113:
#include "code/fearCC/002_squawkEnabled.inc"
      // order 003: flushConsoleScheduler (ids 92) retail 0x4b0209, 211 B
      case 92:
#include "code/fearCC/003_flushConsoleScheduler.inc"
      // order 004: resetSimTimer (ids 4) retail 0x4b02dc, 49 B
      case 4:
#include "code/fearCC/004_resetSimTimer.inc"
      // order 005: GetLeader (ids 75) retail 0x4b030d, 422 B
      case 75:
#include "code/fearCC/005_GetLeader.inc"
      // order 006: isSafe (ids 74) retail 0x4b04b3, 308 B
      case 74:
#include "code/fearCC/006_isSafe.inc"
      // order 007: addSquadOrder (ids 106) retail 0x4b05e7, 78 B
      case 106:
#include "code/fearCC/007_addSquadOrder.inc"
      // order 008: removeSquadOrder (ids 107) retail 0x4b0635, 60 B
      case 107:
#include "code/fearCC/008_removeSquadOrder.inc"
      // order 009: addGeneralOrder (ids 108) retail 0x4b0671, 78 B
      case 108:
#include "code/fearCC/009_addGeneralOrder.inc"
      // order 010: removeGeneralOrder (ids 109) retail 0x4b06bf, 60 B
      case 109:
#include "code/fearCC/010_removeGeneralOrder.inc"
      // order 011: clientCursorOn (ids 115,116) retail 0x4b06fb, 153 B
      case 115:
      case 116:
#include "code/fearCC/011_clientCursorOn.inc"
      // order 012: TRForceToDebrief (ids 110) retail 0x4b0794, 384 B
      case 110:
#include "code/fearCC/012_TRForceToDebrief.inc"
      // order 013: forceToDebrief (ids 111) retail 0x4b0914, 521 B
      case 111:
#include "code/fearCC/013_forceToDebrief.inc"
      // order 014: SquadVictoryYell (ids 112) retail 0x4b0b1d, 124 B
      case 112:
#include "code/fearCC/014_SquadVictoryYell.inc"
      // order 015: serverInitScoreBoard (ids 70) retail 0x4b0b99, 89 B
      case 70:
#include "code/fearCC/015_serverInitScoreBoard.inc"
      // order 016: serverResetScores (ids 73) retail 0x4b0bf2, 89 B
      case 73:
#include "code/fearCC/016_serverResetScores.inc"
      // order 017: messageBox (ids 71) retail 0x4b0c4b, 390 B
      case 71:
#include "code/fearCC/017_messageBox.inc"
      // order 018: localMessageBox (ids 72) retail 0x4b0dd1, 61 B
      case 72:
#include "code/fearCC/018_localMessageBox.inc"
      // order 019: getConnectedClient (ids 78) retail 0x4b0e0e, 88 B
      case 78:
#include "code/fearCC/019_getConnectedClient.inc"
      // order 020: ban (ids 79) retail 0x4b0e66, 299 B
      case 79:
#include "code/fearCC/020_ban.inc"
      // order 021: record (ids 33) retail 0x4b0f91, 493 B
      case 33:
#include "code/fearCC/021_record.inc"
      // order 022: cycleCamera (ids 24) retail 0x4b117e, 84 B
      case 24:
#include "code/fearCC/022_cycleCamera.inc"
      // order 023: resetPlayerManager (ids 2) retail 0x4b11d2, 85 B
      case 2:
#include "code/fearCC/023_resetPlayerManager.inc"
      // order 024: resetGhostManager (ids 3) retail 0x4b1227, 158 B
      case 3:
#include "code/fearCC/024_resetGhostManager.inc"
      // order 025: playerList (ids 28) retail 0x4b12c5, 126 B
      case 28:
#include "code/fearCC/025_playerList.inc"
      // order 026: initializeServer (ids 0) retail 0x4b1343, 10 B
      case 0:
#include "code/fearCC/026_initializeServer.inc"
      // order 027: loadExplosionTables (ids 27) retail 0x4b134d, 162 B
      case 27:
#include "code/fearCC/027_loadExplosionTables.inc"
      // order 028: PreLoadExplosionTables (ids 137) retail 0x4b13ef, 247 B
      case 137:
#include "code/fearCC/028_PreLoadExplosionTables.inc"
      // order 029: damage (ids 18) retail 0x4b14e6, 254 B
      case 18:
#include "code/fearCC/029_damage.inc"
      // order 030: damageDetail (ids 19) retail 0x4b15e4, 254 B
      case 19:
#include "code/fearCC/030_damageDetail.inc"
      // order 031: showMem (ids 16) retail 0x4b16e2, 25 B
      case 16:
#include "code/fearCC/031_showMem.inc"
      // order 032: orbitCamera (ids 7) retail 0x4b16fb, 226 B
      case 7:
#include "code/fearCC/032_orbitCamera.inc"
      // order 033: playerFocusCamera (ids 8) retail 0x4b17dd, 4 B
      case 8:
#include "code/fearCC/033_playerFocusCamera.inc"
      // order 034: focusCamera (ids 9) retail 0x4b17e1, 691 B
      case 9:
#include "code/fearCC/034_focusCamera.inc"
      // order 035: smoothCameraPath (ids 10) retail 0x4b1a94, 159 B
      case 10:
#include "code/fearCC/035_smoothCameraPath.inc"
      // order 036: setPosition (ids 6) retail 0x4b1b33, 1516 B
      case 6:
#include "code/fearCC/036_setPosition.inc"
      // order 037: getPosition (ids 5) retail 0x4b211f, 789 B
      case 5:
#include "code/fearCC/037_getPosition.inc"
      // order 038: warpObject (ids 11) retail 0x4b2434, 451 B
      case 11:
#include "code/fearCC/038_warpObject.inc"
      // order 039: tagGetString (ids 13) retail 0x4b25f7, 166 B
      case 13:
#include "code/fearCC/039_tagGetString.inc"
      // order 040: forceFrameRender (ids 14) retail 0x4b269d, 10 B
      case 14:
#include "code/fearCC/040_forceFrameRender.inc"
      // order 041: newNavigation (ids 15) retail 0x4b26a7, 107 B
      case 15:
#include "code/fearCC/041_newNavigation.inc"
      // order 042: dropPod (ids 20) retail 0x4b2712, 826 B
      case 20:
#include "code/fearCC/042_dropPod.inc"
      // order 043: setDropPodParams (ids 21) retail 0x4b2a4c, 699 B
      case 21:
#include "code/fearCC/043_setDropPodParams.inc"
      // order 044: snow (ids 22) retail 0x4b2d07, 430 B
      case 22:
#include "code/fearCC/044_snow.inc"
      // order 045: createServer (ids 25) retail 0x4b2eb5, 444 B
      case 25:
#include "code/fearCC/045_createServer.inc"
      // order 046: CheckForDups (ids 26) retail 0x4b3071, 235 B
      case 26:
#include "code/fearCC/046_CheckForDups.inc"
      // order 047: GoToSimRes (ids 31) retail 0x4b315c, 557 B
      case 31:
#include "code/fearCC/047_GoToSimRes.inc"
      // order 048: GoToShellRes (ids 30) retail 0x4b3389, 381 B
      case 30:
#include "code/fearCC/048_GoToShellRes.inc"
      // order 049: ForceToShellRes (ids 32) retail 0x4b3506, 222 B
      case 32:
#include "code/fearCC/049_ForceToShellRes.inc"
      // order 050: GoFullWhenBoth640x480 (ids 29) retail 0x4b35e4, 229 B
      case 29:
#include "code/fearCC/050_GoFullWhenBoth640x480.inc"
      // order 051: missionEndConditionMet (ids 38) retail 0x4b36c9, 120 B
      case 38:
#include "code/fearCC/051_missionEndConditionMet.inc"
      // order 052: notifyMissionEnd (ids 37) retail 0x4b3741, 203 B
      case 37:
#include "code/fearCC/052_notifyMissionEnd.inc"
      // order 053: fadeEvent (ids 34) retail 0x4b380c, 751 B
      case 34:
#include "code/fearCC/053_fadeEvent.inc"
      // order 054: ffEvent (ids 35) retail 0x4b3afb, 1231 B
      case 35:
#include "code/fearCC/054_ffEvent.inc"
      // order 055: editWG (ids 36) retail 0x4b3fca, 497 B
      case 36:
#include "code/fearCC/055_editWG.inc"
      // order 056: toggleFPS (ids 39) retail 0x4b41bb, 43 B
      case 39:
#include "code/fearCC/056_toggleFPS.inc"
      // order 057: getKills (ids 40) retail 0x4b41e6, 371 B
      case 40:
#include "code/fearCC/057_getKills.inc"
      // order 058: getDeaths (ids 41) retail 0x4b4359, 361 B
      case 41:
#include "code/fearCC/058_getDeaths.inc"
      // order 059: getPing (ids 42) retail 0x4b44c2, 371 B
      case 42:
#include "code/fearCC/059_getPing.inc"
      // order 060: getName (ids 43) retail 0x4b4635, 363 B
      case 43:
#include "code/fearCC/060_getName.inc"
      // order 061: getMarkerName (ids 44) retail 0x4b47a0, 199 B
      case 44:
#include "code/fearCC/061_getMarkerName.inc"
      // order 062: getObjectName (ids 45) retail 0x4b4867, 105 B
      case 45:
#include "code/fearCC/062_getObjectName.inc"
      // order 063: getObjectId (ids 46) retail 0x4b48d0, 111 B
      case 46:
#include "code/fearCC/063_getObjectId.inc"
      // order 064: getSquad (ids 47) retail 0x4b493f, 363 B
      case 47:
#include "code/fearCC/064_getSquad.inc"
      // order 065: getTeam (ids 48) retail 0x4b4aaa, 575 B
      case 48:
#include "code/fearCC/065_getTeam.inc"
      // order 066: getTeamNameFromTeamId (ids 49) retail 0x4b4ce9, 88 B
      case 49:
#include "code/fearCC/066_getTeamNameFromTeamId.inc"
      // order 067: getTeamColorFromBits (ids 50) retail 0x4b4d41, 109 B
      case 50:
#include "code/fearCC/067_getTeamColorFromBits.inc"
      // order 068: getTeamBitsFromColor (ids 51) retail 0x4b4dae, 137 B
      case 51:
#include "code/fearCC/068_getTeamBitsFromColor.inc"
      // order 069: getTeamAvgPing (ids 53) retail 0x4b4e37, 409 B
      case 53:
#include "code/fearCC/069_getTeamAvgPing.inc"
      // order 070: getTeamKills (ids 54) retail 0x4b4fd0, 345 B
      case 54:
#include "code/fearCC/070_getTeamKills.inc"
      // order 071: getTeamDeaths (ids 55) retail 0x4b5129, 345 B
      case 55:
#include "code/fearCC/071_getTeamDeaths.inc"
      // order 072: getVehicleHUDName (ids 56) retail 0x4b5282, 200 B
      case 56:
#include "code/fearCC/072_getVehicleHUDName.inc"
      // order 073: getHUDName (ids 57) retail 0x4b534a, 395 B
      case 57:
#include "code/fearCC/073_getHUDName.inc"
      // order 074: isShutdown (ids 58) retail 0x4b54d5, 149 B
      case 58:
#include "code/fearCC/074_isShutdown.inc"
      // order 075: isCloaked (ids 59) retail 0x4b556a, 202 B
      case 59:
#include "code/fearCC/075_isCloaked.inc"
      // order 076: getDistance (ids 60) retail 0x4b5634, 324 B
      case 60:
#include "code/fearCC/076_getDistance.inc"
      // order 077: getGroupDistance (ids 61) retail 0x4b5778, 1550 B
      case 61:
#include "code/fearCC/077_getGroupDistance.inc"
      // order 078: setTeam (ids 52) retail 0x4b5d86, 698 B
      case 52:
#include "code/fearCC/078_setTeam.inc"
      // order 079: healObject (ids 64) retail 0x4b6040, 212 B
      case 64:
#include "code/fearCC/079_healObject.inc"
      // order 080: damageObject (ids 65) retail 0x4b6114, 214 B
      case 65:
#include "code/fearCC/080_damageObject.inc"
      // order 081: damageArea (ids 66) retail 0x4b61ea, 688 B
      case 66:
#include "code/fearCC/081_damageArea.inc"
      // order 082: reloadObject (ids 67) retail 0x4b649a, 211 B
      case 67:
#include "code/fearCC/082_reloadObject.inc"
      // order 083: randomInt (ids 62) retail 0x4b656d, 290 B
      case 62:
#include "code/fearCC/083_randomInt.inc"
      // order 084: randomfloat (ids 63) retail 0x4b668f, 275 B
      case 63:
#include "code/fearCC/084_randomfloat.inc"
      // order 085: playSound (ids 68) retail 0x4b67a2, 1505 B
      case 68:
#include "code/fearCC/085_playSound.inc"
      // order 086: playerManager::getPlayerCount (ids 80) retail 0x4b6d83, 134 B
      case 80:
#include "code/fearCC/086_playerManager__getPlayerCount.inc"
      // order 087: playerManager::getPlayer (ids 81) retail 0x4b6e09, 279 B
      case 81:
#include "code/fearCC/087_playerManager__getPlayer.inc"
      // order 088: playerManager::getPlayerNum (ids 82) retail 0x4b6f20, 283 B
      case 82:
#include "code/fearCC/088_playerManager__getPlayerNum.inc"
      // order 089: playerManager::playerNumToVehicleId (ids 84) retail 0x4b703b, 265 B
      case 84:
#include "code/fearCC/089_playerManager__playerNumToVehicleId.inc"
      // order 090: playerManager::vehicleIdToPlayerNum (ids 83) retail 0x4b7144, 336 B
      case 83:
#include "code/fearCC/090_playerManager__vehicleIdToPlayerNum.inc"
      // order 091: getConnection (ids 85) retail 0x4b7294, 259 B
      case 85:
#include "code/fearCC/091_getConnection.inc"
      // order 092: fileWrite (ids 86) retail 0x4b7397, 377 B
      case 86:
#include "code/fearCC/092_fileWrite.inc"
      // order 093: getDate (ids 87) retail 0x4b7510, 118 B
      case 87:
#include "code/fearCC/093_getDate.inc"
      // order 094: getTime (ids 88) retail 0x4b7586, 24 B
      case 88:
#include "code/fearCC/094_getTime.inc"
      // order 095: getCurrentTime (ids 89) retail 0x4b759e, 49 B
      case 89:
#include "code/fearCC/095_getCurrentTime.inc"
      // order 096: getFancyDeathMessage (ids 93) retail 0x4b75cf, 664 B
      case 93:
#include "code/fearCC/096_getFancyDeathMessage.inc"
      // order 097: showVersion (ids 94) retail 0x4b7867, 30 B
      case 94:
#include "code/fearCC/097_showVersion.inc"
      // order 098: strlen (ids 95) retail 0x4b7885, 75 B
      case 95:
#include "code/fearCC/098_strlen.inc"
      // order 099: strAlign (ids 96) retail 0x4b78d0, 360 B
      case 96:
#include "code/fearCC/099_strAlign.inc"
      // order 100: listHostilities (ids 91) retail 0x4b7a38, 16 B
      case 91:
#include "code/fearCC/100_listHostilities.inc"
      // order 101: TRMissionObjStatus (ids 97) retail 0x4b7a48, 51 B
      case 97:
#include "code/fearCC/101_TRMissionObjStatus.inc"
      // order 102: missionObjStatus (ids 98) retail 0x4b7a7b, 249 B
      case 98:
#include "code/fearCC/102_missionObjStatus.inc"
      // order 103: setHostile (ids 90) retail 0x4b7b74, 582 B
      case 90:
#include "code/fearCC/103_setHostile.inc"
      // order 104: setHudTimer (ids 100) retail 0x4b7dba, 715 B
      case 100:
#include "code/fearCC/104_setHudTimer.inc"
      // order 105: playAnimSequence (ids 101) retail 0x4b8085, 352 B
      case 101:
#include "code/fearCC/105_playAnimSequence.inc"
      // order 106: stopAnimSequence (ids 102) retail 0x4b81e5, 285 B
      case 102:
#include "code/fearCC/106_stopAnimSequence.inc"
      // order 107: setAnimSequence (ids 103) retail 0x4b8302, 223 B
      case 103:
#include "code/fearCC/107_setAnimSequence.inc"
      // order 108: isGroupDestroyed (ids 104) retail 0x4b83e1, 644 B
      case 104:
#include "code/fearCC/108_isGroupDestroyed.inc"
      // order 109: objectsWithinRadius (ids 105) retail 0x4b8665, 474 B
      case 105:
#include "code/fearCC/109_objectsWithinRadius.inc"
      // order 110: PlayerDropNavMarker (ids 77) retail 0x4b883f, 236 B
      case 77:
#include "code/fearCC/110_PlayerDropNavMarker.inc"
      // order 111: setNavMarker (ids 76) retail 0x4b892b, 774 B
      case 76:
#include "code/fearCC/111_setNavMarker.inc"
      // order 112: setHudMapViewOffset (ids 117) retail 0x4b8c31, 234 B
      case 117:
#include "code/fearCC/112_setHudMapViewOffset.inc"
      // order 113: setGameInfo (ids 118) retail 0x4b8d1b, 168 B
      case 118:
#include "code/fearCC/113_setGameInfo.inc"
      // order 114: joinServer (ids 122) retail 0x4b8dc3, 303 B
      case 122:
#include "code/fearCC/114_joinServer.inc"
      // order 115: copyVolToDisk (ids 123) retail 0x4b8ef2, 131 B
      case 123:
#include "code/fearCC/115_copyVolToDisk.inc"
      // order 116: flushVolFromDisk (ids 124) retail 0x4b8f75, 131 B
      case 124:
#include "code/fearCC/116_flushVolFromDisk.inc"
      // order 117: loadMissionSoundVolume (ids 125) retail 0x4b8ff8, 52 B
      case 125:
#include "code/fearCC/117_loadMissionSoundVolume.inc"
      // order 118: Pick (ids 119,120,121) retail 0x4b902c, 422 B
      case 119:
      case 120:
      case 121:
#include "code/fearCC/118_Pick.inc"
      // order 119: cdAudioNew (ids 126) retail 0x4b91d2, 357 B
      case 126:
#include "code/fearCC/119_cdAudioNew.inc"
      // order 120: cdAudioStop (ids 128) retail 0x4b9337, 243 B
      case 128:
#include "code/fearCC/120_cdAudioStop.inc"
      // order 121: cdAudioFadeStop (ids 129) retail 0x4b942a, 243 B
      case 129:
#include "code/fearCC/121_cdAudioFadeStop.inc"
      // order 122: cdAudioStoponEndCurTrack (ids 130) retail 0x4b951d, 243 B
      case 130:
#include "code/fearCC/122_cdAudioStoponEndCurTrack.inc"
      // order 123: cdAudioGetVolume (ids 131) retail 0x4b9610, 35 B
      case 131:
#include "code/fearCC/123_cdAudioGetVolume.inc"
      // order 124: registerCdAudioTrack (ids 132) retail 0x4b9633, 218 B
      case 132:
#include "code/fearCC/124_registerCdAudioTrack.inc"
      // order 125: cdAudioCycle (ids 127) retail 0x4b970d, 533 B
      case 127:
#include "code/fearCC/125_cdAudioCycle.inc"
      // order 126: preLoad (ids 133) retail 0x4b9922, 47 B
      case 133:
#include "code/fearCC/126_preLoad.inc"
      // order 127: PreLoadEcho (ids 138) retail 0x4b9951, 417 B
      case 138:
#include "code/fearCC/127_PreLoadEcho.inc"
      // order 128: preLoadFile (ids 134) retail 0x4b9af2, 201 B
      case 134:
#include "code/fearCC/128_preLoadFile.inc"
      // order 129: preLoadDTS (ids 136) retail 0x4b9bbb, 201 B
      case 136:
#include "code/fearCC/129_preLoadDTS.inc"
      // order 130: preLoadMaterialList (ids 135) retail 0x4b9c84, 201 B
      case 135:
#include "code/fearCC/130_preLoadMaterialList.inc"
      // order 131: roundingErrorTest (ids 139) retail 0x4b9d4d, 246 B
      case 139:
#include "code/fearCC/131_roundingErrorTest.inc"
      // order 132: FPU_showCW (ids 140) retail 0x4b9e43, 31 B
      case 140:
#include "code/fearCC/132_FPU_showCW.inc"
      // order 133: FPU_setCW (ids 141) retail 0x4b9e62, 102 B
      case 141:
#include "code/fearCC/133_FPU_setCW.inc"
      // order 134: isMultiplayer (ids 142) retail 0x4b9ec8, 30 B
      case 142:
#include "code/fearCC/134_isMultiplayer.inc"
      // order 135: setStaticShapeShortName (ids 143) retail 0x4b9ee6, 190 B
      case 143:
#include "code/fearCC/135_setStaticShapeShortName.inc"
      // order 136: setStaticShapeLongName (ids 144) retail 0x4b9fa4, 190 B
      case 144:
#include "code/fearCC/136_setStaticShapeLongName.inc"
      // order 137: purgeDebris (ids 17) retail 0x4ba062, 354 B
      case 17:
#include "code/fearCC/137_purgeDebris.inc"
      // order 138: lockUserInput (ids 145) retail 0x4ba1c4, 304 B
      case 145:
#include "code/fearCC/138_lockUserInput.inc"
      // order 139: getVehicleNavMarkerLocation (ids 146) retail 0x4ba2f4, 316 B
      case 146:
#include "code/fearCC/139_getVehicleNavMarkerLocation.inc"
      // order 140: getVehicleNavMarkerId (ids 147) retail 0x4ba430, 222 B
      case 147:
#include "code/fearCC/140_getVehicleNavMarkerId.inc"
      // order 141: getCurrentTargetID (ids 154) retail 0x4ba50e, 222 B
      case 154:
#include "code/fearCC/141_getCurrentTargetID.inc"
      // order 142: getShieldDirStr (ids 155) retail 0x4ba5ec, 212 B
      case 155:
#include "code/fearCC/142_getShieldDirStr.inc"
      // order 143: stopPlayerVehicle (ids 149) retail 0x4ba6c0, 231 B
      case 149:
#include "code/fearCC/143_stopPlayerVehicle.inc"
      // order 144: dist (ids 148) retail 0x4ba7a7, 270 B
      case 148:
#include "code/fearCC/144_dist.inc"
      // order 145: flushDustManager (ids 156) retail 0x4ba8b5, 104 B
      case 156:
#include "code/fearCC/145_flushDustManager.inc"
      // order 146: setWidescreen (ids 150) retail 0x4ba91d, 173 B
      case 150:
#include "code/fearCC/146_setWidescreen.inc"
      // order 147: setHudLabel (ids 151) retail 0x4ba9ca, 238 B
      case 151:
#include "code/fearCC/147_setHudLabel.inc"
      // order 148: heapCheck (ids 152) retail 0x4baab8, 76 B
      case 152:
#include "code/fearCC/148_heapCheck.inc"
      // order 149: resetLastHitBy (ids 153) retail 0x4bab04, 166 B
      case 153:
#include "code/fearCC/149_resetLastHitBy.inc"
      // order 150: getCDRomDrive (ids 157) retail 0x4babaa, 26 B
      case 157:
#include "code/fearCC/150_getCDRomDrive.inc"
      // order 151: checkForFile (ids 158) retail 0x4babc4, 170 B
      case 158:
#include "code/fearCC/151_checkForFile.inc"
      // order 152: checkDirectXVersion (ids 159) retail 0x4bac6e, 1108 B
      case 159:
#include "code/fearCC/152_checkDirectXVersion.inc"
      // order 153: checkDisk (ids 160) retail 0x4bb0c2, 72 B
      case 160:
#include "code/fearCC/153_checkDisk.inc"
      // order 154: getWindowTitle (ids 161) retail 0x4bb10a, 43 B
      case 161:
#include "code/fearCC/154_getWindowTitle.inc"
      // order 155: getNavMarkerStatus (ids 162) retail 0x4bb135, 189 B
      case 162:
#include "code/fearCC/155_getNavMarkerStatus.inc"
      // order 156: setHudChatDisplayType (ids 163) retail 0x4bb1f2, 259 B
      case 163:
#include "code/fearCC/156_setHudChatDisplayType.inc"
      // order 157: checkDiskFreeSpace (ids 165) retail 0x4bb2f5, 420 B
      case 165:
#include "code/fearCC/157_checkDiskFreeSpace.inc"
      // order 158: createSSMutex (ids 166) retail 0x4bb499, 47 B
      case 166:
#include "code/fearCC/158_createSSMutex.inc"
      // order 159: regOk (ids 164) retail 0x4bb4c8, 597 B
      case 164:
#include "code/fearCC/159_regOk.inc"
   }
   return "";
}
