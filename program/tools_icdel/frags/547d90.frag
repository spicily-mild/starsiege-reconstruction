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
      BindingList_g *list = (BindingList_g *) canvas->getContentControl()->findControlWithTag(0x234df);
      if (list)
      {
         list->deleteSelected();
         dirty = true;
      }
      break;
   }
   case 0x234de:
   {
      BindingList_g *list = (BindingList_g *) canvas->getContentControl()->findControlWithTag(0x234df);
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
         BindingList_g *list = (BindingList_g *) canvas->getContentControl()->findControlWithTag(0x234df);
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

