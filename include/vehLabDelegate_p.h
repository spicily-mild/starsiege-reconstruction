// Private header of vehLabDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it): SimGui::VehLabDelegate, the
// delegate of the vehicle customisation screen ("vehicle lab", content control GuiVehCustController, tag 0x2259c). All names other than the RTTI
// class are GUESSES (0.2-0.3).
// Sources (scripts/sources.py VehLabDelegate, 2026-12-02): persistent_p.h declares the class with `char body[4]` (for the inline create()) and
// a constructor; vehCustController_p.h is the controller's layout (used as it is). Layout: RTTI 92 B = Delegate (0x58) + Canvas *canvas @+0x58
// (onAdd stores findObject("simCanvas") - 0x150, as in OmniwebDelegate). Slots: 13 onAdd 0x540eb4, 28 onDialogPop 0x540f50, 29
// onNewContentControl 0x540ef0, 32 onMessage 0x540d98 (Responder thunk 0x541064). The constructor 0x540d68 emits the vtable 0x6e5fcc.
#ifndef _VEHLABDELEGATE_P_H_
#define _VEHLABDELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "vehCustController_p.h"
#include <windows.h>

namespace SimGui
{
class VehLabDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Canvas *canvas;        // +0x58
   VehLabDelegate();                                      // 0x540d68
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (persistent.cpp)
   virtual bool onAdd();                                  // slot 13
   virtual Int32 onDialogPop(Control *dialogGui, Int32 message);   // slot 28
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32
   void leave();                                          // 0x540e2c (GUESS 0.2)
};
}
#endif
