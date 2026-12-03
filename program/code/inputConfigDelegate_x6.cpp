// Reconstruction (retail 1.000), Starsiege-only: SimGui::InputConfigDelegate, part x6 (x3 and x4 merged: they share the literal dword 0x6e6af4): parseFloat 0x549d4c, checkConflict 0x549e18, onAdd 0x549f84, onNewContentControl 0x549fc0, onDialogPush 0x549ff4, onDialogPop 0x54a100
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



// 0x549f84 (slot 13)
bool InputConfigDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x549fc0 (slot 29). Retail spills the newGui argument (push ecx / mov [esp],ecx) and pops it at the end: 5 bytes, no source form found
// (tried a dead local, a test, a call, an empty inline); everything else is identical.
void InputConfigDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   Control **keep = &newGui; // GUESS (0.3): retail spills newGui (push ecx / mov [esp],ecx / pop edx); only an address-taken parameter gives that form
   Console->evaluate("clientCursorOn();", false);
   fillActionMaps();
   selectFileName();
   updateButtons();
}

// 0x549ff4 (slot 27)
void InputConfigDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (dialogGui->getTag() == 0x1adc3)
   {
      TextList_g *files = (TextList_g *) dynamic_cast<GuiTextList *>(dialogGui->findControlWithTag(0x234e4));
      if (files)
      {
         WIN32_FIND_DATA data;
         HANDLE find = FindFirstFile("KeyMaps\\*.cs", &data);
         if (find != INVALID_HANDLE_VALUE)
         {
            do
            {
               if (data.cFileName[0] != '_')
                  files->addEntry(data.cFileName);
            } while (FindNextFile(find, &data));
         }
      }
      TextEdit *edit = dynamic_cast<GuiTextEdit *>(dialogGui->findControlWithTag(0x234e3));
      edit->setText(Console->getVariable("$Gui::ModifyInputConfig"));
   }
   else if (dialogGui->getTag() == 0x1adc4)
      Console->setBoolVariable("$Gui::DelayedWizard", true);
}

// 0x54a100 (slot 28)
Int32 InputConfigDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   if (dialogGui->getTag() == 0x1adb9 && message == 0x1adb1)
   {
      if (saveAndExit)
         saveAndLeave();
      else
         Console->setBoolVariable("$Gui::DelayedSave", true);
      return 0;
   }
   saveAndExit = false;
   if (dialogGui->getTag() == 0x1adb4)
   {
      TextWrap *text = dynamic_cast<TextWrap *>(dialogGui->findControlWithTag(0x223c3));
      if (strcmp(text->getText(), SimTagDictionary::getString(0x1fed0)) == 0)
         Console->setBoolVariable("$Gui::DelayedWizard", true);
   }
   return 0;
}

};
