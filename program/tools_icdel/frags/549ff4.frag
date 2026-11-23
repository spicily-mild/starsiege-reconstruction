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

