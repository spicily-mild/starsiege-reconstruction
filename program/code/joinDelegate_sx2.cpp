// Reconstruction (retail 1.000), PART sx2 of joinDelegate.cpp: z1 (AddressBook load/save, ctor, onAdd, onRemove, setupConnectionCombo) + showList + updateButtons (0x535b58-0x5366xx). See joinDelegate.cpp.
// showList: the local `servers` stays in a stack slot in retail; the plain spelling reproduces it (the earlier `volatile` stand-in was not needed: the 99.2% came from other lines).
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

// 0x536214: switches the shown list (0 IP, 1 modem, 3 IPX). Without useKind the kind is read from the combo box. The entries of the
// list left are first merged into the address book, then the new list is filled from the book.
void JoinDelegate::showList(bool useKind, int newKind)
{
   int oldKind = kind;
   if (useKind)
      kind = newKind;
   else
   {
      SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x230f1);
      SimGui::GuiComboTextList *list = combo->getArrayCtrl();
      kind = 4;
      if (list->getSelectedIndex() < 0)
         return;
      unsigned tag = (unsigned) list->getSelectedData();
      switch (tag)
      {
         case 0: case 1: case 2: case 3:
            kind = tag;
      }
   }
   if (oldKind == kind)
      return;
   int i;
   GameInfoVec *sv;
   Control *content = canvas->getContentControl();
   GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
   GuiServerScrollList *serversScroll = dynamic_cast<GuiServerScrollList *>(content->findControlWithTag(0x230f2));
   GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(content->findControlWithTag(0x230f5));
   GuiPhoneScrollList *phonesScroll = dynamic_cast<GuiPhoneScrollList *>(content->findControlWithTag(0x230f4));
   if (!servers)
      return;
   switch (oldKind)
   {
      case 0:
      case 3:
      {
         sv = &servers->servers;
         for (i = 0; i < sv->count; i++)
         {
            book.add(sv->items[i]->serverName, sv->items[i]->address, sv->items[i]->b5e, true);
         }
         serversScroll->setVisible(false);
         break;
      }
      case 1:
         for (i = 0; i < phones->phones.count; i++)
            book.add(phones->phones.items[i].name, phones->phones.items[i].number, false, true);
         phonesScroll->setVisible(false);
         break;
   }
   switch (kind)
   {
      case 0:
         servers->clear();
         for (i = 0; i < book.ip.size(); i++)
            servers->addAddress(book.ip[i].name, book.ip[i].address, book.ip[i].favorite);
         serversScroll->setVisible(true);
         if (servers->servers.count == 0)
            pollMaster();
         break;
      case 3:
         servers->clear();
         for (i = 0; i < book.ipx.size(); i++)
            servers->addAddress(book.ipx[i].name, book.ipx[i].address, book.ipx[i].favorite);
         serversScroll->setVisible(true);
         if (servers->servers.count == 0)
            pollMaster();
         break;
      case 1:
         phones->clear();
         for (i = 0; i < book.modem.size(); i++)
            phones->addPhone(book.modem[i].name, book.modem[i].address);
         phonesScroll->setVisible(true);
         break;
   }
}

// 0x536514: enables / shows the buttons that belong to the shown list and the selection
void JoinDelegate::updateButtons()
{
   Control *content = canvas->getContentControl();
   if (content->getTag() != 0x1fc83)
      return;
   GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
   GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(content->findControlWithTag(0x230f5));
   bool enable;
   bool canEdit = false;
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      switch (kind)
      {
         case 0:
         case 3:
            enable = servers->selectedRow >= 0;
            canEdit = servers->numRows > 0;
            break;
         case 1:
            enable = phones->selectedRow >= 0;
            canEdit = phones->numRows > 0;
            break;
         case 2:
            enable = true;
            break;
      }
   }
   ActiveCtrl *ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f6);
   ctrl->active = enable;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f7);
   ctrl->setVisible(kind != 2);
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f9);
   ctrl->setVisible(kind == 1);
   ctrl->active = enable;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230f8);
   ctrl->setVisible(kind != 2);
   ctrl->active = enable;
   ctrl->setUpdate();
   bool listKind = kind == 3 || kind == 0;
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230fa);
   ctrl->setVisible(listKind);
   ctrl->active = enable;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230fc);
   ctrl->setVisible(listKind);
   ctrl->active = canEdit;
   ctrl->setUpdate();
   ctrl = (ActiveCtrl *) content->findControlWithTag(0x230fd);
   ctrl->setVisible(listKind);
   ctrl->setUpdate();
}

}
