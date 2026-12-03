// Reconstruction (retail 1.000), PART x5 of joinDelegate.cpp (pickServer 740 763). See joinDelegate.cpp.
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

// 0x536eac: copies the selected server's record into the delegate and shows its info dialog
void JoinDelegate::pickServer()
{
   GuiServerList *servers = dynamic_cast<GuiServerList *>(canvas->getContentControl()->findControlWithTag(0x230f3));
   if (servers)
   {
      info = *servers->servers.items[servers->selectedRow];
      Console->setVariable("GameInfo::HostName", info.serverName);
      Console->setVariable("GameInfo::Version", info.version);
      if (info.match && info.valid)
      {
         Console->setIntVariable("GameInfo::SpawnLimit", info.spawnLimit);
         Console->setIntVariable("GameInfo::FragLimit", info.fragLimit);
         Console->setIntVariable("GameInfo::TimeLimit", info.timeLimit);
      }
      else
      {
         Console->setVariable("GameInfo::SpawnLimit", "");
         Console->setVariable("GameInfo::FragLimit", "");
         Console->setVariable("GameInfo::TimeLimit", "");
      }
      canvas->onMessage(this, 0x1adb6);
   }
}

}
