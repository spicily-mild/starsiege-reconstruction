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

// 0x6f4bc4 is Redbook::desiredVolume (redbook.cpp data: 0x6f4bc0 originalVolume, 0x6f4bc4 desiredVolume; was gCDVolumeBias, a stand-in name that
// stayed unresolved at the relink); it is protected, so a derived view makes it reachable (no code of its own).
struct RedbookAccess_g : public Redbook
{
   static float original() { return desiredVolume; }
};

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

// 0x53abc8 (slot 23): command-line join; with no input for $pref::RecPlayTimeOut seconds, queue the idle recording
void MainMenuDelegate::preRender()
{
   if (Console->getBoolVariable("$CmdLineJoin", false))
   {
      Console->setBoolVariable("$CmdLineJoin", false);
      Console->evaluate("joinServer($CmdLineJoinAddr, $CmdLineJoinPassword);", true);
      return;
   }
   if (!((CanvasView_g *) canvas)->cursorOn)
      Console->evaluate("clientCursorOn();", true);
   if (!recordings)
      return;
   if (gConsoleHooked)
   {
      if (!SimGame::get()->getConsole()->active())
      {
         if (!(mouse != ((CanvasView_g *) canvas)->getCursorPos()))
            goto idle;
      }
   }
   lastTime = manager->getCurrentTime();
   mouse = ((CanvasView_g *) canvas)->getCursorPos();
idle:
   float t = manager->getCurrentTime();
   float elapsed = t - lastTime;
   if (elapsed > timeOut)
      SimTimeEvent::post(this, (float) manager->getCurrentTime() + 0.01f);
}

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

// 0x53b13c
bool MainMenuDelegate::onSimMessageEvent(const SimMessageEvent *event)
{
   Console->setIntVariable("$IRCMsg::ConnectMsg", event->message);
   return true;
}

// 0x53b154
bool MainMenuDelegate::onSimTimeEvent()
{
   cdInfo.flag = false;
   Console->setBoolVariable("$Gui::PlayRecImm", true);
   canvas->onMessage(0, 0x186b5);
   return true;
}

// 0x53b188 (slot 8; copied from the twin MainMenuDelegate_g_53b188)
bool MainMenuDelegate::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x401: return onSimMessageEvent((const SimMessageEvent *) event);
      case 0x400: return onSimTimeEvent();
   }
   return SimObject::processEvent(event);
}

// 0x53b1a8: a launch button was pressed; false when another launch is already running or the mode is masked out
bool MainMenuDelegate::beginLaunch(BitSet32 mode)
{
   cdInfo.f0 = mode;
   if (mode & cdInfo.type)
      return true;
   if (cdInfo.flag)
      return false;
   cdInfo.flag = true;
   Redbook *cd = getRedbookObj();
   if (cd)
      cd->close();
   switch (cdInfo.f0)
   {
   case 1:
      canvas->onMessage(0, 0x1add7);
      break;
   case 2:
      canvas->onMessage(0, 0x1add6);
      break;
   case 3:
   default:
      canvas->onMessage(0, 0x1add8);
      break;
   }
   return false;
}

}
