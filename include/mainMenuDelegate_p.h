// Reconstruction (retail 1.000), Starsiege-only: private header of mainMenuDelegate*.cpp (nothing else includes it). Names are GUESSES.
// SimGui::MainMenuDelegate: RTTI 116 B = 0x74, base SimGui::Delegate@0 (0x58), vtable 0x6e19e0 (33 slots; the constructor, getClass 0x52ce20 and
// the destructor 0x52e4c0 are out of line in other files). Members (retail member accesses of 0x53a82c-0x53b1a8):
//   +0x58 Canvas *canvas (findObject("simCanvas") - 0x150, null kept), +0x5c bool (set by onAdd / onNewContentControl: "menu shown"),
//   +0x60 float lastTime (manager time of the last input), +0x64/+0x68 ints (cursor position when last polled), +0x6c float timeOut
//   ($pref::RecPlayTimeOut), +0x70 int recordings (count of recordings/*.rec).
// Slot 32 (0x53a82c) is the Responder::onMessage override (as OptionsDelegate / RecPlayerDelegate).
#ifndef _MAINMENUDELEGATE_P_H_
#define _MAINMENUDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiSimpleText.h"
#include "simTagDictionary.h"
#include "gwCanvas.h"
#include "simEv.h"
#include "bitset.h"
#include "redbook.h"
#include "simGame.h"
#include "simGuiConsolePlugin.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <windows.h>

// other files' functions (retail addresses; names GUESSES 0.2-0.3, as optionsDelegate_p.h / waitRoomDelegate_p.h)
extern void startShellMusic();          // 0x55ac00
extern void stopShellMusic();           // 0x55ac80
extern void setMusicList(const char *list);   // 0x460e10 (GUESS 0.3)
namespace SimGui { void hudSetMode(bool a, bool b); }   // 0x509350 (hudManager_p3.cpp, swapped; was setMenuMode (stand-in), 2026-12-04)

// GWCanvas' fullscreenDevice (+0x13c) and Canvas' cursorON (+0x1a8) / cursorPt (+0x1fc) are read through their own inline accessors
// (gwCanvas.h getFullScreenDevice, simGuiCanvas.h isCursorON / getCursorPos; offsets checked with class_layout.py 2026-11-28); the stand-ins
// GWCanvasView_g and CanvasView_g are gone.
extern Redbook *getRedbookObj();        // 0x55aa48 (SimGame::get()->getManager(2): the CD audio object; the name cdAudio.cpp defines, swapped; was getRedbook (stand-in), 2026-12-04)
extern float gCDVolumeBias;             // 0x6f4bc4 (float, value 0 in the exe at load; GUESS 0.1)
// 0x5a4b20 is Redbook::close() (redbook.cpp, swapped): call it on getRedbookObj(); was extern void stopRedbook() (stand-in), 2026-12-04
extern bool gConsoleHooked;             // 0x75796c (GUESS 0.1: tested before the console plugin)

// (gMenuMode 0x71d394, gMenuMask 0x71d398, gMenuBusy 0x71d3a8 were unused stand-ins: they are cdInfo.f0, .type and .flag, cdInfo_p.h)

namespace SimGui
{
class MainMenuDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58
   bool shown;                             // +0x5c
   float lastTime;                         // +0x60
   Point2I mouse;                          // +0x64 (cursor position when last polled)
   float timeOut;                          // +0x6c
   int recordings;                         // +0x70

   bool onAdd();                                                // slot 13, 0x53aac8
   void preRender();                                            // slot 23, 0x53abc8
   void onNewContentControl(Control *oldGui, Control *newGui);  // slot 29, 0x53ad88
   DWORD onMessage(SimObject *sender, DWORD msg);               // slot 32, 0x53a82c
   bool processEvent(const SimEvent *event);                    // slot 8, 0x53b188 (twin MainMenuDelegate_g_53b188)

   void selectTab(int tag);                // 0x53aa24
   void loadInputConfig();                 // 0x53afb4
   bool onSimMessageEvent(const SimMessageEvent *event);   // 0x53b13c
   bool onSimTimeEvent();                  // 0x53b154 (type 0x400 = SimTimeEventType)
   bool beginLaunch(BitSet32 mode);    // 0x53b1a8
};
};

#endif
