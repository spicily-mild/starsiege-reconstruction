// Reconstruction (retail 1.000), PART x2 of joinDelegate.cpp (onAdd..setupConnectionCombo 335 382). See joinDelegate.cpp.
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

// 0x536080
bool JoinDelegate::onAdd()
{
   gInJoinScreen = true;
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   Console->evaluate("purgeResources();", false, 0, 0);
   Console->evaluate("loadPlayerPref();", false, 0, 0);
   book.load();
   Console->setBoolVariable("$Gui::DelayedJoin", false);
   return true;
}

// 0x536104
void JoinDelegate::onRemove()
{
   gInJoinScreen = false;
   book.saveDefault();
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false, 0, 0);
   Parent::onRemove();
}

// 0x536134: fills the connection type combo box (IP / IPX when the client delegate has the transport) and selects the saved type
void JoinDelegate::setupConnectionCombo()
{
   char unused[256];
   Control *content = canvas->getContentControl();
   SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) content->findControlWithTag(0x230f1);
   SimGui::GuiComboTextList *list = combo->getArrayCtrl();
   ESCSDelegate *cDel = (ESCSDelegate *) manager->findObject("cDel");
   if (cDel->findTransport("IP"))
   {
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc64));
      list->setLastEntryData((void *) 0);
   }
   if (cDel->findTransport("IPX"))
   {
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc68));
      list->setLastEntryData((void *) 3);
   }
   int index = list->findEntry(Console->getVariable("$client::ConnectionType"));
   if (index < 0)
      index = 0;
   list->setSelected(index);
   combo->updateFromArrayCtrl();
   showList(false, 4);
}

}
