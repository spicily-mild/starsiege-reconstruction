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

