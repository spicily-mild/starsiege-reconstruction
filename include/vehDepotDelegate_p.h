// Private header of vehDepotDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it): SimGui::VehDepotDelegate, the
// delegate of the squad vehicle depot screen (content control GuiVehCustController, tag 0x2259c; saves the edited vehicle into one of the four
// SaveGame blobs, $Gui::SquadMember = the member). All names other than the RTTI class are GUESSES (0.2-0.3).
// Sources (scripts/sources.py VehDepotDelegate, 2026-12-02): persistent_p.h declares it with `char body[4]` (for the inline create()); the
// controller is vehCustController_p.h as it is (its light SaveGame copy needs clearBlob and the first byte: HEADER REQUEST, see the report).
// Layout: RTTI 92 B = Delegate (0x58) + Canvas *canvas @+0x58 (onAdd: findObject("simCanvas") - 0x150, as in OmniwebDelegate). Slots: 13 onAdd
// 0x541318, 23 preRender 0x541260, 28 onDialogPop 0x5413b8, 29 onNewContentControl 0x541354, 32 onMessage 0x541190 (Responder thunk 0x541460).
// The constructor 0x541160 emits the vtable 0x6e60f0 and the Responder table 0x6e617c.
#ifndef _VEHDEPOTDELEGATE_P_H_
#define _VEHDEPOTDELEGATE_P_H_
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
class VehDepotDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Canvas *canvas;        // +0x58
   VehDepotDelegate();                                    // 0x541160
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (persistent.cpp)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32 (declared first: the key function, so only part 1 emits the vtable)
   virtual bool onAdd();                                  // slot 13
   virtual void preRender();                              // slot 23
   virtual Int32 onDialogPop(Control *dialogGui, Int32 message);   // slot 28
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29
};
}
#endif
