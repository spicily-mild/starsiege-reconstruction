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

