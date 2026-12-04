// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/simGui.cpp (SimGui::GuiSPHelpCtrl, the single-player
// screens' help line). Nothing else includes it (spMainDelegate_p.h / mapViewDelegate_p.h keep their own stand-ins of the class).
// Evidence: RTTI size 460 B = 0x1cc, base HelpCtrl 436 B = 0x1b4 (mHelpTag +0x1ac, lpszHelpText +0x1b0); constructor 0x4e250c;
// 0x4e2574 (slot 52 of the 54-slot vtable, the setHelpTag position) and 0x4e2664 are the code this part holds.
// Members (all names GUESSES 0.3, from the accesses of 0x4e2574 / 0x4e2664):
//   +0x1b4 TextFormat *textCtrl (the control that shows the text; setRect copies its pointer in), +0x1b8 const char *helpString
//   (SimTagDictionary::getString of the tag), +0x1bc/+0x1c0 the shown control's position (x, y), +0x1c4/+0x1c8 its extent (w, h):
//   0x4e2664 copies +0x19c/+0x1a0/+0x1a4/+0x1a8 of the control (Control::position, Control::extent) there.
#ifndef _SIMGUI_P_H_
#define _SIMGUI_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simTagDictionary.h"
#include "SimGuiTextFormat.h"
#include "SimGuiHelpCtrl.h"

namespace SimGui
{

class GuiSPHelpCtrl : public HelpCtrl
{
   typedef HelpCtrl Parent;
public:
   TextFormat *textCtrl;      // +0x1b4
   const char *helpString;    // +0x1b8
   Point2I rectPos;           // +0x1bc
   Point2I rectExt;           // +0x1c4

   GuiSPHelpCtrl();                                                   // 0x4e250c (not in this part)
   virtual void setHelpTag(Int32 helpTag, float timeElapsed, bool mouseClicked = FALSE);   // 0x4e2574 (slot 52)
   void setRect(Control *ctrl);                                       // 0x4e2664 (GUESS 0.2)
};

}

#endif
