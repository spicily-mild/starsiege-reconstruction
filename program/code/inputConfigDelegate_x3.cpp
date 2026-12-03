// Reconstruction (retail 1.000), Starsiege-only: SimGui::InputConfigDelegate, part x3: parseFloat 0x549d4c and checkConflict 0x549e18
// (568 B), split from the inputConfigDelegate.cpp draft. Layout and names: inputConfigDelegate.cpp, inputConfigDelegate_p.h.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "inputConfigDelegate_p.h"

namespace SimGui
{

// 0x549d4c: read a float from an edit field; report the field's error (tags 0x234f9-0x234fc) when the text is not a number
bool InputConfigDelegate::parseFloat(const char *text, int tag, float *out)
{
   if (!sscanf(text, "%f", out))
   {
      switch (tag)
      {
      case 0x234f9:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe25));
         break;
      case 0x234fa:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe26));
         break;
      case 0x234fb:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe27));
         break;
      case 0x234fc:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe51));
         break;
      }
      canvas->onMessage(this, 0x1adb4);
      return false;
   }
   return true;
}

// 0x549e18: when the event is already bound to another action, open the "input conflict" dialog listing the actions that use it
void InputConfigDelegate::checkConflict(const SimInputEvent *ev)
{
   Control *dlg = canvas->getTopDialog();
   if (!dlg || dlg->getTag() != 0x1adc4)
      return;
   SimGui::GuiActionList *list = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
   if (!list)
      return;
   Vector<ConflictEntry_g> found(5);
   if (list->findBindings(ev, found))
   {
      if (found.size() == 1 && found[0].tag == node.action.action)
         return;
      char message[0x400];
      char line[0x100];
      strcpy(message, SimTagDictionary::getString(0x1fe1e));
      for (int i = 0; i < found.size(); i++)
      {
         const char *name = SimTagDictionary::getString(found[i].tag);
         sprintf(line, SimTagDictionary::getString(0x1fed8), name, found[i].field0);
         strcat(message, line);
      }
      strcat(message, SimTagDictionary::getString(0x1fe4c));
      Console->setVariable("$Dlg::InputConflict", message);
      canvas->onMessage(0, 0x1add2);
   }
}

};

