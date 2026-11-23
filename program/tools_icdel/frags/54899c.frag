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
         BindingList_g *list = (BindingList_g *) canvas->getContentControl()->findControlWithTag(0x234df);
         if (list)
         {
            InputConfig::ActionMapType *type = InputConfig::Plugin::findMapType(list->getMapName());
            for (int i = 0; i < type->allowed.size(); i++)
               combo->addEntryTag(type->allowed[i]);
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

