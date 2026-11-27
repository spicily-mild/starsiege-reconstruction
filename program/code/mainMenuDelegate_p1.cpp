// Reconstruction (retail 1.000), Starsiege-only: SimGui::MainMenuDelegate, part 1 of mainMenuDelegate.cpp: retail 0x53a82c-0x53abc7 (onMessage, selectTab, onAdd) (bounds and evidence in mainMenuDelegate.cpp).
// Reconstruction (retail 1.000), Starsiege-only: SimGui::MainMenuDelegate, the delegate of the main menu (Multiplayer / Campaign / Quit tabs,
// keymap loading, idle recording demo). Names are GUESSES (RTTI "SimGui::MainMenuDelegate" verified; Tribes has a 60-line MainMenuDelegate in
// dlgMainMenu.cpp, retail's code is a different 4 KB file: not a back-port).
// Bounds (evidence, decided from the code and the data; the brief's "file, at least" 0x53a82c-0x53b8fc is TWO 1999 files):
//  * file 1 (this one) starts at 0x53a82c, right after the OptionsDelegate Responder thunk 0x53a824 (the end of optionsDelegate.cpp). It has NO
//    constructor, vtable or Persistent block here (the MainMenuDelegate vtable is 0x6e19e0, out of line): only members. Its data starts at
//    0x6e4acc with the three-entry tab array of selectTab 0x53aa24 (initialised static data, first), then the header literals ".dtb" ".dtf"
//    ".sae" (simAction.h / grdBlock.h / grdFile.h default arguments, C38), then the literals in code order up to "$Gui::PlayRecImm" (0x6e4dec,
//    ends 0x6e4dfd, padded to 0x6e4e00).
//  * file 2 starts at 0x53b32c with the SimGui::PlayDelegate constructor (first vtable user; the thunk 0x53b364 follows), has its two static
//    words at 0x6e4e00 / 0x6e4e04 and ITS OWN ".sae" ".dtb" ".dtf" (0x6e4e08: a second copy in another order = another translation unit),
//    the PlayDelegate vtable 0x6e4fa4 and the Responder table 0x6e5034; it ends with the Responder thunk 0x53b96c (see mainMenuDelegate_p9.cpp).
// Verified in-file: 0x53b188 is the twin recon/twins/int/code/MainMenuDelegate_g_53b188.cpp (processEvent): its code is copied here.
#include "grdBlock.h"          // for their literals only (C38): retail order ".dtb" ".dtf" ".sae"
#include "grdFile.h"
#include "simAction.h"
#include "mainMenuDelegate_p.h"
#include "netStats_p.h"      // struct CDInfo cdInfo (0x71d394): the launch check 0x53b1a8 and selectTab use it
// real names of other files' functions (the private header still carries the first-draft stand-in names; its edit waits for the check lock):
extern void flushSearchPath(const char *path);   // 0x460e10 (inputConfigDelegate_p.h; the main menu passes "multiplayer")
extern void hudSetMode(bool a, bool b);          // 0x509350 (hudManager_p.h)
extern Redbook *getRedbookObj();                 // 0x55aa48 (guiButton_p.h)

namespace SimGui
{

// 0x53a82c (slot 32, the Responder::onMessage override): the buttons of the main menu
DWORD MainMenuDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x1fee4:
      if (beginLaunch(1))
         canvas->onMessage(0, 0x186c4);
      return msg;
   case 0x186c1:
      if (!beginLaunch(3))
         return msg;
      break;
   case 0x1fc3a:
      selectTab(0x22ab1);
      break;
   case 0x1fcea:
      if (beginLaunch(3))
      {
         flushSearchPath("multiplayer");
         selectTab(0x22ab2);
      }
      return msg;
   case 0x1fcec:
      if (beginLaunch(2))
         selectTab(0x22ab3);
      return msg;
   case 0x1fd0f:
      Console->setBoolVariable("$Gui::LoadGame", true);
      canvas->onMessage(0, 0x186b9);
      break;
   case 0x1d4c1:
      {
      GWCanvas *simCanvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
      if (simCanvas)
      {
         Console->setBoolVariable("$pref::GWC::SIM_IS_FULLSCREEN", simCanvas->isFullScreen());
         GFXDevice *dev = ((GWCanvasView_g *) simCanvas)->fullscreenDevice;
         if (dev)
            Console->setVariable("$pref::GWC::SIM_FS_DEVICE", simCanvas->getDeviceName(dev->getDeviceId()));
      }
      Console->evaluate("saveDefaultPrefs();", false);
      }
      break;
   }
   return Parent::onMessage(sender, msg);
}

// 0x53aa24: show the page of one main-menu tab (and hide the others)
void MainMenuDelegate::selectTab(int tag)
{
   static int tabTags[3] = { 0x22ab1, 0x22ab2, 0x22ab3 };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 3; i++)
   {
      Control *page = content->findControlWithTag(tabTags[i]);
      if (page)
      {
         page->setVisible(tag == tabTags[i]);
         if (page->isVisible())
            Console->setIntVariable("$Gui::MainMenuTab", tag);
      }
   }
   if (tag == 0x22ab1)
      cdInfo.f0 = 0;
   canvas->resetMouse();
}

// 0x53aac8 (slot 13)
bool MainMenuDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   Console->setBoolVariable("$Gui::PlayRecImm", false);
   Console->evaluate("loadPlayerPref();", false);
   loadInputConfig();
   shown = true;
   lastTime = manager->getCurrentTime();
   mouse = ((CanvasView_g *) canvas)->getCursorPos();
   recordings = 0;
   WIN32_FIND_DATA fd;
   HANDLE h = FindFirstFile("recordings/*.rec", &fd);
   if (h != INVALID_HANDLE_VALUE)
   {
      do
         recordings++;
      while (FindNextFile(h, &fd));
   }
   timeOut = Console->getFloatVariable("$pref::RecPlayTimeOut", 287.0f);
   return true;
}

}
