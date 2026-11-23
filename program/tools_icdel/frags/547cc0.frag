// 0x547cc0: the "delete" and "modify" buttons are active when a binding is selected that is not the fixed one (action 0x7a1fd)
void InputConfigDelegate::updateButtons()
{
   Control *content = canvas->getContentControl();
   BindingList_g *list = (BindingList_g *) content->findControlWithTag(0x234df);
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

