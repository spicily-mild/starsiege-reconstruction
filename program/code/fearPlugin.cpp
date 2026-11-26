// Reconstruction (partial file of FearPlugin.cpp, the Tribes program/code/FearPlugin.cpp as Starsiege made it; retail 1.000
// 0x4aed78-0x4bbed8). Class ESBasePlugin (RTTI), a SimConsolePlugin: the game's console commands. Names GUESSES (0.5) unless a string gives them.
//
// Bounds and evidence (fearplug run, 2026-11-26):
//  - 0x4aec2c (332 B: getElapsed, initPersistFields, reset, ~AbstractTaggedClass) is the static constructor/destructor pair of the DropPod
//    file (TaggedClass<DropPod> / <DropPodParamEvent> block before it) and ends at 0x4aed78: that is the previous file's end.
//    The first function here is the ESBasePlugin constructor 0x4aed78 (the vtable 0x6ccaec user; the only one).
//  - The code ends after consoleCallback (0x4afd38, 47,668 B) with its helper functions 0x4bb76c (a recursive container collector) and
//    0x4bb840 (strips blanks from a string), and the inline members and RTTI blocks the file emits (destructors 0x4bbdd8, ~Image 0x4bbe00,
//    ~Database 0x4bbe1c, type descriptors 0x4bbaf0-0x4bbdd8); 0x4bbed8 starts esShapeInstance_p1 (swapped) and its data begins at 0x6ccb04,
//    exactly where this file's vtable (0x6ccaec, 6 slots) ends. So the file is 0x4aed78-0x4bbed8, data 0x6c9a1c-0x6ccb04.
//  - _DATA order: the file's initialised statics (0x6c9a1c "suspended" flag, the frame-rate counters, the "redbook" device pointer,
//    the 12-float table of consoleCallback), then the literals (".dtb .dtf .sae" from the header chain at 0x6c9a74, then init's strings
//    from 0x6c9a83), the vtable last.
//  - Retail constructs the 32-entry table at 0x720900 (32 B stride, first byte cleared by init): BSS of this file.
#include "fearPlugin_p.h"
#include <grdBlock.h>
#include <grdFile.h>
#include <simAction.h>
#include "simBase.h"
#include "playerPacketStream_p.h"
#include <string.h>
#include <windows.h>
#include "tVector.h"

char nameTable[32][0x20];          // 0x720900 (BSS; GUESS name 0.2)

bool hercSimpleMode = false;       // 0x6c9a1c
DWORD fpsStartTime = 0;     // 0x6c9a20
bool fpsStarted = false;    // 0x6c9a24 (incremented, not set: the compiler emitted inc byte ptr)
int fpsFrames = 0;          // 0x6c9a28
int fpsEmitted = 0;         // 0x6c9a2c
int fpsRendered = 0;        // 0x6c9a30

ESBasePlugin::ESBasePlugin()
{
   rand.setSeed(GetTickCount());
   postProduction = false;
}

// 0x4aedb4: the qsort comparator of consoleCallback (twin job02, name a guess 0.3)
int _USERENTRY compareNames(const void *a, const void *b)
{
   return stricmp(*(const char **)a, *(const char **)b);
}

void ESBasePlugin::init()
{
   console->printf("ESBasePlugin");
   console->addCommand(0, "initializeServer", this);
   console->addCommand(2, "resetPlayerManager", this);
   console->addCommand(3, "resetGhostManager", this);
   console->addCommand(4, "resetSimTimer", this);
   console->addCommand(6, "setPosition", this);
   console->addCommand(5, "getPosition", this);
   console->addCommand(7, "orbitCamera", this);
   console->addCommand(10, "smoothCameraPath", this);
   console->addCommand(11, "warpObject", this);
   console->addCommand(13, "tagGetString", this);
   console->addCommand(14, "forceFrameRender", this);
   console->addCommand(15, "newNavigation", this);
   console->addCommand(16, "showMem", this);
   console->addCommand(17, "purgeDebris", this);
   console->addCommand(18, "damage", this);
   console->addCommand(19, "damageDetail", this);
   console->addCommand(20, "dropPod", this);
   console->addCommand(21, "setDropPodParams", this);
   console->addCommand(22, "snow", this);
   console->addCommand(24, "cycleCamera", this);
   console->addCommand(25, "createServer", this);
   console->addCommand(26, "CheckForDups", this);
   console->addCommand(27, "loadExplosionTables", this);
   console->addCommand(28, "players", this, 1);
   console->addCommand(28, "playerList", this, 1);
   console->addCommand(30, "GoToShellRes", this);
   console->addCommand(32, "ForceToShellRes", this);
   console->addCommand(31, "GoToSimRes", this);
   console->addCommand(29, "GoFullWhenBoth640x480", this);
   console->addCommand(78, "getConnectedClient", this);
   console->addCommand(79, "ban", this);
   console->addCommand(33, "record", this);
   console->addCommand(35, "ffEvent", this);
   console->addCommand(36, "editWG", this);
   console->addCommand(38, "missionEndConditionMet", this);
   console->addCommand(37, "notifyMissionEnd", this);
   console->addCommand(8, "playerFocusCamera", this);
   console->addCommand(9, "focusCamera", this);
   console->addCommand(39, "toggleFPS", this);
   console->addCommand(40, "getKills", this);
   console->addCommand(41, "getDeaths", this);
   console->addCommand(42, "getPing", this);
   console->addCommand(43, "getName", this);
   console->addCommand(44, "getMarkerName", this);
   console->addCommand(45, "getObjectName", this);
   console->addCommand(46, "getObjectId", this);
   console->addCommand(47, "getSquad", this);
   console->addCommand(48, "getTeam", this);
   console->addCommand(49, "getTeamNameFromTeamId", this);
   console->addCommand(50, "getTeamColorFromBits", this);
   console->addCommand(51, "getTeamBitsFromColor", this);
   console->addCommand(52, "setTeam", this);
   console->addCommand(53, "getTeamAvgPing", this);
   console->addCommand(54, "getTeamKills", this);
   console->addCommand(55, "getTeamDeaths", this);
   console->addCommand(56, "getVehicleHUDName", this);
   console->addCommand(57, "getHUDName", this);
   console->addCommand(58, "isShutdown", this);
   console->addCommand(59, "isCloaked", this);
   console->addCommand(61, "getGroupDistance", this);
   console->addCommand(60, "getDistance", this);
   console->addCommand(62, "randomInt", this);
   console->addCommand(63, "randomfloat", this);
   console->addCommand(64, "healObject", this);
   console->addCommand(65, "damageObject", this);
   console->addCommand(66, "damageArea", this);
   console->addCommand(67, "reloadObject", this);
   console->addCommand(68, "playSound", this);
   console->addCommand(69, "playVoice", this);
   console->addCommand(70, "serverInitScoreBoard", this);
   console->addCommand(73, "serverResetScores", this);
   console->addCommand(71, "messageBox", this);
   console->addCommand(72, "localMessageBox", this);
   console->addCommand(34, "fadeEvent", this);
   console->addCommand(74, "isSafe", this);
   console->addCommand(75, "GetLeader", this);
   console->addCommand(80, "playerManager::getPlayerCount", this);
   console->addCommand(81, "playerManager::getPlayer", this);
   console->addCommand(82, "playerManager::getPlayerNum", this);
   console->addCommand(83, "playerManager::vehicleIdToPlayerNum", this);
   console->addCommand(84, "playerManager::playerNumToVehicleId", this);
   console->addCommand(85, "getConnection", this);
   console->addCommand(86, "fileWrite", this);
   console->addCommand(87, "getDate", this);
   console->addCommand(88, "getTime", this);
   console->addCommand(89, "getCurrentTime", this);
   console->addCommand(93, "getFancyDeathMessage", this);
   console->addCommand(95, "strlen", this);
   console->addCommand(96, "strAlign", this);
   console->addCommand(94, "showVersion", this);
   console->addCommand(90, "setHostile", this);
   console->addCommand(91, "listHostilities", this);
   console->addCommand(97, "TRMissionObjStatus", this);
   console->addCommand(98, "missionObjStatus", this);
   console->addCommand(99, "loadSinglePlayMission", this);
   console->addCommand(100, "setHudTimer", this);
   console->addCommand(101, "playAnimSequence", this);
   console->addCommand(102, "stopAnimSequence", this);
   console->addCommand(103, "setAnimSequence", this);
   console->addCommand(76, "setNavMarker", this);
   console->addCommand(77, "PlayerDropNavMarker", this);
   console->addCommand(104, "isGroupDestroyed", this);
   console->addCommand(105, "objectsWithinRadius", this);
   console->addCommand(106, "addSquadOrder", this);
   console->addCommand(107, "removeSquadOrder", this);
   console->addCommand(108, "addGeneralOrder", this);
   console->addCommand(109, "removeGeneralOrder", this);
   console->addCommand(110, "TRForceToDebrief", this);
   console->addCommand(111, "forceToDebrief", this);
   console->addCommand(112, "SquadVictoryYell", this);
   console->addCommand(113, "squawkEnabled", this);
   console->addCommand(114, "squawkChatEnabled", this);
   console->addCommand(115, "clientCursorOn", this);
   console->addCommand(116, "clientCursorOff", this);
   console->addCommand(117, "setHudMapViewOffset", this);
   console->addCommand(118, "setGameInfo", this);
   console->addCommand(122, "joinServer", this);
   console->addCommand(123, "copyVolToDisk", this);
   console->addCommand(124, "flushVolFromDisk", this);
   console->addCommand(125, "loadMissionSoundVolume", this);
   console->addCommand(119, "Pick", this);
   console->addCommand(120, "PickVehicle", this);
   console->addCommand(121, "PickStaticShape", this);
   console->addCommand(126, "cdAudioNew", this);
   console->addCommand(127, "cdAudioCycle", this);
   console->addCommand(128, "cdAudioStop", this);
   console->addCommand(129, "cdAudioFadeStop", this);
   console->addCommand(130, "cdAudioStoponEndCurTrack", this);
   console->addCommand(131, "cdAudioGetVolume", this);
   console->addCommand(132, "registerCdAudioTrack", this);
   console->addCommand(133, "preLoad", this);
   console->addCommand(134, "preLoadFile", this);
   console->addCommand(136, "preLoadDTS", this);
   console->addCommand(135, "preLoadMaterialList", this);
   console->addCommand(137, "PreLoadExplosionTables", this);
   console->addCommand(138, "PreLoadEcho", this);
   console->addCommand(139, "roundingErrorTest", this);
   console->addCommand(140, "FPU_showCW", this);
   console->addCommand(141, "FPU_setCW", this);
   console->addCommand(142, "isMultiplayer", this);
   console->addCommand(143, "setStaticShapeShortName", this);
   console->addCommand(144, "setStaticShapeLongName", this);
   console->addCommand(145, "lockUserInput", this);
   console->addCommand(146, "getVehicleNavMarkerLocation", this);
   console->addCommand(147, "getVehicleNavMarkerId", this);
   console->addCommand(148, "dist", this);
   console->addCommand(150, "setWidescreen", this);
   console->addCommand(151, "setHudLabel", this);
   console->addCommand(152, "heapCheck", this);
   console->addCommand(153, "resetLastHitBy", this);
   console->addCommand(154, "getCurrentTargetID", this);
   console->addCommand(155, "getShieldDirStr", this);
   console->addCommand(149, "stopPlayerVehicle", this);
   console->addCommand(156, "flushDustManager", this);
   console->addCommand(157, "getCDRomDrive", this);
   console->addCommand(158, "checkForFile", this);
   console->addCommand(159, "checkDirectXVersion", this);
   console->addCommand(160, "checkDisk", this);
   console->addCommand(161, "getWindowTitle", this);
   console->addCommand(92, "flushConsoleScheduler", this);
   console->addCommand(162, "getNavMarkerStatus", this);
   console->addCommand(164, "regOk", this);
   console->addCommand(163, "setHudChatDisplayType", this);
   console->addCommand(166, "createSSMutex", this);
   console->addCommand(165, "checkDiskFreeSpace", this);
   console->addVariable(0, "suspended", CMDConsole::Bool, &hercSimpleMode);
   console->addVariable(0, "ESBasePlugin::postProduction", CMDConsole::Bool, &postProduction);
   initFlag = false;
   for (int i = 0; i < 32; i++)
      nameTable[i][0] = 0;
}

void ESBasePlugin::startFrame()
{
   if (postProduction)
   {
      PlayerPacketStreamClient *ppsc = (PlayerPacketStreamClient *)manager->findObject(0x27c);
      if (ppsc)
         Console->printf("%7.2f   scale = %5.2f", manager->getCurrentTime() - ppsc->recordStart,
                         Console->getFloatVariable("SimGame::TimeScale", -999.0f));
   }
}

void ESBasePlugin::endFrame()
{
   if (Console->getBoolVariable("ConsoleWorld::DisplayFPS", false))
   {
      if (!fpsStarted)
      {
         fpsStartTime = GetTickCount();
         fpsStarted++;
      }
      DWORD now = GetTickCount();
      DWORD elapsed = now - fpsStartTime;
      fpsFrames++;
      fpsEmitted += Console->getIntVariable("GFXMetrics::EmittedPolys", 0);
      fpsRendered += Console->getIntVariable("GFXMetrics::RenderedPolys", 0);
      if (elapsed > 2000 && fpsFrames > 0)
      {
         float secs = 0.001L * elapsed;
         float fps = fpsFrames / secs;
         Console->printf("%1.2f sec. sample, avg fps: %3.2f, avg emitted: %d, avg rendered: %d", secs, fps,
                         fpsEmitted / fpsFrames, fpsRendered / fpsFrames);
         fpsFrames = fpsEmitted = fpsRendered = 0;
         fpsStartTime = now;
      }
   }
}

// The collected objects are tested by their type mask (SimObject::type, +0x48: bit 9 = 0x200, bit 12 = 0x1000; names of the bits are not
// in recon/include: the Tribes simObjectTypes header is missing) and, for the second kind, a flag byte at +0x1fc of the derived class
// (bit 1; GUESS 0.2: a "hidden" or "not selectable" flag of the shape classes). Mode 0 collects both kinds, 1 the first, 2 the second.
class TypedObject : public SimObject
{
  public:
   char pad[0x1fc - 0x4c];
   unsigned char shapeFlags;      // +0x1fc
   const BitSet32 &getType() const { return type; }
   bool notHidden() const { return (shapeFlags & 2) == 0; }
};

// 0x4bb76c (GUESS name 0.3): recursive collector over groups/sets. NOT EXACT (-s 66%): retail keeps the two type-mask loads in stack temporaries
// ([esp], [esp+4]: `lea eax,[esi+0x48]; mov edx,[eax]; test dh,2; mov [esp],edx`); every spelling tried (named locals, assignment inside the
// condition, BitSet32 copies, mask()) lets the compiler drop the dead stores or emits another sequence. Stop rule.
void collectObjects(SimObject *obj, VectorPtr<SimObject *> &list, int mode)
{
   SimSet *set = dynamic_cast<SimSet *>(obj);
   if (set)
   {
      for (int i = 0; i < set->size(); i++)
         collectObjects((*set)[i], list, mode);
   }
   else
   {
      TypedObject *t = (TypedObject *)obj;
      unsigned int a, b;
      if (((a = t->getType().mask()) & 0x200) && (mode == 0 || mode == 1))
         list.push_back(obj);
      else if (((b = t->getType().mask()) & 0x1000) && t->notHidden() && (mode == 0 || mode == 2))
         list.push_back(obj);
   }
}


// 0x4bb840 (GUESS name 0.3): copies src to dst without the blanks
void stripBlanks(char *dst, const char *src)
{
   int n = 0;
   char *p = dst;
   for (; *src; src++)
   {
      if (*src != ' ')
      {
         *p = *src;
         n++;
         p++;
      }
   }
   dst[n] = 0;
}
