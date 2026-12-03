// Reconstruction (retail 1.000), PART x4 of joinDelegate.cpp (pingAll 611 623). See joinDelegate.cpp.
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

namespace SimGui
{

// 0x536a44: asks every listed server for its game info again
void JoinDelegate::pingAll()
{
   Net::CSDelegate *cDel = (Net::CSDelegate *) manager->findObject("cDel");
   Control *content = canvas->getContentControl();
   GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
   for (int i = 0; i < servers->servers.count; i++)
   {
      cDel->pushPingInfoRequest(servers->servers.items[i]->address, 0);
      servers->servers.items[i]->b5f = true;
      servers->setUpdate();
   }
}

}
