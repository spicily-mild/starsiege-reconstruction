// Reconstruction (retail 1.000), Starsiege-only: part p3 of simGuiCombo.cpp, retail 0x4dc884-0x4dc8fb (GuiComboPopUp Responder onMouseDown, onMessage, onRemove, onDeleteNotify; the twin ComboPopUp_4dc8c0.cpp holds onDeleteNotify).
// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dc884 (Responder; the retail slot is a Responder one, which of them is a GUESS)
void GuiComboPopUp::onMouseDown(const Event &)
{
   if (parentCb)
      parentCb->closePopUpCtrl();
}

// 0x4dc898 (Responder onMessage)
DWORD GuiComboPopUp::onMessage(SimObject *, DWORD msg)
{
   if (parentCb)
      parentCb->closePopUpCtrl();
   return msg;
}

// 0x4dc8b0 (slot 14)
void GuiComboPopUp::onRemove()
{
   parentCb = NULL;
   Parent::onRemove();
}

// 0x4dc8c0 (slot 18; twin ComboPopUp_4dc8c0.cpp in the relink, same code)
void GuiComboPopUp::onDeleteNotify(SimObject *object)
{
   if (object == parentCb)
      parentCb = NULL;
   if (object == ac)
      ac = NULL;
   if (object == sc)
      sc = NULL;
   Parent::onDeleteNotify(object);
}

};
