// Reconstruction (retail 1.000), Starsiege-only: SimGui::MainMenuDelegate, part 2 of mainMenuDelegate.cpp: retail 0x53ad88-0x53afb3 (onNewContentControl) (bounds and evidence in mainMenuDelegate.cpp).
#include "mainMenuDelegate_p.h"
#include "netStats_p.h"      // struct CDInfo cdInfo (0x71d394): the launch check 0x53b1a8 and selectTab use it
// real names of other files' functions (the private header still carries the first-draft stand-in names; its edit waits for the check lock):
extern void flushSearchPath(const char *path);   // 0x460e10 (inputConfigDelegate_p.h; the main menu passes "multiplayer")
extern void hudSetMode(bool a, bool b);          // 0x509350 (hudManager_p.h)
extern Redbook *getRedbookObj();                 // 0x55aa48 (guiButton_p.h)

// 0x6f4bc4 is Redbook::desiredVolume (redbook.cpp data: 0x6f4bc0 originalVolume, 0x6f4bc4 desiredVolume; was gCDVolumeBias, a stand-in name that
// stayed unresolved at the relink); it is protected, so a derived view makes it reachable (no code of its own).
struct RedbookAccess_g : public Redbook
{
   static float original() { return desiredVolume; }
};

namespace SimGui
{

// 0x53ad88 (slot 29): the main menu became the content control
void MainMenuDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   shown = true;
   startShellMusic();
   Console->setIntVariable("$IRCMsg::ConnectMsg", 0);
   selectTab(Console->getIntVariable("$Gui::MainMenuTab", 0x22ab1));
   Console->setVariable("$Client::DropPoint", "");
   Console->setVariable("recorderFileName", "");
   Console->setBoolVariable("Gui::LoadingFromJoin", false);
   hudSetMode(false, false);
   if (Console->getBoolVariable("$Gui::DefaultPrefsInit", false))
   {
      Console->setBoolVariable("$Gui::DefaultPrefsInit", false);
      int speed = Console->getIntVariable("$Gui::DefaultPrefsSpeed", 0);
      int hz = Console->getIntVariable("$Gui::DefaultPrefsHz", 0);
      bool compat = Console->getBoolVariable("$Gui::DefaultPrefsCompat", false);
      const char *what = SimTagDictionary::getString(manager, compat ? 0x1fdcc : 0x1fdcd);
      char buf[512];
      sprintf(buf, SimTagDictionary::getString(manager, 0x1fc60), what, speed, hz);
      Console->setVariable("Dlg::Status", buf);
      canvas->onMessage(this, 0x1adb3);
   }
   const char *volume = Console->getVariable("$pref::CDAudioVolume");
   Redbook *cd = getRedbookObj();
   if (cd)
   {
      if (!volume || !*volume)
         Console->setFloatVariable("$pref::CDAudioVolume", 1.0f - RedbookAccess_g::original());
      cd->setVolume(1.0f - Console->getFloatVariable("$pref::CDAudioVolume", 0.5f));
   }
   Control *campaign = canvas->getContentControl()->findControlWithTag(0x1fd6b);
   if (campaign)
   {
      ((ActiveCtrl *) campaign)->active = false;
      WIN32_FIND_DATA fd;
      HANDLE h = FindFirstFile("campaign\\*", &fd);
      if (h != INVALID_HANDLE_VALUE)
      {
         do
         {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != '.')
            {
               ((ActiveCtrl *) campaign)->active = true;
               break;
            }
         } while (FindNextFile(h, &fd));
         FindClose(h);
      }
   }
}

}
