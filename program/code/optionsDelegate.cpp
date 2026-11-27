// Reconstruction (retail 1.000), Starsiege-only: SimGui::OptionsDelegate, the options screen's delegate (video / sound / input-config /
// IRC / misc preference tabs). Written as ONE file in retail address order; the lead's swaps lines cut it into parts at function starts.
// Layout and member names: recon/include/optionsDelegate_p.h.
// Bounds (evidence, a GUESS decided from the code): the file starts with the OptionsDelegate constructor 0x538444 (first vtable user; the
// previous code, SplashDelegate 0x5380cc..0x538444 and its strings up to 0x6e3d0c, is another file or class) and its data starts at
// 0x6e3d10 with the three-entry tag arrays that 0x538474/0x5384d0 read. It ends with the Responder thunk 0x53a824 (the vtable
// emission); 0x53a82c starts SimGui::MainMenuDelegate (another class with its own strings), whose type descriptors / thunks end that
// 1999 file. The vtable 0x6e49fc and the thunk table 0x6e4a88 follow the literals (0x6e4670 ... 0x6e49ee). Slot 5 (getClass 0x52ce18) and
// slot 7 (destructor 0x52e4e8) are out of line elsewhere (0x52ce00 = the delegates' Persistent blocks): only declared here.
// File name optionsDelegate.cpp is a GUESS (0.4).
// The strings used by the 1999 scripts: $pref::* names (the preference members of the 1999 Prefs scripts), $IRC::* (IRCDefaults.cs),
// $Gui::Opt::* (saved options-tab state).
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "optionsDelegate_p.h"

namespace SimGui
{

// 0x538444 (C30: emits the vtable and the Responder thunk)
OptionsDelegate::OptionsDelegate()
{
}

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

// 0x5399a4: the windowed / fullscreen device combos list the graphics devices the device manager enumerates
void OptionsDelegate::loadVideoDevices()
{
   Control *windowedCtrl = canvas->getContentControl()->findControlWithTag(0x1fc7d);
   TextList_g *windowedList = ((SimGui::GuiComboBox *) windowedCtrl)->getArrayCtrl();
   Control *fullscreenCtrl = canvas->getContentControl()->findControlWithTag(0x1fc7e);
   TextList_g *fullscreenList = ((SimGui::GuiComboBox *) fullscreenCtrl)->getArrayCtrl();
   GWCanvasView_g *simCanvas = (GWCanvasView_g *) dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
   GFXDevice *windowedDevice = simCanvas->windowedDevice;
   GFXDevice *fullscreenDevice = simCanvas->fullscreenDevice;
   int windowedId = windowedDevice ? windowedDevice->getDeviceId() : 0;
   int fullscreenId = fullscreenDevice ? fullscreenDevice->getDeviceId() : 0;
   GFXDeviceDescriptor *devices;
   int count;
   deviceManager.enumerateDevices(count, devices);
   for (int i = 0; i < count; i++)
   {
      switch (devices[i].deviceId)
      {
      case GFX_OPENGL_DEVICE:
         if (devices[i].pRendererName && !stricmp(devices[i].pRendererName, "GDI Generic"))
            continue;
         if (devices[i].pRendererName && !stricmp(devices[i].pRendererName, "3dfx"))
            continue;
         break;
      case GFX_SOFTWARE_DEVICE:
      case GFX_GLIDE_DEVICE:
         break;
      default:
         continue;
      }
      if (devices[i].flags & GFXDeviceDescriptor::runsFullscreen)
      {
         fullscreenList->addEntry(devices[i].name);
         if (devices[i].deviceId == fullscreenId)
         {
            fullscreenList->setSelected(fullscreenList->getNumEntries() - 1);
            ((SimGui::GuiComboBox *) fullscreenCtrl)->updateFromArrayCtrl();
         }
      }
      if (devices[i].flags & GFXDeviceDescriptor::runsWindowed)
      {
         windowedList->addEntry(devices[i].name);
         if (devices[i].deviceId == windowedId)
         {
            windowedList->setSelected(windowedList->getNumEntries() - 1);
            ((SimGui::GuiComboBox *) windowedCtrl)->updateFromArrayCtrl();
         }
      }
   }
   const char *name;
   if (((GWCanvas *) simCanvas)->isFullScreen())
      name = ((GWCanvas *) simCanvas)->getDeviceName(fullscreenId);
   else
      name = Console->getVariable("$pref::GWC::SIM_FS_DEVICE");
   int index = 0;
   if (name && *name)
      index = fullscreenList->findEntry(name);
   if (index < -1)
      index = 0;
   fullscreenList->setSelected(index);
   ((SimGui::GuiComboBox *) fullscreenCtrl)->updateFromArrayCtrl();
   Console->setVariable("$pref::GWC::SIM_FS_DEVICE", fullscreenList->getSelectedText());
   saveFullscreenDevice();
   name = Console->getVariable("$pref::GWC::SIM_WINDOWED_DEVICE");
   index = 0;
   if (name && *name)
      index = windowedList->findEntry(name);
   if (index < -1)
      index = 0;
   windowedList->setSelected(index);
   ((SimGui::GuiComboBox *) windowedCtrl)->updateFromArrayCtrl();
   saveWindowedDevice();
}

// 0x539c88: the sound system combo lists the systems the sound manager (object 0x15) supports
void OptionsDelegate::loadSoundSystems()
{
   static int queryIds[4] = { 1, 2, 3, 4 };
   static int nameTags[4] = { 0x1fd8d, 0x1fd8e, 0x1fd8f, 0x1fd90 };
   Control *combo = canvas->getContentControl()->findControlWithTag(0x1fd8c);
   TextList_g *list = ((SimGui::GuiComboBox *) combo)->getArrayCtrl();
   list->addEntry(SimTagDictionary::getString(manager, 0x1fc21));
   Sfx::Manager *sound = (Sfx::Manager *) lookupObject(manager, 0x15);
   bool wasOpen = false;
   if (sound)
   {
      wasOpen = Sfx::Base::pDirectSound != 0;
      if (!wasOpen)
         sound->open();
      for (int i = 0; i < 4; i++)
         if (sound->query(queryIds[i]))
            list->addEntry(SimTagDictionary::getString(manager, nameTags[i]));
      if (!wasOpen)
         sound->close();
   }
   const char *system = Console->getVariable("$pref::soundSystem");
   int index = 0;
   if (system && *system)
      index = list->findEntry(system);
   else if (wasOpen)
      index = list->findEntry(SimTagDictionary::getString(manager, 0x1fd8d));
   if (index <= -1)
      index = 0;
   list->setSelected(index);
   ((SimGui::GuiComboBox *) combo)->updateFromArrayCtrl();
   Console->setVariable("$pref::soundSystem", list->getSelectedText());
}

// 0x539ddc: the chosen sound system sets exactly one of the $pref::use* switches and reopens the sound manager
void OptionsDelegate::saveSoundSystem()
{
   static int nameTags[4] = { 0x1fd8d, 0x1fd8e, 0x1fd8f, 0x1fd90 };
   static const char *prefs[4] = { "$pref::useDSound", "$pref::useDSound3D", "$pref::useAureal3D", "$pref::useLive3D" };
   int i;
   TextList_g *list = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fd8c))->getArrayCtrl();
   Sfx::Manager *sound = (Sfx::Manager *) lookupObject(manager, 0x15);
   if (sound)
   {
      sound->close();
      stopShellMusic();
      for (i = 0; i < 4; i++)
         Console->setBoolVariable(prefs[i], false);
      const char *system = list->getSelectedText();
      if (system)
      {
         for (i = 0; i < 4; i++)
         {
            if (!stricmp(system, SimTagDictionary::getString(manager, nameTags[i])))
            {
               Console->setBoolVariable(prefs[i], true);
               sound->open();
               break;
            }
         }
      }
      Console->setVariable("$pref::SoundSystem", system ? system : "");
   }
}

// 0x539ec8: the resolution combo lists the resolutions of the selected fullscreen device
void OptionsDelegate::loadResolutions()
{
   char buf[256];
   TextList_g *deviceList = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fc7e))->getArrayCtrl();
   Control *resCtrl = canvas->getContentControl()->findControlWithTag(0x1fc80);
   TextList_g *resList = ((SimGui::GuiComboBox *) resCtrl)->getArrayCtrl();
   resList->clear();
   if (deviceList->getSelectedText())
   {
      GFXDeviceDescriptor *devices;
      int count;
      deviceManager.enumerateDevices(count, devices);
      for (int i = 0; i < count; i++)
      {
         if (!strcmp(devices[i].name, deviceList->getSelectedText()))
         {
            for (int j = 0; j < devices[i].resolutionCount; j++)
            {
               sprintf(buf, "%dx%d", devices[i].resolutionList[j].res.x, devices[i].resolutionList[j].res.y);
               resList->addEntry(buf);
            }
         }
      }
   }
   Point2I res;
   res.x = Console->getIntVariable("$pref::GWC::SIM_FS_WIDTH", 640);
   res.y = Console->getIntVariable("$pref::GWC::SIM_FS_HEIGHT", 480);
   sprintf(buf, "%dx%d", res.x, res.y);
   int index = resList->findEntry(buf);
   if (index == -1)
      index = resList->findEntry("640x480");
   resList->setSelected(index);
   ((SimGui::GuiComboBox *) resCtrl)->updateFromArrayCtrl();
}

// 0x53a068: the 3D card combo lists $Hardware::3D::Type1..n and the "none" entry, and selects $pref::3DCardType
void OptionsDelegate::load3DCards()
{
   char buf[256];
   int i;
   Control *combo = canvas->getContentControl()->findControlWithTag(0x1ff52);
   TextList_g *list = ((SimGui::GuiComboBox *) combo)->getArrayCtrl();
   list->clearServers();
   i = 1;
   sprintf(buf, "$Hardware::3D::Type%d", i);
   const char *name = Console->getVariable(buf);
   const char *current = Console->getVariable("$pref::3DCardType");
   int selected = -1;
   while (name && *name)
   {
      list->addEntry(name);
      if (!stricmp(name, current))
         selected = i - 1;
      i++;
      sprintf(buf, "$Hardware::3D::Type%d", i);
      name = Console->getVariable(buf);
   }
   list->addEntry(SimTagDictionary::getString(0x1ff53));
   if (selected < 0)
      selected = list->getNumEntries() - 1;
   list->setSelected(selected);
   ((SimGui::GuiComboBox *) combo)->updateFromArrayCtrl();
}

// 0x53a164
void OptionsDelegate::on3DCardChanged()
{
   const char *name = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1ff52))->getArrayCtrl()->getSelectedText();
   if (name)
      apply3DCard(name);
}

// 0x53a190
void OptionsDelegate::saveFullscreenDevice()
{
   const char *name = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fc7e))->getArrayCtrl()->getSelectedText();
   if (!name)
      return;
   GFXDevice *dev = ((GWCanvasView_g *) dynamic_cast<GWCanvas *>(manager->findObject("simCanvas")))->fullscreenDevice;
   if (dev)
      Console->setVariable("$pref::GWC::SIM_FS_DEVICE", name);
}

// 0x53a208
void OptionsDelegate::saveResolution()
{
   const char *name = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fc80))->getArrayCtrl()->getSelectedText();
   Point2I res(-1, -1);
   if (name)
   {
      if (sscanf(name, "%dx%d", &res.x, &res.y) == 2)
      {
         if (res.x > 0 && res.y > 0)
         {
            Console->setIntVariable("$pref::GWC::SIM_FS_WIDTH", res.x);
            Console->setIntVariable("$pref::GWC::SIM_FS_HEIGHT", res.y);
         }
      }
   }
}

// 0x53a294
void OptionsDelegate::saveWindowedDevice()
{
   const char *name = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fc7d))->getArrayCtrl()->getSelectedText();
   if (!name)
      return;
   GFXDevice *dev = ((GWCanvasView_g *) dynamic_cast<GWCanvas *>(manager->findObject("simCanvas")))->windowedDevice;
   if (dev)
      Console->setVariable("$pref::GWC::SIM_WINDOWED_DEVICE", name);
}

// 0x53a30c (slot 13)
bool OptionsDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   Console->evaluate("loadPlayerPref();", false);
   return true;
}

};

// 0x53a35c: run "newActionMap( <name> );" for every registered key map (the entry's name minus its extension, GUESS)
void execKeyMapActions()
{
   for (int i = 0; i < actionMaps.size(); i++)
   {
      char buf[256];
      sprintf(buf, "newActionMap( %s", actionMaps[i]->name);
      buf[strlen(buf) - 4] = 0;
      strcat(buf, " );");
      Console->evaluate(buf, false);
   }
}

namespace SimGui
{

// 0x53a3cc (slot 28): the "edit IRC server" dialog was accepted: store the entry in the server list
Int32 OptionsDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   switch (dialogGui->getTag())
   {
   case 0x1add0:
      if (message != 0x1adb1)
         break;
      for (const char *p = Console->getVariable("$IRCMsg::EditServer"); *p; p++)
      {
         if (!isalnum(*p) && *p != '.' && *p != '-' && *p != '_')
            return 0;
      }
      SimGui::GuiIRCServerFancyList *list = (SimGui::GuiIRCServerFancyList *) canvas->getContentControl()->findControlWithTag(0x2316a);
      if (Console->getBoolVariable("$IRCMsg::Editing", false) == true)
         list->deleteSelected();
      list->addServer(Console->getVariable("$IRCMsg::EditServer"), Console->getVariable("$IRCMsg::EditPort"));
      list->selectServer(Console->getVariable("$IRCMsg::EditServer"));
      ((ActiveCtrl *) list)->onAction();
   }
   return 0;
}

// 0x53a4ac: remember the four option combos' selections (restored when the screen is shown again)
void OptionsDelegate::saveOptionTabs()
{
   TextList_g *windowMode = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fc7d))->getArrayCtrl();
   TextList_g *fullscreenMode = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fc7e))->getArrayCtrl();
   TextList_g *fullscreenRes = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fc80))->getArrayCtrl();
   TextList_g *soundMode = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x1fd8c))->getArrayCtrl();
   Console->setVariable("$Gui::Opt::WindowMode", windowMode->getSelectedText());
   Console->setVariable("$Gui::Opt::FullscreenMode", fullscreenMode->getSelectedText());
   Console->setVariable("$Gui::Opt::FullscreenRes", fullscreenRes->getSelectedText());
   Console->setVariable("$Gui::Opt::SoundMode", soundMode->getSelectedText());
}

// 0x53a57c
void OptionsDelegate::loadOptionTabs()
{
   Control *windowCtrl = canvas->getContentControl()->findControlWithTag(0x1fc7d);
   TextList_g *windowList = ((SimGui::GuiComboBox *) windowCtrl)->getArrayCtrl();
   Control *fullscreenCtrl = canvas->getContentControl()->findControlWithTag(0x1fc7e);
   TextList_g *fullscreenList = ((SimGui::GuiComboBox *) fullscreenCtrl)->getArrayCtrl();
   Control *resCtrl = canvas->getContentControl()->findControlWithTag(0x1fc80);
   TextList_g *resList = ((SimGui::GuiComboBox *) resCtrl)->getArrayCtrl();
   Control *soundCtrl = canvas->getContentControl()->findControlWithTag(0x1fd8c);
   TextList_g *soundList = ((SimGui::GuiComboBox *) soundCtrl)->getArrayCtrl();
   int index = windowList->findEntry(Console->getVariable("$Gui::Opt::WindowMode"));
   if (index >= 0)
   {
      windowList->setSelected(index);
      ((SimGui::GuiComboBox *) windowCtrl)->updateFromArrayCtrl();
   }
   index = fullscreenList->findEntry(Console->getVariable("$Gui::Opt::FullscreenMode"));
   if (index >= 0)
   {
      fullscreenList->setSelected(index);
      ((SimGui::GuiComboBox *) fullscreenCtrl)->updateFromArrayCtrl();
   }
   loadResolutions();
   saveFullscreenDevice();
   index = resList->findEntry(Console->getVariable("$Gui::Opt::FullscreenRes"));
   if (index >= 0)
   {
      resList->setSelected(index);
      ((SimGui::GuiComboBox *) resCtrl)->updateFromArrayCtrl();
   }
   saveResolution();
   index = soundList->findEntry(Console->getVariable("$Gui::Opt::SoundMode"));
   if (index >= 0)
   {
      soundList->setSelected(index);
      ((SimGui::GuiComboBox *) soundCtrl)->updateFromArrayCtrl();
   }
}

// 0x53a6e4
void OptionsDelegate::clearOptionTabs()
{
   Console->setVariable("$Gui::Opt::WindowMode", "");
   Console->setVariable("$Gui::Opt::FullscreenMode", "");
   Console->setVariable("$Gui::Opt::FullscreenRes", "");
   Console->setVariable("$Gui::Opt::SoundMode", "");
}
};

// 0x53a738: run the $Hardware::3D::Callback<n> of the card named `name` and make it the $pref::3DCardType
void apply3DCard(const char *name)
{
   char buf[256];
   if (name)
   {
      int i = 1;
      sprintf(buf, "$Hardware::3D::Type%d", i);
      const char *found = Console->getVariable(buf);
      while (found && *found)
      {
         if (!stricmp(name, found))
         {
            sprintf(buf, "$Hardware::3D::Callback%d", i);
            const char *callback = Console->getVariable(buf);
            Console->evaluate(callback, true);
            break;
         }
         i++;
         sprintf(buf, "$Hardware::3D::Type%d", i);
         found = Console->getVariable(buf);
      }
      if (found && *found)
         Console->setVariable("$pref::3DCardType", found);
      else
         Console->setVariable("$pref::3DCardType", SimTagDictionary::getString(0x1ff53));
   }
}
