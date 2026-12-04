// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiSPHelpCtrl (single-player screens' help line), retail 0x4e250c-0x4e2663 plus the
// 56-byte setRect 0x4e2664-0x4e269b. Names GUESSES (0.3) unless noted.
// FILE BOUNDS (evidence): the previous swapped file fearGuiSmacker.cpp ends at 0x4e250c; 0x4e250c is the GuiSPHelpCtrl constructor (RTTI size 0x1cc,
// base HelpCtrl; spMainDelegate_p.h). The file ends with the 56-byte setRect 0x4e2664 (copies a control's rect into +0x1b4..+0x1c8): the next
// function 0x4e269c is the GuiTextEdit constructor (calls TextEdit::TextEdit, stores vtable 0x6d797c), the start of simGuiTextEdit.cpp
// (simGuiTextEdit_p0a.cpp header). This part is 0x4e2574-0x4e269b: setHelpTag (slot 52) and setRect; the constructor 0x4e250c (it emits the
// class vtable, C30) is outside the part and belongs to another agent of this run. No data: the part has no literals.
#include "simGui_p.h"

namespace SimGui
{

// 0x4e2574 (slot 52; retail 1.000 takes one stack argument less than the Tribes header, see below)
void GuiSPHelpCtrl::setHelpTag(Int32 helpTag, float, bool)
{
   if (helpTag != mHelpTag)
   {
      mHelpTag = helpTag;
      helpString = SimTagDictionary::getString(manager, helpTag);
      if (textCtrl)
      {
         textCtrl->setUpdate();
         textCtrl->formatControlString(helpString, textCtrl->extent.x);
         if (helpString)
         {
            textCtrl->resize(Point2I(rectPos.x, rectPos.y + ((rectExt.y - textCtrl->getHeight()) / 2) - 5), Point2I(rectExt.x, textCtrl->getHeight()));
         }
         textCtrl->setUpdate();
      }
   }
}

// 0x4e2664 (GUESS 0.2)
void GuiSPHelpCtrl::setRect(Control *ctrl)
{
   textCtrl = (TextFormat *)ctrl;
   rectPos = ctrl->position;
   rectExt = ctrl->extent;
}

}
