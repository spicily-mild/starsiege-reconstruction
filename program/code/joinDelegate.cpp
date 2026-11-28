// Reconstruction (retail 1.000), Starsiege-only: the join-game screen, SimGui::JoinDelegate, with the address book it keeps (AddressBook, guessed name).
// Written as ONE file in retail address order (0x535400-0x537ea8); the lead's swaps lines cut it into parts at function starts (joinDelegate_pN.cpp).
// Layout and guessed names (all non-RTTI names are GUESSES, 0.2-0.5): recon/include/joinDelegate_p.h.
// Bounds (evidence, decided by joindel 2026-11-22): the file starts at 0x535400, the AddressBook constructor (a class whose three Vector<AddrEntry>
// members are built with chunk size 5): the code before it (0x53517c-0x5353f8: three list-checkbox refreshers, a Vector<T> dtor/ctor/resize triple
// 0x535314/0x535344/0x535360 and the 8-byte Responder thunk 0x5353f8 into SimGui::HostDelegate::vfunc_32) belongs to the Recruit/Host delegate's file.
// It ends at 0x537ea8: the same Vector<AddrEntry> triple (dtor 0x537db8, ctor 0x537de8, resize 0x537e04, 48/28/156 B) and the Responder thunk 0x537ea0
// (into JoinDelegate::onMessage) close the file; 0x537ea8 starts the SplashDelegate file ("defaultPrefs.cs", 0x537f68 SplashDelegate::vfunc_32).
// The class vtable (0x6e39ac, 33 slots) and its Responder vtable (0x6e3a38) follow this file's literals (0x6e33ab-0x6e39a0); slot 5 (getClass 0x52ce08)
// and slot 7 (the destructor 0x52e538) are out of line in the delegates' Persistent block, only declared here (as in optionsDelegate_p.h).
// The file's _DATA begins at 0x6e3394 with two initialised statics (the status line's blink state and time, used by preRender) followed by the header
// default-argument literals ".sae" ".dtb" ".dtf" (C38) and then the literals in function order.
// Evidence for the names: the 1999 scripts addrBook.cs / Join.gui strings ($addrbook::nameN/addressN/favoriteN), the console variables
// ($client::ConnectTo, $Gui::DelayedJoin, $Inet::MasterN, $inet::IPBroadcastN) and the control tags of the join screen (0x230f1-0x230fd).
// Compiler notes (new): an unused `char buf[256]` in setupConnectionCombo keeps retail's 256-byte frame; Borland FASTCALL pushes stack parameters in
// DECLARATION order (add(name, address, favorite, setFavorite): favorite at [ebp+0xc]); a switch over the list kind keeps the case blocks in source order.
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

// 0x535400
SimGui::AddressBook::AddressBook() : ip(5), modem(5), ipx(5)
{
}

// 0x53542c
SimGui::AddressBook::~AddressBook()
{
   clearAll();
}

// 0x535478: reads a quoted string out of a stream, one byte at a time (name GUESS 0.3); `this` unused (an old addrbook parser).
bool SimGui::AddressBook::readQuoted(StreamIO *stream, char *buf, int size)
{
   char c;
   do
   {
      if (!stream->read(1, &c))
         return false;
   } while (c != '"');
   int i = 0;
   char *p = buf;
   if (i < size - 1)
   {
      do
      {
         if (!stream->read(1, &c) || c == '"')
            break;
         *p = c;
         i++;
         p++;
      } while (i < size - 1);
   }
   buf[i] = 0;
   return true;
}

// 0x5354fc: the kind of an address from its prefix ("IP:" 0, "IPX:" 3, "MODEM:" 1, else 4)
int SimGui::AddressBook::getKind(const char *address)
{
   int len = strlen(address);
   if (len > 3 && strnicmp(address, "IP:", 3) == 0)
      return IP;
   if (len > 4 && strnicmp(address, "IPX:", 4) == 0)
      return IPX;
   if (len > 6 && strnicmp(address, "MODEM:", 6) == 0)
      return Modem;
   return Unknown;
}

// 0x535574: adds an address (or, when it is known, renames it and optionally sets its favorite flag) (name GUESS 0.4)
bool SimGui::AddressBook::add(const char *name, const char *address, bool favorite, bool setFavorite)
{
   int kind = getKind(address);
   if (kind == Unknown || kind == 2)
      return false;
   Entry *found = find(address);
   if (found)
   {
      delete [] found->name;
      found->name = name ? strnew(name) : 0;
      if (setFavorite)
         found->favorite = favorite;
      return true;
   }
   else
   {
      Entry e;
      e.name = name ? strnew(name) : 0;
      e.address = strnew(address);
      e.favorite = favorite;
      switch (kind)
      {
         case IP: ip.push_back(e); break;
         case Modem: modem.push_back(e); break;
         case IPX: ipx.push_back(e); break;
      }
   }
   return true;
}

// 0x53576c: removes the entry with this address (name GUESS 0.4)
void SimGui::AddressBook::remove(const char *address)
{
   int kind = getKind(address);
   if (kind == Unknown || kind == 2)
      return;
   int i;
   switch (kind)
   {
      case IP:
         for (i = 0; i < ip.size(); i++)
            if (strcmp(address, ip[i].address) == 0)
            {
               delete [] ip[i].address;
               delete [] ip[i].name;
               ip.erase(i);
               return;
            }
         break;
      case Modem:
         for (i = 0; i < modem.size(); i++)
            if (strcmp(address, modem[i].address) == 0)
            {
               delete [] modem[i].address;
               delete [] modem[i].name;
               modem.erase(i);
               return;
            }
         break;
      case IPX:
         for (i = 0; i < ipx.size(); i++)
            if (strcmp(address, ipx[i].address) == 0)
            {
               delete [] ipx[i].address;
               delete [] ipx[i].name;
               ipx.erase(i);
               return;
            }
         break;
   }
}

// 0x535970 (name GUESS 0.4)
void SimGui::AddressBook::clearAll()
{
   clearList(IP);
   clearList(IPX);
   clearList(Modem);
}

// 0x535998 (name GUESS 0.4)
void SimGui::AddressBook::clearList(int kind)
{
   int i;
   switch (kind)
   {
      case IP:
         for (i = 0; i < ip.size(); i++)
         {
            delete [] ip[i].address;
            delete [] ip[i].name;
         }
         ip.clear();
         break;
      case Modem:
         for (i = 0; i < modem.size(); i++)
         {
            delete [] modem[i].address;
            delete [] modem[i].name;
         }
         modem.clear();
         break;
      case IPX:
         for (i = 0; i < ipx.size(); i++)
         {
            delete [] ipx[i].address;
            delete [] ipx[i].name;
         }
         ipx.clear();
         break;
   }
}

// 0x535a44: the entry with this address, or NULL (name GUESS 0.4)
SimGui::AddressBook::Entry *SimGui::AddressBook::find(const char *address)
{
   int kind = getKind(address);
   if (kind == Unknown || kind == 2)
      return 0;
   int i;
   switch (kind)
   {
      case IP:
         for (i = 0; i < ip.size(); i++)
            if (strcmp(address, ip[i].address) == 0)
               return &ip[i];
         break;
      case Modem:
         for (i = 0; i < modem.size(); i++)
            if (strcmp(address, modem[i].address) == 0)
               return &modem[i];
         break;
      case IPX:
         for (i = 0; i < ipx.size(); i++)
            if (strcmp(address, ipx[i].address) == 0)
               return &ipx[i];
         break;
   }
   return 0;
}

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

// ---- SimGui::JoinDelegate ---------------------------------------------------------------------------------------------------

// the blinking status line's state (retail _DATA 0x6e3394 and 0x6e3398, before the file's literals; names GUESS 0.3)
bool statusBlink = false;
float lastBlinkTime = 0.0f;

namespace SimGui
{

// 0x535f74 (C30: emits the vtable, the Responder vtable and the 8-byte thunk 0x537ea0)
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
   if (!useKind)
   {
      SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x230f1);
      SimGui::GuiComboTextList *list = combo->getArrayCtrl();
      kind = 4;
      if (list->getSelectedIndex() < 0)
         return;
      unsigned tag = (unsigned) list->getSelectedData();
      if (tag < 4)
         kind = tag;
   }
   else
      kind = newKind;
   if (oldKind == kind)
      return;
   Control *content = canvas->getContentControl();
   GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
   GuiServerScrollList *serversScroll = dynamic_cast<GuiServerScrollList *>(content->findControlWithTag(0x230f2));
   GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(content->findControlWithTag(0x230f5));
   GuiPhoneScrollList *phonesScroll = dynamic_cast<GuiPhoneScrollList *>(content->findControlWithTag(0x230f4));
   if (!servers)
      return;
   int i;
   if (oldKind == 1)
   {
      for (i = 0; i < phones->phones.count; i++)
         book.add(phones->phones.items[i].name, phones->phones.items[i].number, false, true);
      phonesScroll->setVisible(false);
   }
   else if (oldKind == 0 || oldKind == 3)
   {
      for (i = 0; i < servers->servers.count; i++)
      {
         ESCSDelegate::GameInfo *g = servers->servers.items[i];
         book.add(g->serverName, g->address, g->b5e, true);
      }
      serversScroll->setVisible(false);
   }
   if (kind == 0)
   {
      servers->clear();
      for (i = 0; i < book.ip.size(); i++)
         servers->addAddress(book.ip[i].name, book.ip[i].address, book.ip[i].favorite);
      serversScroll->setVisible(true);
      if (servers->servers.count == 0)
         pollMaster();
   }
   else if (kind == 1)
   {
      phones->clear();
      for (i = 0; i < book.modem.size(); i++)
         phones->addPhone(book.modem[i].name, book.modem[i].address);
      phonesScroll->setVisible(true);
   }
   else if (kind == 3)
   {
      servers->clear();
      for (i = 0; i < book.ipx.size(); i++)
         servers->addAddress(book.ipx[i].name, book.ipx[i].address, book.ipx[i].favorite);
      serversScroll->setVisible(true);
      if (servers->servers.count == 0)
         pollMaster();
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

// 0x536758: asks the master servers ($Inet::MasterN) and the broadcast addresses for servers
void JoinDelegate::pollMaster()
{
   int i;
   const char *master;
   const char *address;
   char var[256];
   char var2[256];
   char var3[256];
   Net::CSDelegate *cDel = (Net::CSDelegate *) manager->findObject("cDel");
   if (kind == 0)
   {
      i = 1;
      do
      {
         sprintf(var, "$Inet::Master%d", i);
         master = Console->getVariable(var);
         if (master && *master)
         {
            Console->printf("Polling master server %d [%s]", i, master);
            cDel->pushPingInfoRequest(master, 0);
            break;
         }
         i++;
      } while (i < 4);
      for (i = 1; ; i++)
      {
         sprintf(var2, "$inet::IPBroadcast%d", i);
         address = Console->getVariable(var2);
         if (!address || !*address)
            break;
         cDel->pushPingInfoRequest(address, 0);
      }
   }
   else if (kind == 3)
   {
      for (int i = 1; ; i++)
      {
         sprintf(var3, "$inet::IPXBroadcast%d", i);
         address = Console->getVariable(var3);
         if (!address || !*address)
            break;
         cDel->pushPingInfoRequest(address, 0);
      }
   }
}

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

// 0x536ad0: checks the selection before a join and sets $client::ConnectTo; false (with the error dialog) when it cannot be joined
bool JoinDelegate::checkSelected()
{
   Control *content = canvas->getContentControl();
   int port;
   char buf[256];
   switch (kind)
   {
      case 1:
      case 2:
      {
         SimGui::GuiComboBox *combo = (SimGui::GuiComboBox *) content->findControlWithTag(0x230f1);
         TextList_g *list = combo->getArrayCtrl();
         port = 1;
         if (kind == 1)
         {
            sscanf(list->getSelectedText(), "%s %d", buf, &port);
            hasPassword = true;
            GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(content->findControlWithTag(0x230f5));
            Console->evaluatef("$client::ConnectTo = \"MODEM%d:%s\";", port, phones->phones.items[phones->selectedRow].number + 6);
            break;
         }
         sscanf(list->getSelectedText(), SimTagDictionary::getString(manager, 0x1fc65), &port);
         Console->evaluatef("$client::ConnectTo = \"COM%d:\";", port);
         break;
      }
      case 0:
      case 3:
      {
         GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
         int sel = servers->selectedRow;
         if (!servers->servers.items[sel]->match)
         {
            sprintf(buf, SimTagDictionary::getString(manager, 0x1fc5f), servers->servers.items[sel]->version, versionString);
            Console->setVariable("Dlg::Error", buf);
            canvas->onMessage(0, 0x1adb4);
            return false;
         }
         if (!servers->servers.items[sel]->valid)
            hasPassword = true;
         else
         {
            ESCSDelegate::GameInfo *g = servers->servers.items[sel];
            bool passworded;
            if (g->match)
               passworded = (g->flags & 1) != 0;
            else
               passworded = false;
            if (passworded)
               needsPassword = true;
         }
         Console->setVariable("$client::ConnectTo", servers->servers.items[sel]->address);
         break;
      }
   }
   return true;
}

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

// 0x536da0: removes the selected entry from the book and the list
void JoinDelegate::removeSelected()
{
   switch (kind)
   {
      case 0:
      case 3:
      {
         GuiServerList *servers = dynamic_cast<GuiServerList *>(canvas->getContentControl()->findControlWithTag(0x230f3));
         int sel = servers->selectedRow;
         if (sel >= 0)
         {
            book.remove(servers->servers.items[sel]->address);
            servers->removeAddress(servers->servers.items[sel]->address);
            servers->setUpdate();
         }
         break;
      }
      case 1:
      {
         GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(canvas->getContentControl()->findControlWithTag(0x230f5));
         int sel = phones->selectedRow;
         if (sel >= 0)
         {
            book.remove(phones->phones.items[sel].number);
            phones->removeNumber(phones->phones.items[sel].number);
         }
         break;
      }
      case 2:
      case 4:
         break;
   }
}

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

// 0x537104: the client delegate hands over a server's game info (object 0x281 is this screen)
void JoinDelegate::onGameInfo(ESCSDelegate::GameInfo *gi)
{
   Control *content = canvas->getContentControl();
   if (content->getTag() == 0x1fc83)
   {
      if (book.add(gi->serverName, gi->address, false, false) && AddressBook::getKind(gi->address) == kind)
      {
         GuiServerList *servers = dynamic_cast<GuiServerList *>(content->findControlWithTag(0x230f3));
         switch (kind)
         {
            case 0:
            case 3:
               servers->addServer(gi);
         }
      }
   }
}

// 0x53780c
void JoinDelegate::saveConnectionType()
{
   TextList_g *list = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x230f1))->getArrayCtrl();
   Console->setVariable("$client::ConnectionType", list->getSelectedText());
}

// 0x537844 (slot 27)
void JoinDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (dialogGui->getTag() == 0x1fc57)
   {
      Control *parent = dialogGui->findControlWithTag(0x23100);
      GuiPlayerScrollList *scroll = new GuiPlayerScrollList;
      scroll->position.set(0x14, 0x7e);
      scroll->extent.set(0x1b0, 0x9b);
      manager->addObject(scroll);
      parent->addObject(scroll);
   }
   if (dialogGui->getTag() == 0x1adb7)
      setupAddDialog(dialogGui);
}

// 0x537900: prepares the add / edit dialog (caption, which fields show for the shown list, the fields of the entry when editing)
void JoinDelegate::setupAddDialog(Control *dialog)
{
   SimpleText *caption = (SimpleText *) dialog->findControlWithTag(0x1fc63);
   caption->setText(SimTagDictionary::getString(manager, editMode == 0 ? 0x1fc84 : 0x1fc85));
   Control *ctrl = dialog->findControlWithTag(0x22eb0);
   ctrl->setVisible(kind == 0 || kind == 3);
   SimpleText *label = (SimpleText *) dialog->findControlWithTag(0x22eb2);
   switch (kind)
   {
      case 0: label->setText(SimTagDictionary::getString(manager, 0x1fd5a)); break;
      case 3: label->setText(SimTagDictionary::getString(manager, 0x1fd5c)); break;
      case 1: label->setText(SimTagDictionary::getString(manager, 0x1fd5b)); break;
   }
   Control *ctrl2 = dialog->findControlWithTag(0x22eb3);
   bool v;
   if (kind != 0 && kind != 3)
      v = false;
   else
      v = true;
   ctrl2->setVisible(v);
   canvas->rebuildTabList();
   if (editMode)
   {
      GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(canvas->getContentControl()->findControlWithTag(0x230f5));
      SimpleText *nameField = (SimpleText *) dialog->findControlWithTag(0x22eae);
      SimpleText *addressField = (SimpleText *) dialog->findControlWithTag(0x22eaf);
      nameField->setText(phones->phones.items[phones->selectedRow].name);
      addressField->setText(phones->phones.items[phones->selectedRow].number + 6);
   }
}

// 0x537aa4: reads the add / edit dialog's fields into the shown list and the book
void JoinDelegate::addFromDialog(Control *dialog)
{
   char name[256];
   char host[256];
   char port[256];
   char full[256];
   bool isList = false;
   ((TextEdit *) dialog->findControlWithTag(0x22eae))->getText(name);
   ((TextEdit *) dialog->findControlWithTag(0x22eaf))->getText(host);
   ((TextEdit *) dialog->findControlWithTag(0x22eb0))->getText(port);
   GuiServerList *servers = dynamic_cast<GuiServerList *>(canvas->getContentControl()->findControlWithTag(0x230f3));
   GuiPhoneList *phones = dynamic_cast<GuiPhoneList *>(canvas->getContentControl()->findControlWithTag(0x230f5));
   switch (kind)
   {
      case 0:
         sprintf(full, "IP:%s:%s", host, port);
         servers->addAddress(name, full, true);
         isList = true;
         break;
      case 3:
         sprintf(full, "IPX:%s:%s", host, port);
         servers->addAddress(name, full, true);
         isList = true;
         break;
      case 1:
      {
         sprintf(full, "MODEM:%s", host);
         if (editMode == 1)
         {
            const char *old = phones->phones.items[phones->selectedRow].number;
            book.remove(old);
            phones->removeNumber(old);
         }
         phones->addPhone(name, full);
         phones->setNumber(full);
         break;
      }
   }
   book.add(name, full, true, true);
   if (isList)
   {
      Net::CSDelegate *cDel = (Net::CSDelegate *) manager->findObject("cDel");
      for (int i = 0; i < servers->servers.count; i++)
      {
         if (strcmp(servers->servers.items[i]->address, full) == 0)
         {
            cDel->pushPingInfoRequest(servers->servers.items[i]->address, 0);
            servers->servers.items[i]->b5f = true;
            return;
         }
      }
   }
}

// 0x537d04 (slot 28)
Int32 JoinDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   char password[256];
   switch (dialogGui->getTag())
   {
      case 0x1fbf3:
         if (passwordPending)
         {
            passwordPending = false;
            if (message == 0x1adb1)
            {
               TextEdit *field = (TextEdit *) dialogGui->findControlWithTag(0x222e5);
               password[0] = 0;
               field->getText(password);
               showList(true, 4);
               Console->evaluatef("joinServer($client::ConnectTo, \"%s\", \"Join.gui\");", password);
               return 0;
            }
         }
         break;
      case 0x1adb7:
         if (message == 0x1adb1)
            addFromDialog(dialogGui);
         break;
      case 0x1adc6:
         Console->setBoolVariable("$Gui::DelayedJoin", true);
         break;
   }
   return 0;
}

// 0x537194 (slot 29): the screen's content control arrives: puts the scroll containers of the server and phone lists into it
void JoinDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (newGui)
   {
      startShellMusic();
      if (newGui->getTag() != 0x1fc83)
         showList(true, 4);
      else
      {
         kind = 4;
         if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
         {
            Control *parent = canvas->getContentControl()->findControlWithTag(0x1fc88);
            GuiServerScrollList *servers = new GuiServerScrollList;
            servers->position.set(7, 0x32);
            servers->extent.set(0x210, 0x111);
            manager->addObject(servers);
            parent->addObject(servers);
            servers->onWake();
            servers->setVisible(false);
            GuiPhoneScrollList *phones = new GuiPhoneScrollList;
            phones->position.set(7, 0x32);
            phones->extent.set(0x210, 0x111);
            manager->addObject(phones);
            parent->addObject(phones);
            phones->onWake();
            phones->setVisible(false);
         }
         setupConnectionCombo();
         updateButtons();
         canvas->rebuildTabList();
      }
   }
}

// 0x537324 (slot 32, the Responder::onMessage override): the buttons of the join screen
DWORD JoinDelegate::onMessage(SimObject *sender, DWORD msg)
{
   if (canvas->getContentControl()->getTag() != 0x1fc83)
      return Parent::onMessage(sender, msg);
   switch (msg)
   {
      case 0x230f1:
         showList(false, 4);
         break;
      case 0x230fc:
         pingAll();
         break;
      case 0x230fd:
         pollMaster();
         break;
      case 0x230f8:
         removeSelected();
         break;
      case 0x230f6:
      {
         needsPassword = false;
         hasPassword = false;
         if (checkSelected())
         {
            IRCClient *irc = (IRCClient *) manager->findObject(0x2e);
            if (!Console->getBoolVariable("$IRC::OnInSim", false))
               irc->disconnect();
            else
            {
               ESCSDelegate::GameInfo g;
               GuiServerList *servers = dynamic_cast<GuiServerList *>(canvas->getContentControl()->findControlWithTag(0x230f3));
               if (servers->selectedRow >= 0 && servers->numRows >= 0)
               {
                  if (strnicmp(Console->getVariable("$Client::ConnectTo"), "IP:", 3) == 0)
                  {
                     g = *servers->servers.items[servers->selectedRow];
                     ((IRCClientEx *) irc)->onJoinServer((g.mission && g.mission[0]) ? g.mission : "Starsiege", g.serverName,
                        Console->getVariable("$Client::ConnectTo"), !g.valid, g.match && (g.flags & 1) != 0);
                  }
               }
            }
            if (Console->getBoolVariable("$Pref::PromptToRecord", false))
               canvas->onMessage(this, 0x1adc6);
            else
               joinSelected();
         }
         break;
      }
      case 0x230fa:
         pickServer();
         break;
      case 0x230f7:
         editMode = 0;
         canvas->onMessage(this, 0x1adb7);
         return msg;
      case 0x230f9:
         editMode = 1;
         canvas->onMessage(this, 0x1adb7);
         return msg;
      case 0x186ad:
         saveConnectionType();
         showList(true, 4);
         break;
   }
   updateButtons();
   return Parent::onMessage(sender, msg);
}

};
