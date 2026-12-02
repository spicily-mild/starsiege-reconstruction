// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiHiddenButton, an invisible button (onAction forwards to ActiveCtrl::onAction, or
// turns the debug console on when its flag is set). Private header of recon/program/code/simGuiHiddenButton*.cpp (nothing else includes it).
// Class name from the retail RTTI (verified); every member and function name is a GUESS (0.3). Older builds: SimGui::HiddenButton (0064),
// GuiHiddenButton from 0147.
// RTTI (verified): 448 B (0x1c0), base SimGui::ActiveCtrl@0 (0x1bc), vtable 0x6d49b4 (62 slots, same count as ActiveCtrl). Layout evidence:
//   +0x1bc bool consoleOnAction   onAction 0x5003e4 tests it (set: setConsoleEnabled(1); clear: ActiveCtrl::onAction); persisted as the
//                                 last of four items by write 0x5003fc / read 0x50047c; inspect field 0x62251 (0x50050c/0x500538).
//   write/read persist three Int32 first (written as zeros, read and dropped: retired fields of the 1998 HiddenButton), then the bool.
#ifndef _GUIHIDDENBUTTON_P_H_
#define _GUIHIDDENBUTTON_P_H_

#include "simGuiActiveCtrl.h"
#include "inspect.h"

extern void setConsoleEnabled(bool on);      // 0x4592a8 (actionCoordinator_p1.cpp)

namespace SimGui
{

class GuiHiddenButton : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   bool consoleOnAction;                // +0x1bc (GUESS 0.3)

   void onAction();                                                    // 0x5003e4 (slot 52)
   void inspectRead(Inspect *insp);                                    // 0x50050c (slot 11)
   void inspectWrite(Inspect *insp);                                   // 0x500538 (slot 12)
   DECLARE_PERSISTENT(GuiHiddenButton);
   Persistent::Base::Error write( StreamIO &sio, int, int );           // 0x5003fc (slot 1)
   Persistent::Base::Error read( StreamIO &sio, int, int );            // 0x50047c (slot 0)
};

};

#endif //_GUIHIDDENBUTTON_P_H_
