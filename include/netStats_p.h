// Reconstruction (private header of recon/program/code/netStats_p*.cpp = the parts of the main-program file, retail 1.000 0x401218-0x40246c; built from esMain.cpp of matcher esmain, 2026-11-23, by recon/program/tools_netstats/gen_parts.py). Nothing else includes it.
#ifndef _NETSTATS_P_H_
#define _NETSTATS_P_H_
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
#ifdef NS_REAL_TED
#include "tedPlugin.h"
#else
// WORKAROUND (recorded in the report): only the part holding the static constructor may include tedPlugin.h (simTed.h defines the static NULLRECT whose 4 stores retail has once, at 0x4023ec). Stand-in: size 0x2c from the push before the out-of-line ctor call at 0x401646.
class TedPlugin : public SimConsolePlugin { char _pad[0x2c - 0xc]; public: TedPlugin(); };
#endif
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
extern GUID gameGuid; // defined in netStats_p1.cpp
#if 0
GUID gameGuid = { 0x8a20bbe1, 0xe610, 0x11cf, { 0xb2, 0xa9, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
#endif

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
extern CDInfo cdInfo;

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
// 0x715ea8 is SimExplosion::SoftwareTranslucency (static member, simExplosion.cpp; Tribes simExplosion.h:113)
extern bool gNeverDrawShadows;      // 0x716e52 (simPlanet.cpp, guessed name)
extern bool backturnReversed;       // 0x6c5b10
extern float detailLimit;           // 0x715eac
void setupPrefs();
// STAND-IN, kept for unswapped drafts only: the object is gSaveGame.flag16f0 (0x74c16c+0x16f0), SaveGame.h; swapped files use that (2026-11-27, job B).
extern bool syncTime;         // 0x74d85c (GUESS)
void freeGridPolyStore();      // simdebris.cpp (0x685108)


extern ESMain Main;
extern float autoDetail;
extern float avgFrameTime;
extern double stepLimit;
extern bool lastForeground;

#endif
