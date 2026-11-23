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
   BindingList_g *list = (BindingList_g *) canvas->getContentControl()->findControlWithTag(0x234df);
   if (!list)
      return;
   list->save(stream);
   stream.close();
   flushSearchPath(Console->getVariable("$consoleWorld::appendedSearchPath"));
   dirty = false;
   canvas->onMessage(0, 0x1adb1);
}

