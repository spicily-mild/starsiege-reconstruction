// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/guiCanvas.cpp (SimGui::GuiCanvas, the game's
// main window canvas). Nothing else includes it. Not a 1999 header: where the 1999 source declared GuiCanvas is unknown.
// sources.py GuiCanvas / IntroDelegate (2026-11-27): no Tribes, fork or June 1999 class of these names (Tribes 2 has an unrelated
// GuiCanvas : GuiControl); the base SimGui::Canvas is recon/include/simGuiCanvas.h as it is.
// GuiCanvas: retail RTTI 832 B (= SimGui::Canvas, so no members of its own), vtable 0x6cd160 (153 slots; own slots 0 dtor 0x4be984,
// 50 onActivate 0x4bec80, 51 onActivateApp 0x4bec94, 130 onDeviceChange 0x4be9cc, 140 render 0x4be9c4, 152 0x4c5c3c = the
// DECLARE_PERSISTENT accessor emitted with the IMPLEMENT_PERSISTENT elsewhere), SimObject part vtable 0x6cd3cc at +0x150, Responder
// part 0x6cd430 at +0x1a0. TaggedClass<GuiCanvas> lives in another file (type descriptor 0x4cfc84).
// IntroDelegate: retail RTTI 96 B, base SimGui::Delegate (88 B), vtable 0x6e1b98 (34 slots), code 0x540824-0x540af4 (another file,
// not written). Only its type descriptor (0x4bed24) and compiler-generated destructor (0x4bed84, quirk C84: no vptr store) are in
// guiCanvas.cpp, because onDeviceChange casts the canvas delegate to it. Members from its code (GUESS names 0.2): +0x58 a Canvas*,
// +0x5c a bool its onAdd clears after Canvas::tabNext.
#ifndef _GUICANVAS_P_H_
#define _GUICANVAS_P_H_

#include "simAction.h"          // header literals: retail _DATA opens with ".sae" ".dtb" ".dtf" at 0x6cd0ec (O3b, C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simGuiBase.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "gwCanvas.h"
#include "simEv.h"
#include "redbook.h"
#include "playerPacketStream_p.h"
#include <windows.h>
#include <dbt.h>
#include <stdlib.h>

extern void flushSearchPath(const char *path);   // 0x460e10 (name from inputConfigDelegate_p.h)
extern Redbook *getRedbookObj();                 // 0x55aa48 (guiButton_p.h)

// CDInfo: the same declaration as netStats_p.h:95 (and esMain.cpp, netStats.cpp). netStats_p.h cannot be included here: it pulls in
// actionCoordinator.h, whose camera stand-ins clash with playerPacketStream_p.h's (workarounds.csv W-045: one shared CDInfo header wanted).
struct CDInfo
{
   int  f0;           // 0x71d394: the disc wanted (0 none, 1, 2, 3 either; tags 0x200e4-0x200e6 by this value)
   int  type;         // 0x71d398: 0 none, 1 first disc tag, 2 second disc tag
   const char *path;  // 0x71d39c
   const char *tag1;  // 0x71d3a0 (SimTagDictionary 0x200e8)
   const char *tag2;  // 0x71d3a4 (0x200e9)
   bool flag;         // 0x71d3a8 (set while onDeviceChange asks for the disc)
   CDInfo() : f0(0), type(0), path(0) { type = 0; flag = false; f0 = 0; tag1 = 0; tag2 = 0; }
   bool findCD(SimManager *mgr);
   bool isDrive(unsigned mask);
};
extern CDInfo cdInfo;

namespace SimGui
{

extern bool g_canvasMousePassThrough;            // 0x6f5b68 (simGuiCanvas.cpp; GUESS name 0.2)

class IntroDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *introCanvas;                          // +0x58 (GUESS name 0.2)
   bool tabPending;                              // +0x5c (GUESS name 0.2)
   bool onAdd();                                 // slot 13, 0x54091c (another file)
   void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x540958 (another file; GUESS: the slot's Tribes name)
};

class GuiCanvas : public Canvas
{
   typedef Canvas Parent;
public:
   GuiCanvas();                                                  // 0x4be95c
   ~GuiCanvas();                                                 // 0x4be984 (slot 0)
   void render();                                                // 0x4be9c4 (slot 140: SimCanvas::render(); simGuiCanvas.h also declares a render(SimCanvas *) that is not it)
   void onDeviceChange(WPARAM event, LPARAM data);               // 0x4be9cc (slot 130)
   void onActivate(UINT state, HWND hwndActDeact, BOOL fMinimized);   // 0x4bec80 (slot 50)
   void onActivateApp(BOOL fActivate, DWORD dwThreadId);         // 0x4bec94 (slot 51)
   DECLARE_PERSISTENT(GuiCanvas);
};

};
#endif
