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
extern void setMenuMode(bool a, bool b);      // 0x509350 (GUESS 0.2)

// the retail code reads GWCanvas' device members directly (+0x13c fullscreen, +0x140 windowed, +0x144 current), see optionsDelegate_p.h
struct GWCanvasView_g
{
   char pad[0x13c];
   GFXDevice *fullscreenDevice;
   GFXDevice *windowedDevice;
   GFXDevice *current;
};

// the Canvas' cursor position (+0x1fc / +0x200, floats; as waitRoomDelegate_p.h) and a flag byte +0x1a8 (GUESS: the system cursor is shown)
struct CanvasView_g
{
   char pad[0x1a8];
   bool cursorOn;                           // +0x1a8
   char pad1[0x1fc - 0x1a9];
   float cursorX;                           // +0x1fc
   float cursorY;                           // +0x200
   Point2I getCursorPos() { return Point2I((int) cursorX, (int) cursorY); }   // GUESS (inline in the 1999 header, as waitRoomDelegate_p.h)
};
extern Redbook *getRedbook();           // 0x55aa48 (SimGame::get()->getManager(2): the CD audio object; GUESS name 0.3)
extern float gCDVolumeBias;             // 0x6f4bc4 (float, value 0 in the exe at load; GUESS 0.1)
extern void stopRedbook();             // 0x5a4b20 (GUESS 0.2: Redbook::stop of the object getRedbook returns)
extern bool gConsoleHooked;             // 0x75796c (GUESS 0.1: tested before the console plugin)

// globals of the main menu (retail .bss; names GUESSES 0.2)
extern BitSet32 gMenuMode;                  // 0x71d394 (which of the three tabs / launch buttons was pressed)
extern BitSet32 gMenuMask;                  // 0x71d398
extern bool gMenuBusy;                  // 0x71d3a8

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
