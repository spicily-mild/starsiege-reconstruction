// 0x549e18: when the event is already bound to another action, open the "input conflict" dialog listing the actions that use it
void InputConfigDelegate::checkConflict(const SimInputEvent *ev)
{
   Control *dlg = canvas->getTopDialog();
   if (dlg && dlg->getTag() == 0x1adc4)
   {
      BindingList_g *list = (BindingList_g *) canvas->getContentControl()->findControlWithTag(0x234df);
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

