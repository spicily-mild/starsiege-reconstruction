// Reconstruction (retail 1.000), Starsiege-only: SimGui::InputConfigDelegate, the delegate of the input-configuration screen. Written as
// ONE file in retail address order; the lead's swaps lines cut it into parts at function starts. Layout and names: inputConfigDelegate_p.h.
// Bounds (evidence, decided from the code): the file starts with the constructor 0x547b64 (first vtable user; the three 8-byte thunks
// 0x547b4c/54/5c before it are the Responder thunks that end the previous file) and its data starts at 0x6e68e4 (two zero ints, the seven
// tag array 0x6e68ec, then the header literals ".sae" ".dtb" ".dtf" at 0x6e6908 and the file's own literals up to 0x6e6b74, the type
// descriptor pointer; vtable 0x6e6b80, Responder vtable 0x6e6c0c). The file ends with the Vector<SimInputEvent> triple (0x54a1d8 destructor,
// 0x54a208 constructor, 0x54a224 setSize) and the 252-byte block 0x54a2c0-0x54a3bc (the Responder thunk and the file's type descriptors);
// 0x54a3bc (76 B, a struct initialiser called only from 0x551d27) and 0x54a408 (SimGui::TrainingDelegate's constructor, first vtable user
// of the next file, with its own Vector triple at 0x54a98c) are other files. The brief's "file, at least" range 0x547b64-0x54a95c was
// therefore two files. File name inputConfigDelegate.cpp is a GUESS (0.4).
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

// 0x547b64 (C30: emits the vtable and the Responder thunk)
InputConfigDelegate::InputConfigDelegate()
   : pending(5)
{
   canvas = 0;
   def = 0;
   freshPage = true;
   dirty = false;
   saveAndExit = false;
}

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

// 0x54862c (called from processEvent): the next input event while the screen waits for a binding; true = event used (GUESS name 0.3)
bool InputConfigDelegate::onInputEvent(const SimInputEvent *ev)
{
   switch (ev->deviceType)
   {
   case 2:
   case 3:
      if (ev->deviceInst != 0)
         return true;
   }
   switch (ev->objType)
   {
   case 3:
   case 4:
   case 5:
      return true;
   case 0xb:
   case 0xc:
   case 0xd:
   case 0xe:
   case 0xf:
   case 0x10:
   case 0x11:
      if (ev->deviceType == 2)
      {
         if (ev->objType == 0xb)
            mouseTotalX += (int) fabs(ev->fValue);
         else if (ev->objType == 0xc)
            mouseTotalY += (int) fabs(ev->fValue);
         if (mouseTotalX < 150 && mouseTotalY < 150)
            return false;
         mouseTotalX = 0;
         mouseTotalY = 0;
      }
      else
      {
         if (ev->fValue > 0.2f && ev->fValue < 0.8f)
            return true;
         bool found = false;
         for (int i = 0; i < pending.size(); i++)
         {
            if (pending[i].deviceType == ev->deviceType && pending[i].deviceInst == ev->deviceInst &&
                pending[i].objInst == ev->objInst && pending[i].objType == ev->objType)
            {
               if (pending[i].fValue < 0.2f && ev->fValue > 0.8f)
                  found = true;
               else if (pending[i].fValue > 0.8f && ev->fValue < 0.2f)
                  found = true;
               else
                  return true;
               break;
            }
         }
         if (!found)
         {
            pending.push_back(*ev);
            return true;
         }
      }
      break;
   case 10:
      if (ev->action == 2)
         return true;
      switch (ev->objInst)
      {
      case 1:
      case 0x1d:
      case 0x29:
      case 0x2a:
      case 0x36:
      case 0x38:
      case 0x9d:
      case 0xb8:
         return true;
      }
      break;
   }
   node.event = *ev;
   node.event.fValue = 0;
   activatePage(page);
   InputConfig::ActionDefault *action = InputConfig::Plugin::findAction(node.action.action);
   bool hasAxial = action ? action->axials.size() != 0 : false;
   if (isAxialEvent(&node.event) && !hasAxial)
   {
      Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fed0));
      canvas->onMessage(0, 0x1adb4);
      return true;
   }
   switch (ev->objType)
   {
   case 6:
   case 7:
   case 8:
   case 9:
   {
      short next = 2;
      if (!hasAxial)
         next++;
      showPage(next);
      break;
   }
   default:
      showPage(3);
   }
   return true;
}

// 0x54899c: show page `p` of the screen: switch the page header buttons, then fill the page's controls from the binding
void InputConfigDelegate::showPage(short p)
{
   Control *dlg = canvas->getTopDialog();
   if (dlg && dlg->getTag() == 0x1adc4)
   {
      page = p;
      for (int i = 0; i < 7; i++)
      {
         if (pageButtons[i])
         {
            Control *button = dlg->findControlWithTag(pageButtons[i]);
            button->setVisible(i == page);
            button->setUpdate();
         }
      }
      canvas->resetMouse();
      canvas->rebuildTabList();
      canvas->tabNext();
      switch (page)
      {
      case 0:
      {
         TextList_g *combo = (TextList_g *) dynamic_cast<GuiTextList *>(dlg->findControlWithTag(0x234e5));
         SimGui::GuiActionList *list = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
         if (list)
         {
            InputConfig::ActionMapType *type = InputConfig::Plugin::findMapType(list->getMapName());
            for (int i = 0; i < type->allowed.size(); i++)
               combo->addEntry(type->allowed[i]);
            combo->sort();
            combo->setSelected(0);
         }
         break;
      }
      case 1:
         freshPage = editing == 0;
         pending.clear();
         addToSet(0x19);
         break;
      case 2:
      {
         char buf[0x100];
         GuiButton *button = dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234f3));
         sprintf(buf, "%s, ", eventDeviceName(&node.event));
         strcat(buf, eventObjectName(&node.event));
         button->setText(buf);
         button->onAction();
         checkConflict(&node.event);
         button = dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234f4));
         saved = node.event;
         switch (node.event.objType)
         {
         case 6:
         case 7:
            saved.action = 3;
            saved.objType = 5;
            break;
         case 8:
         case 9:
            saved.action = 3;
            saved.objType = 4;
         }
         sprintf(buf, "%s, ", eventDeviceName(&saved));
         strcat(buf, eventObjectName(&saved));
         strcat(buf, " ");
         strcat(buf, SimTagDictionary::getString(0x1fe02));
         button->setText(buf);
         break;
      }
      case 3:
      {
         char title[0x200];
         char subtitle[0x200];
         isAxialEvent(&node.event);
         GuiTextWrap *heading = dynamic_cast<GuiTextWrap *>(dlg->findControlWithTag(0x1fe20));
         sprintf(title, SimTagDictionary::getString(0x1fe20 + (editing ? 0x7d : 0)), SimTagDictionary::getString(node.action.action));
         heading->setText(title);
         SimpleText *deviceText = dynamic_cast<SimpleText *>(dlg->findControlWithTag(0x234ec));
         deviceText->setText(eventDeviceName(&node.event));
         SimpleText *objectText = dynamic_cast<SimpleText *>(dlg->findControlWithTag(0x234ed));
         objectText->setText(eventObjectName(&node.event));
         def = InputConfig::Plugin::findAction(node.action.action);
         int count = isAxialEvent(&node.event) ? def->axials.size() : def->buttons.size();
         GuiTextWrap *hint = dynamic_cast<GuiTextWrap *>(dlg->findControlWithTag(0x1fe21));
         hint->setVisible(count != 1);
         if (hint->isVisible())
         {
            sprintf(subtitle, SimTagDictionary::getString(0x1fe21), SimTagDictionary::getString(node.action.action));
            hint->setText(subtitle);
            layoutOptionButtons(dlg, count);
            heading->position.y = 0x18;
            deviceText->position.y = 0x39;
            objectText->position.y = 0x48;
         }
         else
         {
            layoutOptionButtons(dlg, 0);
            heading->position.y = 0x7c;
            deviceText->position.y = 0x9d;
            objectText->position.y = 0xac;
         }
         if (freshPage)
         {
            freshPage = false;
            loadDefaults(0);
         }
         else
            markMatchingOption(def);
         checkConflict(&node.event);
         break;
      }
      case 4:
      {
         char buf[0x50];
         SimpleText *text;
         text = dynamic_cast<SimpleText *>(dlg->findControlWithTag(0x1fdf8));
         text->setVisible(axial);
         text->setUpdate();
         text = dynamic_cast<SimpleText *>(dlg->findControlWithTag(0x1fdf9));
         text->setVisible(axial);
         text->setUpdate();
         text = dynamic_cast<SimpleText *>(dlg->findControlWithTag(0x1fdfd));
         text->setVisible(!axial);
         text->setUpdate();
         GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234f9));
         sprintf(buf, "%.1f", node.action.fValue);
         edit->setText(buf);
         edit = dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fa));
         edit->setVisible(axial);
         edit->setUpdate();
         if (axial)
         {
            sprintf(buf, "%.1f", axialValue);
            edit->setText(buf);
         }
         break;
      }
      case 5:
      {
         char buf[0x50];
         GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fc));
         sprintf(buf, "%.1f", node.action.scale);
         edit->setText(buf);
         edit = dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fb));
         sprintf(buf, "%.1f", node.action.deadZone);
         edit->setText(buf);
         GuiButton *button = dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234fe));
         button->checked = node.flags.test(8);
         button->setUpdate();
         button = dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234fd));
         button->checked = node.flags.test(4);
         button->setUpdate();
         button = dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234ff));
         button->checked = !node.flags.test(0x10) && !node.flags.test(0x20);
         button->setUpdate();
         button->flag418 = true;
         button = dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x23500));
         button->checked = node.flags.test(0x10);
         button->setUpdate();
         button->flag418 = true;
         button = dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x23501));
         button->checked = node.flags.test(0x20);
         button->setUpdate();
         button->flag418 = true;
      }
      }
   }
}

// 0x549480: take the default flags and values of option number `index` of the action's defaults (axial or button list) into the binding
void InputConfigDelegate::loadDefaults(int index)
{
   Control *dlg = canvas->getTopDialog();
   if (dlg && dlg->getTag() == 0x1adc4)
   {
      if (isAxialEvent(&node.event))
      {
         InputConfig::AxialDefault *a = &def->axials[index];
         node.flags = 0;
         if (a->axisFlipped)
            node.flags |= 4;
         if (a->centered)
            node.flags |= 8;
         node.action.deadZone = 0;
         if (a->deadzone != 0.0f)
         {
            node.flags |= 0x40;
            node.action.deadZone = a->deadzone;
         }
         node.action.scale = 1.0f;
         if (a->scale != 0.0f)
         {
            node.flags |= 0x80;
            node.action.scale = a->scale;
         }
         switch (a->rangeType)
         {
         case 1:
            node.flags |= 0x10;
            break;
         case 2:
            node.flags |= 0x20;
         }
         node.action.fValue = 0;
         axial = false;
         return;
      }
      InputConfig::ButtonDefault *b = &def->buttons[index];
      node.flags = 0;
      node.flags |= 2;
      axial = b->makeBreakPaired;
      axialValue = b->breakValue;
      node.action.fValue = b->makeValue;
      node.action.scale = 1.0f;
      node.action.deadZone = 0;
   }
}

// 0x5495a4: highlight the option page button that matches the binding's current flags (GUESS name 0.3)
void InputConfigDelegate::markMatchingOption(InputConfig::ActionDefault *a)
{
   Control *dlg = canvas->getTopDialog();
   if (dlg && dlg->getTag() == 0x1adc4)
   {
      Control *panel = dlg->findControlWithTag(0x234f6);
      int match = findMatchingOption(a, &node.flags, axial, axialValue);
      int i = 0;
      for (Control::iterator it = panel->begin(); it < panel->end(); it++)
      {
         ((GuiButton *) *it)->checked = i == match;
         ((Control *) *it)->setUpdate();
         i++;
      }
   }
}

// 0x549628: lay out the option buttons of the options panel (tag 0x234f6): one per default, created on demand, stacked top down and centred
void InputConfigDelegate::layoutOptionButtons(Control *dlg, int count)
{
   Control *panel = dlg->findControlWithTag(0x234f6);
   panel->position.x = 0;
   panel->extent.x = panel->getParent()->extent.x;
   panel->resize(panel->position, panel->extent);
   for (int missing = count - panel->size(); missing > 0; missing--)
   {
      GuiButton *button = new GuiButton;
      manager->addObject(button);
      button->setStyle(8);   // was setLook(8) (stand-in), 2026-12-04
      button->flag418 = true;
      panel->addObject(button);
   }
   int index = 0;
   int y = 0;
   int widest = 0;
   for (Control::iterator it = panel->begin(); it < panel->end(); it++)
   {
      Control *button = (Control *) *it;
      button->position.x = 0;
      button->position.y = y;
      y += button->extent.y + 5;
      button->extent.x = panel->extent.x;
      ((GuiButton *) button)->index = index;
      ((GuiButton *) button)->message = 0x234f6;
      ((GuiButton *) button)->checked = index == 0;
      button->setUpdate();
      if (index < count)
      {
         button->setVisible(true);
         if (isAxialEvent(&node.event))
            ((GuiButton *) button)->setText(def->axials[index].moreInfo);
         else
            ((GuiButton *) button)->setText(def->buttons[index].moreInfo);
         int width = ((GuiButton *) button)->getTextWidth();
         if (widest < width)
            widest = width;
      }
      else
         button->setVisible(false);
      index++;
   }
   int x = (panel->extent.x - widest) / 2;
   for (Control::iterator it = panel->begin(); it < panel->end(); it++)
   {
      Control *button = (Control *) *it;
      button->position.x = x;
      button->resize(button->position, button->extent);
      button->setUpdate();
   }
   panel->setUpdate();
}

// 0x549850: take over what the controls of page `p` of the screen hold into the binding (false = a field was not a number)
bool InputConfigDelegate::activatePage(short p)
{
   Control *dlg = canvas->getTopDialog();
   if (!dlg || dlg->getTag() != 0x1adc4)
      return false;
   float value;
   char text[0x50];
   switch (p)
   {
   case 0:
      node.action.action = ((TextList_g *) dynamic_cast<GuiTextList *>(dlg->findControlWithTag(0x234e5)))->getSelectedTag();
      return true;
   case 1:
      removeFromSet(0x19);
      return true;
   case 2:
      if (!dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234f3))->checked)
         node.event = saved;
      return true;
   case 4:
      dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234f9))->getText(text);
      if (!parseFloat(text, 0x234f9, &value))
         return false;
      node.action.fValue = value;
      node.flags = (axial || node.action.fValue != 0.0f ? 2 : 0) | (node.flags & ~2);
      if (axial)
      {
         dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fa))->getText(text);
         if (!parseFloat(text, 0x234fa, &value))
            return false;
         axialValue = value;
      }
      return true;
   case 5:
      dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fc))->getText(text);
      if (!parseFloat(text, 0x234fc, &value))
         return false;
      node.action.scale = value;
      node.flags = (node.action.scale != 1.0f ? 0x80 : 0) | (node.flags & ~0x80);
      dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fb))->getText(text);
      if (!parseFloat(text, 0x234fb, &value))
         return false;
      node.action.deadZone = value;
      node.flags = (node.action.deadZone != 0.0f ? 0x40 : 0) | (node.flags & ~0x40);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234fe))->checked ? 8 : 0) | (node.flags & ~8);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234fd))->checked ? 4 : 0) | (node.flags & ~4);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x23500))->checked ? 0x10 : 0) | (node.flags & ~0x10);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x23501))->checked ? 0x20 : 0) | (node.flags & ~0x20);
   }
   return true;
}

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
   if (dlg && dlg->getTag() == 0x1adc4)
   {
      SimGui::GuiActionList *list = (SimGui::GuiActionList *) canvas->getContentControl()->findControlWithTag(0x234df);
      if (list)
      {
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
