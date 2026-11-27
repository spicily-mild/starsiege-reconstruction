// Reconstruction (retail 1.000), Starsiege-only: SimGui::OptionsDelegate, part 1 of optionsDelegate.cpp: retail 0x538474-0x5399a4 (getVisiblePageTab
// .. saveTextFields). Data in two pieces (two-piece _DATA device, docs/DELINK.md): the function-local tag arrays 0x6e3d10-0x6e3d3c, then the
// literal pool from 0x6e3d78 (loadSoundSystems' statics lie between). Cut out of the whole-file draft optionsDelegate.cpp (bounds and evidence there).
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "optionsDelegate_p.h"

namespace SimGui
{
// 0x538474: the message of the tab button belonging to the visible page (the first page if none is visible)
int OptionsDelegate::getVisiblePageTab()
{
   static int pageTags[3] = { 0x23157, 0x23158, 0x23166 };
   static int tabMessages[3] = { 0x23155, 0x23156, 0x23165 };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 3; i++)
   {
      Control *page = content->findControlWithTag(pageTags[i]);
      if (page && page->isVisible())
         return tabMessages[i];
   }
   return tabMessages[0];
}

// 0x5384d0
void OptionsDelegate::showPage(int pageTag)
{
   static int pageTags[3] = { 0x23157, 0x23158, 0x23166 };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 3; i++)
   {
      Control *page = content->findControlWithTag(pageTags[i]);
      if (page)
         page->setVisible(pageTag == pageTags[i]);
   }
   content->setUpdate();
}

// 0x538520
void OptionsDelegate::refreshSliders()
{
   static int sliderPages[2] = { 0x23159, 0x2315a };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 2; i++)
   {
      Control *page = content->findControlWithTag(sliderPages[i]);
      if (page)
      {
         for (Control::iterator it = page->begin(); it < page->end(); it++)
         {
            GuiSlider *slider = dynamic_cast<GuiSlider *>(*it);
            if (slider)
               slider->updateFromVariable();
         }
      }
   }
}

// 0x53859c
void OptionsDelegate::focusEdit(DWORD tag)
{
   Control *content = canvas->getContentControl();
   GuiTabCtrl *ctrl = dynamic_cast<GuiTabCtrl *>(content->findControlWithTag(tag));
   if (ctrl)
   {
      if (ctrl->active)
         ctrl->onAction();
      canvas->makeFirstResponder(ctrl);
   }
}

// 0x538604
const char *OptionsDelegate::getKeyMapName()
{
   return ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x2315d))->getArrayCtrl()->getSelectedText();
}

// 0x538628
void OptionsDelegate::resetSoundCombo()
{
   SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fd8c);
   TextList_g *list = combo->getArrayCtrl();
   const char *system = Console->getVariable("$pref::soundSystem");
   int index = 0;
   if (system && *system)
      index = list->findEntry(system);
   if (index <= -1)
      index = 0;
   list->setSelected(index);
   combo->updateFromArrayCtrl();
   saveSoundSystem();
}

// 0x538690 (a function inside the extent of 0x538628 in the Ghidra export; GUESS name 0.3): select the default sound system entry
void OptionsDelegate::selectDefaultSound()
{
   SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fd8c);
   TextList_g *list = combo->getArrayCtrl();
   int index = list->findEntry(SimTagDictionary::getString(manager, 0x1fd8d));
   if (index <= -1)
      index = 0;
   list->setSelected(index);
   combo->updateFromArrayCtrl();
}

// 0x5386e4 (slot 32, the Responder::onMessage override): the options screen's buttons, check boxes and fields
DWORD OptionsDelegate::onMessage(SimObject *sender, DWORD msg)
{
   int cpuTicks;
   switch (msg)
   {
   case 0x2315f:      // the "new key map" button (GUESS 0.3)
   {
      saveOptionTabs();
      Console->setBoolVariable("$Gui::InputConfigFromSim", false);
      execKeyMapActions();
      Console->evaluate("exec(\"_newKeyMap.cs\");", true);
      canvas->onMessage(NULL, 0x186c0);
      return 0;
   }
   case 0x2315e:      // the "edit key map" button
   {
      saveOptionTabs();
      Console->setBoolVariable("$Gui::InputConfigFromSim", false);
      execKeyMapActions();
      Console->setVariable("$Gui::ModifyInputConfig", getKeyMapName());
      Console->evaluate("exec($Gui::ModifyInputConfig);", true);
      canvas->onMessage(NULL, 0x186c0);
      return 0;
   }
   case 0x1fd8b:      // the screen is shown
   {
      measureCpuSpeed(0, 0, (int) &cpuTicks, 0);
      Console->evaluatef("exec(\"Prefs%i.cs\");", cpuTicks);
      Console->evaluatef("exec(\"IRCDefaults.cs\");");
      refreshSliders();
      loadChecks();
      loadTextFields();
      if (Console->getBoolVariable("$pref::playShellMusic", true))
         startShellMusic();
      else
         stopShellMusic();
      break;
   }
   case 0x1fc9d:      // packet rate edit
   {
      char text[256];
      ((TextEdit *) canvas->getContentControl()->findControlWithTag(0x1fc9d))->getText(text);
      Console->setIntVariable("$pref::packetRate", atoi(text));
      break;
   }
   case 0x23162:      // record timeout edit
   {
      char text[256];
      ((TextEdit *) canvas->getContentControl()->findControlWithTag(0x23162))->getText(text);
      Console->setIntVariable("$pref::RecordTimeOut", atoi(text));
      break;
   }
   case 0x23165:
      showPage(0x23166);
      break;
   case 0x23155:
      showPage(0x23157);
      break;
   case 0x23156:
      showPage(0x23158);
      break;
   case 0x1fc7d:
      saveWindowedDevice();
      return 1;
   case 0x1fc7e:
      loadResolutions();
      saveFullscreenDevice();
      return 1;
   case 0x1fc80:
      saveResolution();
      return 1;
   case 0x1ff52:
      on3DCardChanged();
      return 1;
   case 0x1fbdc:      // OK
      if (saveTextFields())
      {
         clearOptionTabs();
         saveSoundSystem();
         execKeyMapActions();
         Console->setVariable("$Gui::ModifyInputConfig", "");
         Console->evaluate("setFullscreenDevice(simCanvas, $pref::GWC::SIM_FS_DEVICE);", false);
         Console->evaluate("setWindowedDevice(simCanvas, $pref::GWC::SIM_WINDOWED_DEVICE);", false);
         Console->evaluate("saveDefaultPrefs();", false);
         Console->setIntVariable("$Gui::MainMenuTab", 0x22ab1);
         Console->setVariable("$client::InputConfig", getKeyMapName());
         Console->evaluate("exec(strcat(\"keymaps\\\\\", $client::InputConfig));", true);
         Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false);
         apply3DCard(Console->getVariable("$pref::3DCardType"));
         applyMusicSetting();
         canvas->onMessage(this, 0x186ad);
      }
      return 1;
   case 0x1fbdd:      // Cancel
      clearOptionTabs();
      execKeyMapActions();
      Console->setVariable("$Gui::ModifyInputConfig", "");
      Console->evaluate("exec($client::InputConfig);", true);
      Console->evaluate("purgeResources();", false);
      Console->evaluate("purgeResources();", false);
      Console->evaluate("exec(\"defaultPrefs.cs\");", false);
      resetSoundCombo();
      Console->setIntVariable("$Gui::MainMenuTab", 0x22ab1);
      apply3DCard(Console->getVariable("$pref::3DCardType"));
      applyMusicSetting();
      canvas->onMessage(this, 0x186ad);
      return 1;
   case 0x1fc99:
      Console->setBoolVariable("$pref::backturnReversed", true);
      return 1;
   case 0x1fc9a:
      Console->setBoolVariable("$pref::backturnReversed", false);
      return 1;
   case 0x1fc9b:
      Console->setBoolVariable("$pref::chatCensor", true);
      return 1;
   case 0x1fc9c:
      Console->setBoolVariable("$pref::chatCensor", false);
      return 1;
   case 0x23172:
      Console->setBoolVariable("$pref::waitForVSync", true);
      return 1;
   case 0x23173:
      Console->setBoolVariable("$pref::waitForVSync", false);
      return 1;
   case 0x23160:
      Console->setBoolVariable("$pref::PromptToRecord", true);
      return 1;
   case 0x23161:
      Console->setBoolVariable("$pref::PromptToRecord", false);
      return 1;
   case 0x1fdc4:
      Console->setBoolVariable("$pref::softwareTranslucency", true);
      return 1;
   case 0x1fdc5:
      Console->setBoolVariable("$pref::softwareTranslucency", false);
      return 1;
   case 0x1feea:
      Console->setBoolVariable("$pref::CDAudioOn", true);
      return 1;
   case 0x1feeb:
      Console->setBoolVariable("$pref::CDAudioOn", false);
      return 1;
   case 0x1ff2f:
      if (Console->getBoolVariable("$pref::playShellMusic", true)) { }
      Console->setBoolVariable("$pref::playShellMusic", true);
      startShellMusic();
      return 1;
   case 0x1ff30:
      Console->setBoolVariable("$pref::playShellMusic", false);
      stopShellMusic();
      return 1;
   case 0x2316a:      // IRC server list: selection changed
   {
      SimGui::GuiIRCServerFancyList *list = (SimGui::GuiIRCServerFancyList *) canvas->getContentControl()->findControlWithTag(0x2316a);
      SimGui::ServerEntry *entry = list->getSelected();
      if (entry)
      {
         ActiveCtrl *editButton = (ActiveCtrl *) canvas->getContentControl()->findControlWithTag(0x23170);
         ActiveCtrl *deleteButton = (ActiveCtrl *) canvas->getContentControl()->findControlWithTag(0x23171);
         if (stricmp(entry->name, SimTagDictionary::getString(manager, 0x20017)))
         {
            editButton->active = true;
            deleteButton->active = true;
         }
         else
         {
            editButton->active = false;
            deleteButton->active = false;
         }
         editButton->setUpdate();
         deleteButton->setUpdate();
      }
      break;
   }
   case 0x23170:      // IRC server list: edit
   {
      SimGui::GuiIRCServerFancyList *list = (SimGui::GuiIRCServerFancyList *) canvas->getContentControl()->findControlWithTag(0x2316a);
      SimGui::ServerEntry *entry = list->getSelected();
      if (entry)
      {
         char cmd[256];
         Console->setVariable("$IRCMsg::EditServer", entry->name);
         Console->setVariable("$IRCMsg::EditPort", entry->port);
         Console->setBoolVariable("$IRCMsg::Editing", true);
         sprintf(cmd, "guiPushDialog(simCanvas, \"%s\");", SimTagDictionary::getString(manager, 0x1add0));
         Console->evaluatef(cmd);
      }
      break;
   }
   case 0x2316b:      // IRC server list: add
   {
      SimGui::GuiIRCServerFancyList *list = (SimGui::GuiIRCServerFancyList *) canvas->getContentControl()->findControlWithTag(0x2316a);
      if (list->getCount() < 11)
      {
         char cmd[256];
         Console->setVariable("$IRCMsg::EditServer", "");
         Console->setVariable("$IRCMsg::EditPort", "6667");
         Console->setBoolVariable("$IRCMsg::Editing", false);
         sprintf(cmd, "guiPushDialog(simCanvas, \"%s\");", SimTagDictionary::getString(manager, 0x1add0));
         Console->evaluatef(cmd);
      }
      else
      {
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(manager, 0x2003a));
         canvas->onMessage(this, 0x1adb4);
      }
      break;
   }
   case 0x23171:      // IRC server list: delete
   {
      SimGui::GuiIRCServerFancyList *list = (SimGui::GuiIRCServerFancyList *) canvas->getContentControl()->findControlWithTag(0x2316a);
      int entryIndex = list->getSelectedIndex();
      list->deleteSelected();
      list->selectRow(entryIndex);
      if (list->getSelectedIndex() == -1)
         list->selectRow(entryIndex - 1);
      break;
   }
   }
   return Parent::onMessage(sender, msg);
}

// 0x539040 (slot 29)
void OptionsDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (newGui)
   {
      if (newGui->getTag() == 0x1fc6b)
      {
         loadVideoDevices();
         loadResolutions();
         loadSoundSystems();
         load3DCards();
         loadChecks();
         loadTextFields();
         loadKeyMaps();
         focusEdit(0x23155);
         loadOptionTabs();
      }
   }
}

// 0x53909c: the check boxes of the misc tab take their value from the preferences (and write it back, so the variable exists)
void OptionsDelegate::loadChecks()
{
   CheckCtrl_g *check;
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1fc99);
   check->value = Console->getBoolVariable("$pref::backturnReversed", false);
   Console->setBoolVariable("$pref::backturnReversed", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1fc9b);
   check->value = Console->getBoolVariable("$pref::chatCensor", false);
   Console->setBoolVariable("$pref::chatCensor", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x2316c);
   check->value = Console->getBoolVariable("$IRC::AutoReconnect", true);
   Console->setBoolVariable("$IRC::AutoReconnect", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x2316e);
   check->value = !Console->getBoolVariable("$IRC::OnInSim", true);
   Console->setBoolVariable("$IRC::OnInSim", !check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1fdc4);
   check->value = Console->getBoolVariable("$pref::softwareTranslucency", false);
   Console->setBoolVariable("$pref::softwareTranslucency", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1feea);
   check->value = Console->getBoolVariable("$pref::CDAudioOn", true);
   Console->setBoolVariable("$pref::CDAudioOn", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1ff2f);
   check->value = Console->getBoolVariable("$pref::playShellMusic", true);
   Console->setBoolVariable("$pref::playShellMusic", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1fe54);
   check->value = Console->getBoolVariable("$pref::PromptToRecord", false);
   Console->setBoolVariable("$pref::PromptToRecord", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1fed9);
   check->value = Console->getBoolVariable("$pref::waitForVSync", false);
   Console->setBoolVariable("$pref::waitForVSync", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x2316c);
   check->value = Console->getBoolVariable("$IRC::AutoReconnect", false);
   Console->setBoolVariable("$IRC::AutoReconnect", check->value);
   check = (CheckCtrl_g *) canvas->getContentControl()->findControlWithTag(0x2316e);
   check->value = !Console->getBoolVariable("$IRC::OnInSim", false);
   Console->setBoolVariable("$IRC::OnInSim", !check->value);
}

// 0x539370: the key map combo lists the files of KeyMaps\ (not those starting with '_') and selects the current one
void OptionsDelegate::loadKeyMaps()
{
   SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x2315d);
   TextList_g *list = combo->getArrayCtrl();
   WIN32_FIND_DATA fd;
   HANDLE find = FindFirstFile("KeyMaps\\*.cs", &fd);
   if (find != INVALID_HANDLE_VALUE)
   {
      do
      {
         if (fd.cFileName[0] != '_')
            list->addEntry(fd.cFileName);
      }
      while (FindNextFile(find, &fd));
   }
   const char *current = Console->getVariable("$Gui::ModifyInputConfig");
   if (!current || !*current)
      current = Console->getVariable("$client::InputConfig");
   int index = list->findEntry(current && *current ? current : "Keyboard_Mouse.cs");
   if (index < 0)
      index = 0;
   list->setSelected(index);
   combo->updateFromArrayCtrl();
}

// 0x53942c: the edit fields (packet rate, record timeout, IRC nick / real name) and the IRC server list
void OptionsDelegate::loadTextFields()
{
   char buf[256];
   EditCtrl_g *edit = (EditCtrl_g *) canvas->getContentControl()->findControlWithTag(0x1fc9d);
   edit->tagCopy = 0x1fc9d;
   int rate = Console->getIntVariable("$pref::packetRate", 10);
   if (rate < 4)
      rate = 4;
   if (rate > 15)
      rate = 15;
   sprintf(buf, "%d", rate);
   ((SimpleText *) edit)->setText(buf);
   edit = (EditCtrl_g *) canvas->getContentControl()->findControlWithTag(0x23162);
   edit->tagCopy = 0x23162;
   int timeout = Console->getIntVariable("$pref::RecordTimeOut", 0);
   if (timeout < 0)
      timeout = 0;
   if (timeout)
   {
      sprintf(buf, "%d", timeout);
      ((SimpleText *) edit)->setText(buf);
   }
   else
      ((SimpleText *) edit)->setText("");
   edit = (EditCtrl_g *) canvas->getContentControl()->findControlWithTag(0x23168);
   ((SimpleText *) edit)->setText(Console->getVariable("$IRC::NickName"));
   edit->tagCopy = 0x23168;
   edit = (EditCtrl_g *) canvas->getContentControl()->findControlWithTag(0x23169);
   ((SimpleText *) edit)->setText(Console->getVariable("$IRC::RealName"));
   edit->tagCopy = 0x23169;
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      SimGui::GuiIRCServerFancyList *list = (SimGui::GuiIRCServerFancyList *) canvas->getContentControl()->findControlWithTag(0x2316a);
      list->clearServers();
      list->addServer(SimTagDictionary::getString(manager, 0x20017), SimTagDictionary::getString(manager, 0x20018));
      const char *server;
      const char *port;
      for (int i = 1; i < 10; i++)
      {
         sprintf(buf, "$IRC::Server%d", i);
         server = Console->getVariable(buf);
         sprintf(buf, "$IRC::Port%d", i);
         port = Console->getVariable(buf);
         if (server && *server)
            list->addServer(server, port);
      }
      if (!strlen(Console->getVariable("$IRC::Server")))
         Console->setVariable("$IRC::Server", SimTagDictionary::getString(0x20017));
      list->selectServer(Console->getVariable("$IRC::Server"));
      if (!stricmp(Console->getVariable("$IRC::Server"), SimTagDictionary::getString(manager, 0x20017)))
      {
         ActiveCtrl *button = (ActiveCtrl *) canvas->getContentControl()->findControlWithTag(0x23170);
         button->active = false;
         button->setUpdate();
         button = (ActiveCtrl *) canvas->getContentControl()->findControlWithTag(0x23171);
         button->active = false;
         button->setUpdate();
      }
   }
}

// 0x5396f0: read the edit fields back into the preferences; false (with an error dialog) when a value is out of range
bool OptionsDelegate::saveTextFields()
{
   char buf[256];
   ((TextEdit *) canvas->getContentControl()->findControlWithTag(0x1fc9d))->getText(buf);
   int rate = atoi(buf);
   if (rate < 4 || rate > 15)
   {
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fe80));
      canvas->onMessage(this, 0x1adb4);
      return false;
   }
   Console->setIntVariable("$pref::packetRate", rate);
   ((TextEdit *) canvas->getContentControl()->findControlWithTag(0x23162))->getText(buf);
   int timeout = atoi(buf);
   if (timeout < 0)
   {
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fe81));
      canvas->onMessage(this, 0x1adb4);
      return false;
   }
   Console->setIntVariable("$pref::RecordTimeOut", timeout);
   ((TextEdit *) canvas->getContentControl()->findControlWithTag(0x23168))->getText(buf);
   if (strlen(buf))
      Console->setVariable("$IRC::NickName", buf);
   ((TextEdit *) canvas->getContentControl()->findControlWithTag(0x23169))->getText(buf);
   if (strlen(buf))
      Console->setVariable("$IRC::RealName", buf);
   IRCClient *irc = (IRCClient *) lookupObject(manager, 0x2e);
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      SimGui::GuiIRCServerFancyList *list = (SimGui::GuiIRCServerFancyList *) canvas->getContentControl()->findControlWithTag(0x2316a);
      SimGui::ServerEntry *entry;
      if ((entry = list->getSelected()) != 0)
      {
         if (stricmp(Console->getVariable("$IRC::Server"), entry->name) || Console->getIntVariable("$IRC::ServerPort", 0) != atoi(entry->port))
         {
            irc->disconnect();
            Console->setVariable("$IRC::Server", entry->name);
            Console->setIntVariable("$IRC::ServerPort", atoi(entry->port));
         }
         for (int i = 1; i < 10; i++)
         {
            if ((entry = list->getServer(i - 1)) != 0)
            {
               sprintf(buf, "$IRC::Server%d", i);
               Console->setVariable(buf, entry->name);
               sprintf(buf, "$IRC::Port%d", i);
               Console->setVariable(buf, entry->port);
            }
         }
      }
      else
      {
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1feb7));
         canvas->onMessage(this, 0x1adb4);
         return false;
      }
   }
   return true;
}


};
