// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiHiddenButton, retail 0x5003e4-0x500570 (5 functions, 396 B, no literals).
// BOUNDS (evidence, hiddenbutton 2026-12-01): 0x500380-0x5003e3 is GuiPriorityDlgCtrl's Responder onMessage (Ghidra: vtable slot 51 of
// GuiPriorityDlgCtrl, calls Responder::onMessage), so the file's first function is slot 52's onAction 0x5003e4. The class has no
// constructor here (vtable 0x6d49b4 is emitted by the inline constructor elsewhere); 0x500570 on belongs to helperSet_500570.cpp. The
// class's two inspect functions 0x50050c/0x500538 are the swapped twin recon/twins/int/code/GuiHiddenButton_50050c.cpp (drop that line
// when this file goes in). Layout and names (GUESSES 0.3): guiHiddenButton_p.h.
#include "guiHiddenButton_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x5003e4 (slot 52)
void GuiHiddenButton::onAction()
{
   if (consoleOnAction)
      setConsoleEnabled(true);
   else
      Parent::onAction();
}

// 0x5003fc (slot 1)
Persistent::Base::Error GuiHiddenButton::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(consoleOnAction);
   return Parent::write(sio, version, user);
}

// 0x50047c (slot 0)
Persistent::Base::Error GuiHiddenButton::read( StreamIO &sio, int version, int user )
{
   Int32 dummy;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&consoleOnAction);
   return Parent::read(sio, version, user);
}

// 0x50050c (slot 11), twin GuiHiddenButton_50050c.cpp
void GuiHiddenButton::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x62251, consoleOnAction);
}

// 0x500538 (slot 12), twin GuiHiddenButton_50050c.cpp
void GuiHiddenButton::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x62251, consoleOnAction);
}

};
