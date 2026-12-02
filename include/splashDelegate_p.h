// Private header of splashDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it): SimGui::SplashDelegate, the
// delegate of the start-up splash screen. Layout and names are reconstructions; non-RTTI names are GUESSES (confidence given per member).
// Evidence: RTTI SimGui::SplashDelegate (verified, 92 B = 0x5c, base SimGui::Delegate); persistent_p.h declares the class with one member at
// +0x58 (the canvas, as in OptionsDelegate: onAdd 0x5383d8 stores findObject("simCanvas") converted by -0x150 into +0x58). Slots: 13 onAdd
// 0x5383d8, 29 onNewContentControl 0x5380cc (as in OptionsDelegate / MainMenuDelegate), 32 the Responder::onMessage override 0x537f68,
// 33 the Responder::onKeyDown override 0x5380ac (new primary slots with thunks in the Responder vtable; the class has 34 vslots).
// 2026-12-02 (146th): one header for the whole file; was simGui_p.h (the part 0x5380ac-0x538444) and this header (the part 0x537ea8-0x5380ac).
// H-021: loadDefaultPrefs' second parameter is an int (retail 0x537eb4 mov edi,ecx / 0x537ef6 mov edx,edi passes the register whole; 87.3% as bool).
#ifndef _SPLASHDELEGATE_P_H_
#define _SPLASHDELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "simTagDictionary.h"
#include "gwCanvas.h"
#include "soundFX.h"
#include <windows.h>
#include <stdlib.h>

// the retail code reads the canvas' protected window handle directly (+0x108; GWWindow member hWnd): a layout view of it
struct SplashCanvasView_g
{
   char pad[0x108];
   HWND hWnd;
};

void apply3DCard(const char *name);   // 0x53a738 (optionsDelegate_p.h)

namespace Sfx
{
class Manager;
}
inline SimObject *lookupObject(SimManager *mgr, int id)   // as in optionsDelegate_p.h: findObject by id
{
   return mgr->findObject(id);
}

namespace SimGui
{
class SplashDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Canvas *canvas;   // +0x58
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (out of line elsewhere)
   virtual bool onAdd();                                  // slot 13, 0x5383d8
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x5380cc
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x537f68
   virtual void onKeyDown(const Event &event);            // slot 33, 0x5380ac
   bool loadDefaultPrefs(float *speed, int flag, int *hz, bool *compat);   // 0x537ea8 (GUESS 0.3)
   void proceed();                                        // 0x537fb4 (sets $Gui::RecorderMain; GUESS 0.2)
   void restoreSoundSystem();                             // 0x537fe4 (GUESS 0.3)
};
}
#endif
