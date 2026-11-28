// Reconstruction (retail 1.000), Starsiege-only: SimGui::InputConfigDelegate, part 1 of inputConfigDelegate.cpp: retail 0x547c48-0x54862c
// (fillActionMaps .. processEvent: 9 functions, 1.5 KB) and the data 0x6e68e4-0x6e6a84 (the two mouse counters, the page button tags,
// the header literals ".sae" ".dtb" ".dtf" and the strings of these functions). The constructor 0x547b64 stays in
// inputConfigDelegate.cpp (it emits the vtable, C30). Bounds, layout and names: inputConfigDelegate.cpp, inputConfigDelegate_p.h.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "inputConfigDelegate_p.h"

namespace SimGui
{

// 0x6e68e4: the accumulated mouse movement (x, y) while the screen waits for a binding (0x54862c; GUESS 0.4)
int mouseTotalX = 0;
int mouseTotalY = 0;

// 0x6e68ec: the tags of the page header buttons, one per page (0x54899c; 0 = no button for that page)
int pageButtons[7] = { 0x234e6, 0x234e7, 0x234ee, 0x234ef, 0x234f0, 0x234f2, 0 };

// 0x547c48: fill the action-map combo with the action map types the InputConfig plugin knows and select the one named by tag 0x7a440
void InputConfigDelegate::fillActionMaps()
{
   SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x234d9);
   TextList_g *list = combo->getArrayCtrl();
   for (int i = 0; i < InputConfig::Plugin::actionMapTypes.size(); i++)
      list->addEntry(InputConfig::Plugin::actionMapTypes[i]->name);
   list->sort();
   int index = list->findEntry(SimTagDictionary::getString(0x7a440));
   if (index < 0)
      index = 0;
   list->setSelected(index);
   combo->updateFromArrayCtrl();
}

// 0x547cc0: the "delete" and "modify" buttons are active when a binding is selected that is not the fixed one (action 0x7a1fd)
void InputConfigDelegate::updateButtons()
{
   Control *content = canvas->getContentControl();
   SimGui::GuiActionList *list = (SimGui::GuiActionList *) content->findControlWithTag(0x234df);
   if (list)
   {
      SimActionMap::Node *selected = list->getSelected();
      bool enable = selected != 0;
      if (enable && selected->action.action == 0x7a1fd)
         enable = false;
      ActiveCtrl *buttondd = (ActiveCtrl *) content->findControlWithTag(0x234dd);
      buttondd->active = enable;
      buttondd->setUpdate();
      ActiveCtrl *buttonde = (ActiveCtrl *) content->findControlWithTag(0x234de);
      buttonde->active = enable;
      buttonde->setUpdate();
   }
}

// 0x547d2c: load the binding list of the key map file selected in the file combo
void InputConfigDelegate::selectFileName()
{
   TextList_g *list = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x234d9))->getArrayCtrl();
   SimGui::GuiActionList *bindings = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
   if (bindings)
   {
      if (list->getSelectedText())
         bindings->load(stringTable.insert(list->getSelectedText(), true));
   }
}

// 0x547d90 (slot 32, the Responder::onMessage override): the screen's buttons (tags 0x234d9-0x234f6)
DWORD InputConfigDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x234f6:
   {
      GuiButton *button = dynamic_cast<GuiButton *>(sender);
      if (button)
         loadDefaults(button->index);
      return 0;
   }

   case 0x234e4:
   {
      GuiTextList *list = dynamic_cast<GuiTextList *>(canvas->getTopDialog()->findControlWithTag(0x234e4));
      TextEdit *edit = dynamic_cast<GuiTextEdit *>(canvas->getTopDialog()->findControlWithTag(0x234e3));
      edit->setText(((TextList_g *) list)->getSelectedText());
      return 0;
   }
   case 0x234e1:
   {
      char name[0x54];
      char path[0x80];
      ((TextEdit *) dynamic_cast<GuiTextEdit *>(canvas->getTopDialog()->findControlWithTag(0x234e3)))->getText(name);
      char *p = name;
      while (*p)
      {
         if (!isspace(*p))
            break;
         p++;
      }
      if (!*p)
      {
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fe50));
         canvas->onMessage(0, 0x1adb4);
         return 0;
      }
      if (validateSaveName(p, canvas))
      {
         sprintf(path, "keyMaps\\%s", p);
         if (GetFileAttributes(path) != -1)
         {
            Console->setVariable("Dlg::Confirm", SimTagDictionary::getString(manager, 0x1fe4f));
            canvas->onMessage(0, 0x1adb9);
         }
         else
            saveKeyMap();
      }
      return 0;
   }
   case 0x234dd:
   {
      SimGui::GuiActionList *list = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
      if (list)
      {
         list->deleteSelected();
         dirty = true;
      }
      break;
   }
   case 0x234de:
   {
      SimGui::GuiActionList *list = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
      if (!list)
         break;
      SimActionMap::Node *binding = list->getSelected();
      node.action = binding->action;
      node.event = binding->event;
      node.flags = binding->flags;
      editing = binding;
      axial = binding->extraDataA != 0;
      axialValue = axial ? ((ActionView_g *) binding->extraDataA)->value : 0.0f;
      page = 3;
      freshPage = false;
      canvas->onMessage(0, 0x1adc4);
      return 0;
   }
   case 0x234dc:
      page = 0;
      editing = 0;
      node.flags = 0;
      freshPage = true;
      axialValue = 0;
      canvas->onMessage(0, 0x1adc4);
      return 0;
   case 0x234e8:
      activatePage(page);
      switch (page)
      {
      case 3:
         if (isAxialEvent(&node.event))
            page = 5;
         else
            page = 4;
         break;
      default:
         page++;
      }
      showPage(page);
      return 0;
   case 0x234e9:
   case 0x234eb:
      switch (page)
      {
      case 3:
         page = 1;
         break;
      case 5:
         page = 3;
         break;
      default:
         page--;
      }
      showPage(page);
      return 0;
   case 0x234db:
      canvas->onMessage(0, 0x1adc3);
      return 0;
   case 0x234da:
      if (dirty)
      {
         saveAndExit = true;
         Console->setVariable("$Dlg::Confirm", SimTagDictionary::getString(0x1fe4b));
         canvas->onMessage(0, 0x1adb9);
         return 0;
      }
      saveAndLeave();
      return 0;
   case 0x234d9:
      selectFileName();
      break;
   case 0x234f3:
   {
      GuiButton *other = dynamic_cast<GuiButton *>(canvas->getTopDialog()->findControlWithTag(0x234f4));
      other->checked = false;
      other->setUpdate();
      checkConflict(&node.event);
      return 0;
   }
   case 0x234f4:
   {
      GuiButton *other = dynamic_cast<GuiButton *>(canvas->getTopDialog()->findControlWithTag(0x234f3));
      other->checked = false;
      other->setUpdate();
      checkConflict(&saved);
      return 0;
   }
   case 0x234f5:
      if (activatePage(page))
      {
         SimGui::GuiActionList *list = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
         if (!list)
            return 0;
         if (editing)
         {
            list->deleteSelected();
            editing = 0;
         }
         list->setBinding(&node, axial, axialValue);
         dirty = true;
         canvas->onMessage(this, 0x1adb2);
      }
      return 0;
   }
   updateButtons();
   return Responder::onMessage(sender, msg);
}

// 0x548364: leave the screen: back to the simulation when it was opened from there ($Gui::InputConfigFromSim), else close the dialog
void InputConfigDelegate::saveAndLeave()
{
   if (Console->getBoolVariable("$Gui::InputConfigFromSim", false))
   {
      Console->evaluate("GoToSimRes();", false);
      Console->setBoolVariable("$Gui::ResumeNoFade", true);
      const char *config = Console->getVariable("$Gui::ModifyInputConfig");
      Console->setVariable("$client::InputConfig", config);
      Console->evaluate("exec(strcat(\"keymaps\\\\\", $client::InputConfig));", true);
      ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->onGameResume();
   }
   else
      canvas->onMessage(0, 0x186af);
}

// 0x548400: write the bindings of the list to the key map file named in the text edit of the top dialog
void InputConfigDelegate::saveKeyMap()
{
   char name[0x80];
   char path[0x80];
   ((TextEdit *) dynamic_cast<GuiTextEdit *>(canvas->getTopDialog()->findControlWithTag(0x234e3)))->getText(name);
   int len = strlen(name);
   if (len < 3 || stricmp(&name[len - 3], ".cs") != 0)
      strcat(name, ".cs");
   Console->setVariable("$Gui::ModifyInputConfig", name);
   sprintf(path, "keyMaps\\%s", name);
   FileWStream stream(true);
   if (!stream.open(path))
   {
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fe4e));
      canvas->onMessage(0, 0x1adb4);
      return;
   }
   SimGui::GuiActionList *list = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
   if (!list)
      return;
   list->save(stream);
   stream.close();
   flushSearchPath(Console->getVariable("$consoleWorld::appendedSearchPath"));
   dirty = false;
   canvas->onMessage(0, 0x1adb1);
}

// 0x548594 (slot 23)
void InputConfigDelegate::preRender()
{
   if (Console->getBoolVariable("$Gui::DelayedSave", false))
   {
      Console->setBoolVariable("$Gui::DelayedSave", false);
      saveKeyMap();
   }
   if (Console->getBoolVariable("$Gui::DelayedWizard", false))
   {
      Console->setBoolVariable("$Gui::DelayedWizard", false);
      showPage(page);
   }
}

// 0x5485f8 (slot 9): the screen asks for the highest input priority
bool InputConfigDelegate::processQuery(SimQuery *query)
{
   if (query->type == SimInputPriorityQueryType)
   {
      SimInputPriorityQuery *priority = (SimInputPriorityQuery *) query;
      priority->priority = 5000;
      return true;
   }
   return SimObject::processQuery(query);
}

// 0x548614 (slot 8)
bool InputConfigDelegate::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
   case SimInputEventType:
      return onInputEvent((const SimInputEvent *) event);
   }
   return SimObject::processEvent(event);
}

};
