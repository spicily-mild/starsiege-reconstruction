// Reconstruction (retail 1.000), Starsiege-only: SimGui::OptionsDelegate, part 2 of optionsDelegate.cpp: retail 0x539c88-0x53a068 (loadSoundSystems,
// saveSoundSystem, loadResolutions). Data in two pieces (two-piece _DATA device, docs/DELINK.md): the function-local statics 0x6e3d3c-0x6e3d7c, then
// its literals in the pool. Cut out of the whole-file draft optionsDelegate.cpp (bounds and evidence there).
#include "optionsDelegate_p.h"

namespace SimGui
{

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

};
