// Reconstruction (retail 1.000), Starsiege-only: part p6 of simGuiCombo.cpp, retail 0x4dd49c-0x4dd567 (GuiComboBox::onRemove, onDeleteNotify, onAction,
// GuiComboPopUp::onKeyDown, GuiComboBox::createPopUp). Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h.
// Names are GUESSES (0.4). 2026-12-02 (146th): onRemove and onDeleteNotify were in the relink as the twin recon/twins/int/code/ComboBox_4dd49c.cpp
// under the stand-in class ComboBox_g, so HudComboBox's vtable (hudComboBox.cpp) could not name them: moved here from the draft, the twin's line dropped.
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "guiCombo_p.h"

namespace SimGui
{

// 0x4dd49c (slot 14)
void GuiComboBox::onRemove()
{
   if (popUpCtrl)
      manager->deleteObject(popUpCtrl);
   Parent::onRemove();
}

// 0x4dd4bc (slot 18)
void GuiComboBox::onDeleteNotify(SimObject *object)
{
   if (object == popUpCtrl)
   {
      clearNotify(popUpCtrl);
      popUpCtrl = NULL;
   }
   Parent::onDeleteNotify(object);
}

// 0x4dd4ec (slot 52)
void GuiComboBox::onAction()
{
   openPopUpCtrl();
}

// 0x4dd4f4 (Responder onKeyDown): Escape and Up close the list through the box's message
void GuiComboPopUp::onKeyDown(const Event &event)
{
   switch (event.diKeyCode)
   {
      case DIK_UP:
         if ((event.modifier & 0x30) != 0)
         {
            static_cast<Responder *>(parentCb)->onMessage(this, 0x1adb1);
            return;
         }
      case DIK_ESCAPE:
         static_cast<Responder *>(parentCb)->onMessage(this, 0x1adb2);
         return;
      default:
         Responder::onKeyDown(event);
         return;
   }
}

// 0x4dd540 (slot 66)
GuiComboPopUp *GuiComboBox::createPopUp()
{
   return new GuiComboPopUp(this);
}

};
