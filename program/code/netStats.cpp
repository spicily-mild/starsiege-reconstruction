// Reconstruction (netstats run 2026-11-26): the whole main-program file, a copy of esMain.cpp (matcher esmain, 2026-11-23) kept for reference;
// the parts that go into the relink are netStats_p1..p4.cpp (generated from this text by recon/program/tools_netstats/gen_parts.py, header netStats_p.h).
// FILE BOUNDS DECIDED (netstats, 2026-11-26): retail 0x401218-0x40246c. 0x401000-0x401218 is c0w32 (startup, touches only the BSS clear);
// the file ends with its static constructor 0x4023ec / destructor 0x40245c (NULLRECT of simTed.h at 0x6b47e4, cdInfo, Main); 0x40246c on is
// the linker's communal area (type descriptors, Vector/hash instances) of the whole program, 0x403180-0x403e5c inline virtual destructors of
// this file's classes whose vtables it emits. The brief's range 0x401218-0x4031b4 (class NetStats) is therefore mostly communal.
// Why only partial: start 0x4019c4 (97.9% -S) and setupServerManager 0x402004 (99.2%) are register-only DIFF; messageLoop's literal 0x6b4936 and
// setupPrefs' first literal 0x6b4945 share a dword (two swapped parts cannot), so messageLoop stays outside the relink; the static ctor/dtor
// need the NULLRECT data at 0x6b47e4, which lies before p1's data (data-order rule).
// Reconstruction (Starsiege-only main-program file; retail 1.000 code 0x401218-0x40246c, data 0x6b47e4-0x6b49f8 plus the
// communal vtables / destructors it emits). Everything is a reconstruction; names are GUESSES unless a string or Tribes gives them.
//
// Bounds and evidence (matcher esmain, 2026-11-23):
//  - 0x401000-0x401218 is c0w32.obj (the Borland startup module; xref shows its code touching 0x71d394 only as a clear of the BSS).
//  - This file is Tribes' program/code/main.cpp (FearMain, FearGame) as Starsiege made it: Main object = ESMain (GWMain subclass, vtable
//    0x6b4bcc), EarthSiegeGame (SimGame subclass, vtable 0x6b4b3c; init() registers the plugins, endFrame() adds the auto-detail
//    controller), the CD-ROM finder 0x401218 (volume-label check against the tags 0x200e8 / 0x200e9, console.cs exec("repath.cs")).
//  - Code ends at the static constructor 0x4023ec (also constructs Main at 0x71d3ac) and its destructor 0x40245c; NetStats::~NetStats
//    0x4023c0 (defined here; its vtable 0x6b4ad4 is emitted by this file) sits just before them.
//  - 0x40246c onward is NOT this file's code: it is the run of type descriptors (RTTI table 0x40246c SimObject, 0x4024d0 SimSet ... 0x403e5c
//    SimConsolePlugin) and of the communal code (Vector<T> / hash-table / Point instances of the whole program, which the linker gathered
//    after the first object; their callers are in grdBlock, itrinstance, zedSParse ...). The brief's range 0x4023ec-0x4031b4 is the
//    linker's communal area, not source; the inline virtual destructors at 0x403180-0x403e5c belong to this file (vtables are emitted
//    here because it holds the inline constructors: quirk C49) and need only the class declarations.
//  - Data: 0x6b47e4 a 16-byte static object set to -1 by the static constructor (unreferenced elsewhere; GUESS: a rectangle/Point4I),
//    0x6b47f4 the game GUID, then the literal pool 0x6b4804-0x6b49f7; the communal vtables follow from 0x6b4a04.
// State at the end of the run (matcher esmain, 2026-11-23): 14 of 16 function groups EXACT (including the plugin registration 0x4013a0, onIdle,
// onExit, messageLoop, the prefs and the static constructor/destructor with the 16-byte header static); the whole _DATA (0x6b47e4, 532 B)
// matches retail. Two functions are not exact, so the file cannot be swapped (its literals cannot be cut on a dword: they end at 0x6b486d,
// 0x6b4936, 0x6b4945), and both are register-only apart from the spill below:
//  - ESMain::start (0x4019c4, GUESS name; the retail virtual initInstance 0x4019bc is a one-call wrapper): -S 97.9%. Retail keeps the new
//    SimWorld in a stack slot ([esp], frame 0x134) and uses ebp once as a scratch register (it saves ebp); ours keeps `world` in edi (frame 0x130).
//    `SimWorld *volatile world` gives -S 99.0% (frame and slot right, 2 insns short: no ebp, `inc edi` after the sprintf sits one place later),
//    `&world` taken 99.2%, a named `WorldType w` local makes `w` the spilled one. Not used: a volatile local is unlikely 1999 source.
//    The id stores (`set->id = 0x271`, `0x28c`) come out right through an inline helper returning `this` called inside the addObject argument.
//  - setupServerManager (0x402004, GUESS name): -S 99.6%: the Box3F copy loads through edx where retail uses eax (the 2.0f store placed after the
//    first load is reproduced by the comma expression); ForceScopeHandler's `VectorPtr<SimObject*>` member reproduces retail's `lea edi,[esi+0x4c]`.
//    Permuter run (depth 2, beam 2, max 40): no improvement.
#include <grdBlock.h>
#include <grdFile.h>
#include "simConsolePlugin.h"
#include "gfxPlugin.h"
#include "interiorPlugin.h"
#include "TerrainPlugin.h"
#include "skyPlugin.h"
#include "netPlugin.h"
#include "soundFXPlugin.h"
#include "simGuiPlugin.h"
#include "simInputPlugin.h"
#include "simTreePlugin.h"
#include "MissionPlugin.h"
#include "tedPlugin.h"
#include "shellOpenPlugin.h"
#include "simShapePlugin.h"
#include "LSPlugin.h"
#include "RedBookPlugin.h"
#include "movPlayPlugin.h"
#include "toolPlugin.h"
#include "esfPlugin.h"
#include "ircPlugin.h"
#include "simTelnetPlugin.h"
#include "simWinConsolePlugin.h"
#include "simGame.h"
#include "inputConfig.h"
#include "esMain_p.h"
#include "gwMain.h"
#include "gwDeviceManager.h"
#include "simConsoleEvent.h"
#include "simPreLoadManager.h"
#include "SimPlaceContainer.h"
#include "simVolume.h"
#include "ssTimerSet.h"
#include "actionCoordinator.h"
#include "esCSDelegate.h"
#include <stdio.h>
#include <simGuiCanvas.h>

// ---------------------------------------------------------------------------------------------------------------------------------
// Declarations the file needs that live elsewhere
// ---------------------------------------------------------------------------------------------------------------------------------
extern ESCSDelegate *clientDelegate;   // 0x6c3bd8
extern ESCSDelegate *serverDelegate;   // 0x6c3bdc
extern GWDeviceManager deviceManager;  // 0x757818

// ---------------------------------------------------------------------------------------------------------------------------------
// the plugin classes whose constructors are inline here (virtuals are defined in their own files)
// ---------------------------------------------------------------------------------------------------------------------------------
class ChatPlugin : public SimConsolePlugin
{
public:
   void init();
   const char *consoleCallback(CMDConsole*,int id,int argc,const char *argv[]);
};
class DatabasePlugin : public SimConsolePlugin
{
public:
   void init();
   const char *consoleCallback(CMDConsole*,int id,int argc,const char *argv[]);
};
class HercPlugin : public SimConsolePlugin
{
   char _pad[0x20 - 0xc];
   Resource<GFXPalette> pal;     // +0x20 (constructor stores 0; destructor unlocks it)
   char _pad2[0xa4 - 0x24];
public:
   HercPlugin() { }
   void init();
   const char *consoleCallback(CMDConsole*,int id,int argc,const char *argv[]);
};

// ---------------------------------------------------------------------------------------------------------------------------------
// data
// ---------------------------------------------------------------------------------------------------------------------------------
// (0x6b47e4: a 16-byte static object of an included header, set to -1 by this file's static constructor; nothing to write here)
// 0x6b47f4: the game GUID handed to SimGame::setGameGuid
GUID gameGuid = { 0x8a20bbe1, 0xe610, 0x11cf, { 0xb2, 0xa9, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

// grants this file the one protected store retail makes (set->id = 0x271): a derived type with an inline static, no virtuals defined
struct IdSetter : public SimObject { SimObject *setId(SimObjectId v) { id = v; return this; } };
class RouterObj : public SimSet { public: virtual void slot25(); };   // GUESS: the object of id 3 (class unknown) has a virtual at slot 25
struct CDInfo
{
   int  f0;           // 0x71d394
   int  type;         // 0x71d398: 0 none, 1 first disc tag, 2 second disc tag
   const char *path;  // 0x71d39c
   const char *tag1;  // 0x71d3a0 (SimTagDictionary 0x200e8)
   const char *tag2;  // 0x71d3a4 (0x200e9)
   bool flag;         // 0x71d3a8
   CDInfo() : f0(0), type(0), path(0) { type = 0; flag = false; f0 = 0; tag1 = 0; tag2 = 0; }
   bool findCD(SimManager *mgr);
   bool isDrive(unsigned mask);
};
CDInfo cdInfo;

class ESMain : public GWMain
{
   class EarthSiegeGame *game;     // +0xc
   HANDLE hSem;                    // +0x10
public:
   ESMain();
   ~ESMain();
   bool initApplication();
   bool initInstance();
   int  messageLoop();
   void onIdle();
   void onExit();
   bool start();
   friend class EarthSiegeGame;
};

class NetStats : public SimObject
{
public:
   ~NetStats();
};

class EarthSiegeGame : public SimGame
{
public:
   void init();
   void endFrame();
};

// ES-only detail controllers (stand-ins: their real class is in another file; the object at 0x6c4708 / 0x6c47ac / 0x6c48bc keeps the
// $pref::*Detail value at +0x10 and has the update method 0x4bd928 taking three floats; names are GUESSES 0.2)
class DetailCtl
{
public:
   char _pad[0x10];
   float value;
   char _pad2[0xa4 - 0x14];
   void update(float a, float b, float c);
};
extern DetailCtl sceneryDetailCtl;   // 0x6c4708
extern DetailCtl vehicleDetailCtl;   // 0x6c47ac
extern DetailCtl fxDetailCtl;        // 0x6c48bc
// unswapped helpers called by address (any name works): 0x55aa48 returns an object (found by id 0x2f of the client manager) whose method
// 0x55aacc runs when the window gains or loses the foreground; 0x55ac80, 0x552b34, 0x5528b8, 0x512a88, 0x521764 are shutdown helpers
class FocusObj { public: void focusChanged(); };
FocusObj *getFocusObj();
void shutdownA();
void missionBriefFlush();            // 0x552b34 (was the placeholder shutdownB; missionBrief_p1.cpp)
void missionBriefSetVolumes(SimManager *mgr);   // 0x5528b8 (was the placeholder shutdownC; missionBrief_p1.cpp)
void shutdownD();
void shutdownE();
extern bool softwareTranslucency;   // 0x715ea8
extern bool neverDrawShadows;       // 0x716e52
extern bool backturnReversed;       // 0x6c5b10
extern float detailLimit;           // 0x715eac
void setupPrefs();
extern bool syncTime;         // 0x74d85c (GUESS)
void freeGridPolyStore();      // simdebris.cpp (0x685108)


ESMain Main;

// ---------------------------------------------------------------------------------------------------------------------------------
bool CDInfo::findCD(SimManager *mgr)
{
   char drive[4] = "C:\\";
   unsigned mask = GetLogicalDrives();
   cdInfo.type = 0;
   cdInfo.path = "";
   mask >>= 2;
   if (!cdInfo.tag1)
   {
      cdInfo.tag1 = SimTagDictionary::getString(mgr, 0x200e8);
      cdInfo.tag2 = SimTagDictionary::getString(mgr, 0x200e9);
   }
   while (mask)
   {
      if ((mask & 1) && GetDriveType(drive) == DRIVE_CDROM)
      {
         char label[64];
         label[0] = 0;
         SetErrorMode(SEM_FAILCRITICALERRORS);
         GetVolumeInformation(drive, label, 63, 0, 0, 0, 0, 0);
         if (!stricmp(label, cdInfo.tag1))
         {
            Console->setVariable("$CDROM_drive", drive);
            cdInfo.path = Console->getVariable("$CDROM_drive");
            cdInfo.type = 1;
            break;
         }
         if (!stricmp(label, cdInfo.tag2))
         {
            Console->setVariable("$CDROM_drive", drive);
            cdInfo.path = Console->getVariable("$CDROM_drive");
            cdInfo.type = 2;
            break;
         }
      }
      drive[0]++;
      mask >>= 1;
   }
   Console->evaluate("exec(\"repath.cs\");", true);
   return mask != 0;
}

bool CDInfo::isDrive(unsigned mask)
{
   char letter = '@';
   while (mask)
   {
      mask >>= 1;
      letter++;
   }
   return cdInfo.path && letter == *cdInfo.path;
}

float autoDetail = 0;         // 0x6b4808 ($pref::autoDetail)
float avgFrameTime = 0;       // 0x6b480c
double stepLimit = 0.1;       // 0x6b4810 (GUISimPauseCtrl also writes it)
bool lastForeground = true;   // 0x6b4818

// ---------------------------------------------------------------------------------------------------------------------------------
void EarthSiegeGame::init()
{
   SimGame::init();
   registerPlugin(new GFXPlugin);
   registerPlugin(new TerrainPlugin);
   registerPlugin(new InteriorPlugin);
   registerPlugin(new SkyPlugin);
   registerPlugin(new NetPlugin);
   registerPlugin(new SoundFXPlugin);
   registerPlugin(new RedbookPlugin);
   registerPlugin(new MovPlayPlugin);
   registerPlugin(new SimInputPlugin);
   registerPlugin(new SimGui::Plugin);
   registerPlugin(new ToolPlugin);
   registerPlugin(new SimTreePlugin);
   registerPlugin(new MissionPlugin);
   registerPlugin(new HercPlugin);
   registerPlugin(new ShellOpenPlugin);
   registerPlugin(new LSPlugin);
   registerPlugin(new TedPlugin);
   registerPlugin(new SimWinConsolePlugin);
   registerPlugin(new SimTelnetPlugin);
   registerPlugin(new SimShapePlugin);
   registerPlugin(new DatPlugin);
   registerPlugin(new DatabasePlugin);
   registerPlugin(new InputConfig::Plugin);
   registerPlugin(new IRCPlugin);
   registerPlugin(new ESFPlugin);
   registerPlugin(new ESBasePlugin);
   registerPlugin(new ChatPlugin);
   registerPlugin(new DynamicDataPlugin);
}

void EarthSiegeGame::endFrame()
{
   SimTime curTime = manager->getCurrentTime();
   avgFrameTime = (timer.getElapsed() - absFrameStart) * 0.9f + 0.1f * avgFrameTime;
   float k;
   if (avgFrameTime > 0.08167f)
      k = -1.0f;
   else if (avgFrameTime < 0.05167f)
      k = 1.0f;
   else
      k = 1.0f - ((avgFrameTime - 0.06667f) + 0.015f) / 0.015f;
   sceneryDetailCtl.update(curTime, k, autoDetail);
   vehicleDetailCtl.update(curTime, k, autoDetail);
   fxDetailCtl.update(curTime, k, autoDetail);
   SimGame::endFrame();
}

ESMain::ESMain()
{
   game = 0;
   nonfocusTimeout = 32;
}

ESMain::~ESMain()
{
}

// 0x401968: unhandled-exception filter installed by initApplication (unloads Glide and the two CS delegates)
static long __stdcall unhandledFilter(struct _EXCEPTION_POINTERS *)
{
   deviceManager.unloadGlide();
   if (serverDelegate)
      serverDelegate->~ESCSDelegate();
   if (clientDelegate)
      clientDelegate->~ESCSDelegate();
   return 1;
}

bool ESMain::initApplication()
{
   SetUnhandledExceptionFilter(unhandledFilter);
   return true;
}

bool ESMain::initInstance()
{
   return start();
}

bool ESMain::start()
{
   hSem = CreateSemaphore(0, 0, 100, "STARSIEGE_LOCK");
   game = new EarthSiegeGame;
   game->init();
   game->setGameGuid(gameGuid);
   game->setDefaultSearchPath("Scripts;.");
   game->setFloatVariable("TimeScale", 1.0f);
   if (ResourceManager::sm_pManager)
      ResourceManager::sm_pManager->setWriteablePath(".;temp;keymaps;vehicles;recordings;multiplayer;savedGames;training;campaign\\human;campaign\\cybrid (advanced)");
   SimWorld *world = new SimWorld;
   SimManager *mgr = world->getManager();
   SimSet *tmp = dynamic_cast<SimSet *>(mgr->findObject(SimTimerSetId));
   if (tmp)
   {
      mgr->unregisterObject(tmp);
      delete tmp;
   }
   SSTimerSet *timers = new SSTimerSet((SimObjectId)SimTimerSetId, 0.03333333f);
   timers->setFullMasks(0x40480300, 0x22000000);
   timers->setDoubleMasks(0, 0);
   mgr->addObject(timers);
   mgr->addObject(new ActionCoordinator);
   SimObject *set = new SimSet(false);
   mgr->addObject(((IdSetter *)set)->setId(0x271));
   set = new SimSet(false);
   mgr->addObject(set);
   mgr->assignName(set, "squad");
   mgr->addObject(new Database);
   mgr->addObject(new SimConsoleScheduler);
   mgr->addObject(new NetStats);
   set = new SimObject;
   mgr->addObject(((IdSetter *)set)->setId(0x28c));
   Box3F box(Point3F(-1e10f, -1e10f, -1e10f), (detailLimit = 2.0f, Point3F(1e10f, 1e10f, 1e10f)));
   mgr->addObject(new SimPlaceContainer(box, 0x21000000, false));
   mgr->addObject(new SimPlaceContainer(box, 0x40400100, false));
   game->setWorld(SimGame::CLIENT, world);
   game->focus(SimGame::CLIENT);
   setupPrefs();
   SimVolume *vol = new SimVolume;
   mgr->addObject(vol);
   vol->open("Scripts.vol");
   char varName[256];
   int argc = 0;
   Vector<const char *>::iterator i;
   for (i = GWMain::processedCmdLine.begin(); i != GWMain::processedCmdLine.end(); i++)
   {
      sprintf(varName, "$cargv%d", argc + 1);
      argc++;
      game->setVariable(varName, *i);
   }
   game->setIntVariable("$cargc", argc + 1);
   Console->evaluate("exec(\"console.cs\");", true);
   return true;
}

void ESMain::onIdle()
{
   double before = game->getTime();
   game->startFrame();
   double now = game->getTime();
   bool jump = syncTime && before + stepLimit < now;
   if (jump)
   {
      now = before + stepLimit;
      game->forceSetTime(now, true);
   }
   game->advanceToTime(now);
   game->render();
   game->endFrame();
}

void ESMain::onExit()
{
   shutdownA();
   missionBriefFlush();
   missionBriefSetVolumes(SimGame::get()->getManager(SimGame::CLIENT));
   shutdownD();
   shutdownE();
   delete game;
   game = 0;
   freeGridPolyStore();
   CloseHandle(hSem);
}

int ESMain::messageLoop()
{
   while (processMessage())
   {
      if (Console->getBoolVariable("$CmdLineServer", false))
         MsgWaitForMultipleObjects(0, 0, 0, nonfocusTimeout, QS_ALLINPUT);
      else
      {
         HWND hWnd = GetForegroundWindow();
         if (hWnd)
         {
            DWORD pid;
            GetWindowThreadProcessId(hWnd, &pid);
            foreground = (pid == processId);
            if (foreground != lastForeground)
            {
               lastForeground = foreground;
               FocusObj *f = getFocusObj();
               if (f)
                  f->focusChanged();
            }
            if (!foreground)
               MsgWaitForMultipleObjects(0, 0, 0, nonfocusTimeout, QS_ALLINPUT);
         }
      }
      onIdle();
   }
   onExit();
   return exitCode;
}

// 0x402004 (never called by name; GUESS: builds the server manager's default objects the way start() does for the client's)
class ForceScopeHandler : public SimObject
{
   VectorPtr<SimObject *> list;      // +0x4c
public:
   ForceScopeHandler() { id = 0x289; }
};
void setupServerManager()
{
   SimManager *mgr = SimGame::get()->getManager(SimGame::SERVER);
   SimTagDictionary *dict = new SimTagDictionary;
   SimSet *tmp = dynamic_cast<SimSet *>(mgr->findObject(SimTimerSetId));
   if (tmp)
   {
      mgr->unregisterObject(tmp);
      delete tmp;
   }
   SSTimerSet *timers = new SSTimerSet((SimObjectId)SimTimerSetId, 0.03333333f);
   timers->setFullMasks(0x40080000, 0);
   timers->setDoubleMasks(0x400300, 0x22000000);
   mgr->addObject(timers);
   mgr->addObject(dict);
   mgr->addObject(new Database);
   mgr->addObject(new SimConsoleScheduler);
   mgr->addObject(new ForceScopeHandler);
   mgr->addObject(new SimPreLoadManager);
   Box3F box(Point3F(-1e10f, -1e10f, -1e10f), (detailLimit = 2.0f, Point3F(1e10f, 1e10f, 1e10f)));
   mgr->addObject(new SimPlaceContainer(box, 0x21000000, false));
   mgr->addObject(new SimPlaceContainer(box, 0x40400100, false));
}

// 0x4022d4
void clearObject3()
{
   SimManager *mgr = SimGame::get()->getManager(SimGame::CLIENT);
   if (mgr)
   {
      RouterObj *obj = static_cast<RouterObj *>(mgr->findObject(3));
      if (obj)
         obj->slot25();
   }
}

// 0x4022fc
void setupPrefs()
{
   Console->addVariable(0, "$pref::softwareTranslucency", CMDConsole::Bool, &softwareTranslucency);
   Console->addVariable(0, "$pref::neverDrawShadows", CMDConsole::Bool, &neverDrawShadows);
   Console->addVariable(0, "$pref::sceneryDetail", CMDConsole::Unit, &sceneryDetailCtl.value);
   Console->addVariable(0, "$pref::vehicleDetail", CMDConsole::Unit, &vehicleDetailCtl.value);
   Console->addVariable(0, "$pref::fxDetail", CMDConsole::Unit, &fxDetailCtl.value);
   Console->addVariable(0, "$pref::autoDetail", CMDConsole::Unit, &autoDetail);
   Console->addVariable(0, "$pref::backturnReversed", CMDConsole::Bool, &backturnReversed);
   Console->addVariable(0, "$pref::canvasCursorTrapped", CMDConsole::Bool, &SimGui::Canvas::canvasCursorTrapped);
}

NetStats::~NetStats()
{
}
