// Reconstruction (retail 1.000), Starsiege-only: SimGui::OptionsDelegate, part 5 of optionsDelegate.cpp: retail 0x53a35c-0x53a824 (execKeyMapActions, onDialogPop,
// saveOptionTabs, loadOptionTabs, clearOptionTabs, apply3DCard), data = the literals 0x6e47f4-0x6e49f0 (dword-aligned at both ends). Light header (see optionsDelegate_t.h).
// Reads the key-map list at 0x71d3d0: InputConfig::Plugin::actionMapTypes of the swapped inputConfig.cpp (view in optionsDelegate_t.h; lead 2026-11-22).
// Not included: the Responder thunk 0x53a824 (emitted with the vtable by the constructor 0x538444). Cut out of the whole-file draft optionsDelegate.cpp.
#include "optionsDelegate_t.h"

// 0x53a35c: run "newActionMap( <name> );" for every registered key map (the entry's name minus its extension, GUESS)
void execKeyMapActions()
{
   for (int i = 0; i < InputConfig::Plugin::actionMapTypes.count; i++)
   {
      char buf[256];
      sprintf(buf, "newActionMap( %s", InputConfig::Plugin::actionMapTypes.array[i]->name);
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
