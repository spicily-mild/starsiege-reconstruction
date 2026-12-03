// Reconstruction (retail 1.000), PART x7 of joinDelegate.cpp. See joinDelegate.cpp.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "simBase.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"
#include "streamio.h"
#include "simGuiTextEdit.h"
#include "joinDelegate_p.h"

// ---- AddressBook ------------------------------------------------------------------------------------------------------------


extern bool gInJoinScreen;               // 0x713dd4 (BSS of another file; GUESS 0.2): set while the join screen is on
extern char versionString[];             // 0x6c3b9c (esCSDelegate.cpp)
extern void startShellMusic();           // 0x55ac00 (as in optionsDelegate.cpp; GUESS name)

bool statusBlink = false;
float lastBlinkTime = 0.0f;
namespace SimGui
{

// 0x536870 (slot 23, Delegate::preRender): runs a delayed join, blinks the status line and shows the number of pending pings
void JoinDelegate::preRender()
{
   char text[256];
   if (Console->getBoolVariable("$Gui::DelayedJoin", false))
   {
      Console->setBoolVariable("$Gui::DelayedJoin", false);
      joinSelected();
   }
   else
   {
      if (manager->getCurrentTime() - lastBlinkTime > 0.15f)
      {
         statusBlink = !statusBlink;
         lastBlinkTime = manager->getCurrentTime();
      }
      Control *content = canvas->getContentControl();
      SimpleText *status = dynamic_cast<SimpleText *>(content->findControlWithTag(0x1fd7e));
      if (status)
      {
         status->setFont(statusBlink ? 0x24e03 : 0x24e02);
         if (kind != 0 && kind != 3)
            status->setText("");
         else
         {
            Net::CSDelegate *cDel = (Net::CSDelegate *) manager->findObject("cDel");
            int pending = ((CDelPeek *) cDel)->pending();
            if (pending == 0)
            {
               status->setText("");
               GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
               if (servers)
               {
                  for (int i = 0; i < servers->servers.count; i++)
                  {
                     if (servers->servers.items[i]->b5f)
                     {
                        servers->servers.items[i]->b5f = false;
                        servers->servers.items[i]->b60 = true;
                        servers->setUpdate();
                     }
                  }
               }
            }
            else
            {
               sprintf(text, SimTagDictionary::getString(manager, 0x1fd7e), pending);
               status->setText(text);
            }
         }
         status->setUpdate();
      }
   }
}

}
