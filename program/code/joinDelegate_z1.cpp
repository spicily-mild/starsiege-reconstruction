// Reconstruction (retail 1.000), PART z1 (x1 + ctor + x2) of joinDelegate.cpp: AddressBook::load, saveDefault, save (0x535b58-0x535f74). See joinDelegate.cpp.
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


// 0x535b58: reloads the book from the script addrbook.cs (it sets $addrbook::nameN/addressN/favoriteN) (name GUESS 0.4)
void SimGui::AddressBook::load()
{
   clearAll();
   Console->evaluate("deleteVariables(\"$addrbook::name*\");", true, 0, 0);
   Console->evaluate("deleteVariables(\"$addrbook::address*\");", true, 0, 0);
   Console->evaluate("deleteVariables(\"$addrbook::favorite*\");", true, 0, 0);
   Console->evaluate("purgeResources();", true, 0, 0);
   Console->evaluate("exec(\"addrbook.cs\");", false, 0, 0);
   char var[32];
   const char *name, *address;
   bool hasFavorite, favorite;
   for (int i = 0; ; i++)
   {
      sprintf(var, "$addrbook::name%d", i);
      name = Console->getVariable(var);
      sprintf(var, "$addrbook::address%d", i);
      address = Console->getVariable(var);
      sprintf(var, "$addrbook::favorite%d", i);
      hasFavorite = Console->getVariable(var) != 0;
      favorite = Console->getBoolVariable(var, false);
      if (!*name || !*address || !hasFavorite)
         break;
      add(name, address, favorite, true);
   }
}

// 0x535c84 (name GUESS 0.3)
void SimGui::AddressBook::saveDefault()
{
   save("addrBook.cs", true);
}

// 0x535c94: writes the book as an addrbook.cs script (the variables $addrbook::nameN/addressN/favoriteN, then export) and makes the
// console search path current again; only the favorites when onlyFavorites is set (name GUESS 0.4)
void SimGui::AddressBook::save(const char *file, bool onlyFavorites)
{
   Console->evaluate("deleteVariables(\"$addrbook::name*\");", true, 0, 0);
   Console->evaluate("deleteVariables(\"$addrbook::address*\");", true, 0, 0);
   Console->evaluate("deleteVariables(\"$addrbook::favorite*\");", true, 0, 0);
   Console->evaluate("purgeResources();", true, 0, 0);
   char var[32];
   int n = 0;
   for (int i = 0; i < ip.size(); i++)
   {
      if (ip[i].favorite || !onlyFavorites)
      {
         sprintf(var, "$addrbook::name%d", n);
         Console->setVariable(var, ip[i].name ? ip[i].name : "Unkown");
         sprintf(var, "$addrbook::address%d", n);
         Console->setVariable(var, ip[i].address);
         sprintf(var, "$addrbook::favorite%d", n);
         Console->setBoolVariable(var, ip[i].favorite);
         n++;
      }
   }
   for (int i = 0; i < modem.size(); i++)
   {
      if (modem[i].favorite || !onlyFavorites)
      {
         sprintf(var, "$addrbook::name%d", n);
         Console->setVariable(var, modem[i].name ? modem[i].name : "Unkown");
         sprintf(var, "$addrbook::address%d", n);
         Console->setVariable(var, modem[i].address);
         sprintf(var, "$addrbook::favorite%d", n);
         Console->setBoolVariable(var, modem[i].favorite);
         n++;
      }
   }
   for (int i = 0; i < ipx.size(); i++)
   {
      if (ipx[i].favorite || !onlyFavorites)
      {
         sprintf(var, "$addrbook::name%d", n);
         Console->setVariable(var, ipx[i].name ? ipx[i].name : "Unkown");
         sprintf(var, "$addrbook::address%d", n);
         Console->setVariable(var, ipx[i].address);
         sprintf(var, "$addrbook::favorite%d", n);
         Console->setBoolVariable(var, ipx[i].favorite);
         n++;
      }
   }
   DeleteFileA(file);
   Console->evaluatef("export(\"$addrbook::*\",\"%s\");", file);
   SimGame::get()->setDefaultSearchPath(Console->getVariable("$consoleWorld::defaultSearchPath"), 0);
}

extern bool gInJoinScreen;               // 0x713dd4 (BSS of another file; GUESS 0.2): set while the join screen is on
extern char versionString[];             // 0x6c3b9c (esCSDelegate.cpp)
extern void startShellMusic();           // 0x55ac00 (as in optionsDelegate.cpp; GUESS name)

namespace SimGui
{

// 0x535f74 (C30: emits vtables and the thunk 0x537ea0)
JoinDelegate::JoinDelegate()
{
   kind = 4;
   id = 0x281;
}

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
