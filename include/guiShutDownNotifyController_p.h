// Reconstruction (retail 1.000), Starsiege-only: private header of simGuiShutDownNotifyController*.cpp (run `shutdownnoti`, 2026-12-01;
// nothing else includes it). SimGui::GuiShutDownNotifyController: retail RTTI (verified), 428 B = 0x1ac = SimGui::Control, so no member of
// its own; vtable 0x6d5614 (52 slots; slot 8 processEvent 0x506858, slot 44 0x506668, slot 51 onMessage 0x5066c8), type descriptor 0x4c9be4.
// The constructor and the vtable are NOT in this file (the class code lives in another 1999 file; as with GuiActionScrollList in
// guiActionList.h). sources.py: no Tribes / fork / June 1999 relative. Names of members are GUESSES (0.3): the screen asks the player for
// the text of an edit (tag 0x2338b) and posts an event to itself 2.0 s later (processEvent then sends message 0x223c0).
// Tags: 0x223be / 0x223bf the two panels toggled by showPanel (their table is at 0x6dbc34), 0x2338b the edit, 0x2338c the OK message,
// 0x1fe73 the error text, 0x1adb4 the error pop-up.
#ifndef _GUISHUTDOWNNOTIFYCONTROLLER_P_H_
#define _GUISHUTDOWNNOTIFYCONTROLLER_P_H_

#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simGuiCtrl.h"
#include "simGuiActiveCtrl.h"
#include "guiTextEdit_p.h"
#include <string.h>
#include <ctype.h>

namespace SimGui
{

class GuiShutDownNotifyController : public Control
{
private:
   typedef Control Parent;
public:
   void showPanel(int tag);                                      // 0x506674 (GUESS 0.3)
   virtual bool processEvent(const SimEvent *event);             // slot 8, 0x506858
   virtual void onWake();                                        // slot 44, 0x506668
   virtual DWORD onMessage(SimObject *sender, DWORD msg);        // slot 51, 0x5066c8
};

};
#endif
