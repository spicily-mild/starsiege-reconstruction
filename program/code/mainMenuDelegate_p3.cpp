// Reconstruction (retail 1.000), Starsiege-only: SimGui::MainMenuDelegate, part 3 of mainMenuDelegate.cpp: retail 0x53b13c-0x53b237 (onSimMessageEvent, onSimTimeEvent, processEvent, beginLaunch) (bounds and evidence in mainMenuDelegate.cpp).
#include "mainMenuDelegate_p.h"
#include "netStats_p.h"      // struct CDInfo cdInfo (0x71d394): the launch check 0x53b1a8 and selectTab use it
// real names of other files' functions (the private header still carries the first-draft stand-in names; its edit waits for the check lock):
extern void flushSearchPath(const char *path);   // 0x460e10 (inputConfigDelegate_p.h; the main menu passes "multiplayer")
extern void hudSetMode(bool a, bool b);          // 0x509350 (hudManager_p.h)
extern Redbook *getRedbookObj();                 // 0x55aa48 (guiButton_p.h)

namespace SimGui
{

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
