// Private header of loadingDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it): SimGui::LoadingDelegate, the
// delegate of the mission-loading screen. All names other than the RTTI class are GUESSES (0.2-0.3).
// Sources (scripts/sources.py LoadingDelegate, 2026-12-02): persistent_p.h declares the class with `char body[4]` at +0x58 (for the inline create());
// no Tribes/fork relative. Layout: RTTI 92 B = Delegate (0x58) + Canvas *canvas @+0x58 (onAdd stores findObject("simCanvas") - 0x150, as in
// OmniwebDelegate). Slots: 13 onAdd 0x540b44, 23 preRender 0x540b80, 29 onNewContentControl 0x540b8c, 32 onMessage 0x540af4. The constructor is
// the inline one of persistent.cpp's create(), which emits the vtable 0x6e1c78 and the Responder thunks.
#ifndef _LOADINGDELEGATE_P_H_
#define _LOADINGDELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "netCSDelegate.h"
#include "SaveGame.h"
#include <windows.h>

namespace SimGui
{
class LoadingDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Canvas *canvas;        // +0x58
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (persistent.cpp)
   virtual bool onAdd();                                  // slot 13
   virtual void preRender();                              // slot 23
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32
};
}
#endif
