// Reconstruction (retail 1.000), PART x8 of joinDelegate.cpp. See joinDelegate.cpp.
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

// 0x536ce8: starts the join: asks for the password first when the server has one
void JoinDelegate::joinSelected()
{
   saveConnectionType();
   if (needsPassword)
   {
      passwordPending = true;
      Console->setVariable("$Dlg::Password", SimTagDictionary::getString(manager, 0x1fd5d));
      canvas->onMessage(0, 0x1adb5);
      return;
   }
   if (hasPassword)
   {
      passwordPending = true;
      Console->setVariable("$Dlg::Password", SimTagDictionary::getString(manager, 0x1fd5e));
      canvas->onMessage(0, 0x1adb5);
      return;
   }
   showList(true, 4);
   Console->evaluate("joinServer($client::ConnectTo, \"\", \"Join.gui\");", true, 0, 0);
}

}
