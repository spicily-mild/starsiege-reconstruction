// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, the delegate of the multiplayer wait room (the lobby between
// joining and the mission: vehicle lab, player / vehicle lists, chat, ready button, kick / ban). Names are GUESSES (the RTTI name
// "SimGui::WaitRoomDelegate" is verified; the $Gui::* / $client::Vehicle variables and the tags are in the strings and 1999 scripts).
// Bounds (evidence; the brief's "file, at least" 0x53bbac-0x53f1f0 is TWO 1999 files, decided from code and data):
//  * file 1 (this one) = 0x53bb40-0x53ea50: it starts with the list-entry comparator 0x53bb40 (a code address passed to the sort at 0x55ced4
//    by 0x53cd00; called from nowhere else, so it belongs to this file; before it 0x53bb18/0x53bb24 are the DedicatedDelegate thunks of the
//    previous file), then the WaitRoomDelegate constructor 0x53bbac (first vtable user). Its data starts at 0x6e50d4 with the three static
//    tab-tag tables of 0x53c500 / 0x53c55c (the previous file's data ends at 0x6e50d0) with no ".sae" in front: the light header
//    waitRoomDelegate_p.h avoids simAction.h (optionsDelegate_t.h, wave 1 lesson).
//  * it ends with the two Vector<T> instance groups 0x53e860-0x53e9ac (Vector<char> 48/28/32/148 B and Vector<ListEntry> 48/28/156 B: the
//    last-used text buffers of 0x53cd00 / 0x53e1ec) and the Responder thunk 0x53ea48 (8 B, in the Responder table 0x6e5538 that closes the
//    data at 0x6e5578). 0x53ea50 starts RecPlayerDelegate (recPlayerDelegate.cpp), whose first literals are ".dtb .dtf .sae".
// Class layout: waitRoomDelegate_p.h (RTTI 140 B). Slot 5 (getClass 0x52ce38) and slot 7 (destructor 0x424090) are out of line in the
// Persistent blocks (other file): only declared.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" in front of the literal pool (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "waitRoomDelegate_p.h"
#include "tVector.h"

namespace SimGui
{
void appendHeader(WaitRoomDelegate *self, int which, Vector<char> *text);                 // 0x53dc00 (a member in retail: `this` is the first argument)
void appendRow(WaitRoomDelegate *self, Vector<char> *text, ListEntry entry);               // 0x53dcf4
};

// 0x53bb40: sort order of the list entries (by name, entries without a name first); the sort call passes it as a code address
int _USERENTRY compareEntries(const void *a, const void *b)
{
   ListEntry x = *(const ListEntry *) a;
   ListEntry y = *(const ListEntry *) b;
   if (x.name && y.name)
      return stricmp(x.name, y.name);
   if (!x.name && !y.name)
      return 0;
   if (!x.name)
      return -1;
   return 1;
}

namespace SimGui
{

// 0x53bc08 (slot 32, the Responder::onMessage override): the buttons of the wait room
DWORD WaitRoomDelegate::onMessage(SimObject *sender, DWORD msg)
{
   Control *content = canvas->getContentControl();
   const char *error;
   PlayerManager *pm;
   switch (msg)
   {
   case 0x223c0:
      endPending = true;
      return 0;
   case 0x1fcd7:
      showTab(0x22a4d);
      break;
   case 0x1fcdd:
      showTab(0x229e9);
      break;
   case 0x1fcd9:
      showTab(0x22985);
      break;
   case 0x1fcd5:
      showTab(0x22921);
      break;
   case 0x1fcdb:
      showTab(0x226c9);
      break;
   case 0x1fe49:
      showTab(0x22b79);
      break;
   case 0x1fcd3:
      {
         Vehicle *ghost = findGhostPlayer(manager);
         if (!ghost || ghost->field210 != 0 || ghost->field430 || flag5d)
            showTab(0x2259c);
         else
         {
            dialogReturns = true;
            Console->setVariable("Dlg::Confirm", SimTagDictionary::getString(manager, 0x1fd64));
            canvas->onMessage(0, 0x1adb9);
         }
      }
      break;
   case 0x1fccb:
      {
         setButtonsEnabled(true);
         PlayerInfo_g *info = (PlayerInfo_g *) content->findControlWithTag(0x226c9);
         error = info->checkName();
         if (error)
         {
            setButtonsEnabled(false);
            Console->setVariable("Dlg::Error", error);
            canvas->onMessage(0, 0x1adb4);
            break;
         }
         VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
         if (lab->hasVehicle())
         {
            error = lab->checkValid();
            if (error)
            {
               setButtonsEnabled(false);
               Console->setVariable("Dlg::Error", error);
               canvas->onMessage(0, 0x1adb4);
               break;
            }
         }
         else
         {
            setButtonsEnabled(false);
            Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fce4));
            canvas->onMessage(0, 0x1adb4);
            break;
         }
         if (lab->getName())
            Console->setVariable("$client::Vehicle", lab->getName());
         ready = true;
         if (info->b1ad)
         {
            info->b1ad = false;
            info->dirty = true;
         }
         preRender();
         Console->setBoolVariable("$Gui::LoadedSavedVehicle", lab->isSaved());
         canvas->resetUpdateRegions();
         pm = findPlayerManager(manager);
         pm->sendReady(true);
         Console->setVariable("Gui::OnSimExit", "GuiLoadContentCtrl(simCanvas,\"WaitRoom.gui\");");
         Console->setVariable("Dlg::Exit", SimTagDictionary::getString(manager, 0x1fc6c));
      }
      break;
   case 0x1fccc:
      cancelReady();
      break;
   case 0x1fbdd:
      {
         VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
         if (!confirmed)
         {
            if (!lab->isSaved())
            {
               Console->setVariable("$Dlg::Confirm", SimTagDictionary::getString(0x1ff08));
               canvas->onMessage(0, 0x1adb9);
               return 0;
            }
         }
         confirmed = false;
         if (SimGame::get()->getWorld(SimGame::SERVER))
         {
            pm = findPlayerManager(manager);
            if (1 < pm->clientCount)
            {
               canvas->onMessage(0, 0x1adc7);
               return 0;
            }
         }
         fireMissionEnd();
         return 0;
      }
   }
   return Parent::onMessage(sender, msg);
}

// 0x53c070: leave the ready state
void WaitRoomDelegate::cancelReady()
{
   setButtonsEnabled(false);
   ready = false;
   findPlayerManager(manager)->sendReady(false);
}

// 0x53c0c0: the mission is ending: leave the wait room (run the exit callbacks, save the player prefs, tell the canvas)
void WaitRoomDelegate::fireMissionEnd()
{
   SessionObject_g *session = (SessionObject_g *) manager->findObject(0x27c);
   canvas->flag33d = false;
   if (SimGame::get()->getWorld(SimGame::SERVER))
   {
      Console->executef(1, "focusServer");
      Console->executef(1, "onMissionEnd");
      Console->executef(1, "focusClient");
   }
   VehicleLab_g *lab = (VehicleLab_g *) canvas->getContentControl()->findControlWithTag(0x2259c);
   if (lab->getName())
      Console->setVariable("$client::Vehicle", lab->getName());
   if (session->flag54 || session->info->mode != 3)
      Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false);
   const char *onExit = Console->getVariable("Gui::OnGameExit");
   int message = Console->getIntVariable("Gui::OnExitWaitRoom", 0x186ad);
   Console->evaluate(onExit, false);
   canvas->onMessage(this, message);
}

// 0x53c204: refresh the Ready / Launch buttons from the ghosting state
void WaitRoomDelegate::updateButtons()
{
   Control *content = canvas->getContentControl();
   bool waiting = !Console->getBoolVariable("Gui::AllStaticsGhosted", false);
   if (waiting && ready)
      cancelReady();
   bool flag = gFlag_6b76b9;
   GuiLoadDisplay *display = dynamic_cast<GuiLoadDisplay *>(canvas->getContentControl()->findControlWithTag(0x1fccd));
   GuiButton *readyButton = dynamic_cast<GuiButton *>(content->findControlWithTag(0x1fccb));
   GuiButton *launchButton = dynamic_cast<GuiButton *>(content->findControlWithTag(0x1fccc));
   VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
   bool other = false;
   PlayerManager *pm = findPlayerManager(manager);
   if (pm)
      other = pm->isServerSide();
   if (display)
      display->setWaiting(waiting);
   bool wasVisible = readyButton->isVisible();
   bool wasActive = readyButton->active;
   readyButton->setVisible(!waiting);
   readyButton->active = !waiting && !ready && !lab->isModified();
   if (wasVisible != readyButton->isVisible() || wasActive != readyButton->active)
      canvas->resetMouse();
   if (!flag && !other)
   {
      readyButton->position.x = 0x1e4;
      readyButton->extent.x = 0x5b;
      readyButton->setText(SimTagDictionary::getString(manager, 0x1fccb));
   }
   else
   {
      readyButton->position.x = 0x148;
      readyButton->extent.x = 0x8d;
      readyButton->setText(SimTagDictionary::getString(manager, 0x1fd44));
   }
   wasVisible = launchButton->isVisible();
   wasActive = launchButton->active;
   launchButton->setVisible(!waiting && !flag && !other);
   launchButton->active = !waiting && ready;
   if (wasVisible != launchButton->isVisible() || wasActive != launchButton->active)
      canvas->resetMouse();
}

// 0x53c500: the message of the first visible page's tab button (the first one if none is visible)
int WaitRoomDelegate::getVisibleTabMessage()
{
   static int pageTags[7] = { 0x2259c, 0x226c9, 0x22921, 0x22985, 0x229e9, 0x22a4d, 0x22b79 };
   static int tabMessages[7] = { 0x1fcd3, 0x1fcdb, 0x1fcd5, 0x1fcd9, 0x1fcdd, 0x1fcd7, 0x1fe49 };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 7; i++)
   {
      Control *page = content->findControlWithTag(pageTags[i]);
      if (page && page->isVisible())
         return tabMessages[i];
   }
   return tabMessages[0];
}

// 0x53c55c: show one of the seven pages (tab) and lay the lower controls out for it
void WaitRoomDelegate::showTab(int tabTag)
{
   static int pageTags[7] = { 0x2259c, 0x226c9, 0x22921, 0x22985, 0x229e9, 0x22a4d, 0x22b79 };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 7; i++)
   {
      Control *page = content->findControlWithTag(pageTags[i]);
      if (page)
         page->setVisible(tabTag == pageTags[i]);
   }
   Control *panel = content->findControlWithTag(0x223b3);
   Control *log = content->findControlWithTag(0x228bd);
   if (tabTag == 0x22921)
   {
      panel->extent.y = 0xd6;
      log->position.y = 0xdf;
      log->extent.y = 0xd7;
      Control *first = content->findControlWithTag(0x1fc63);
      canvas->makeFirstResponder(first);
   }
   else
   {
      panel->extent.y = 0x152;
      log->position.y = 0x15b;
      log->extent.y = 0x5b;
   }
   if (tabTag == 0x22b79)
   {
      dynamic_cast<GuiTabCtrl *>(content->findControlWithTag(0x1fe49))->setTabState(false);
      findPlayerManager(manager)->flag4d8 = false;
   }
   if (chat)
   {
      chat->extent(log->extent.x - 0x10, log->extent.y - 0x18);
      chat->resize(chat->position, chat->extent);
   }
   content->setUpdate();
}

// 0x53c6f8 (slot 23): the per-frame update of the wait room
// preRender left (99.5%): retail has xor ecx,ecx before mov cl,[team] (zero-extended BYTE arg); tried (int)/(unsigned char)/&0xff/BYTE casts and a BYTE local: no change (maybe param type in header).
void WaitRoomDelegate::preRender()
{
   if (confirmed)
      onMessage(0, 0x1fbdd);
   else if (endPending)
      fireMissionEnd();
   else
   {
      updateButtons();
      Control *content = canvas->getContentControl();
      VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
      if (lab && lab->takeChanged())
      {
         void *data;
         int size;
         lab->getVehicleData(&data, &size);
         if (size != 0)
         {
            findPlayerManager(manager)->sendSelectVehicle(data, size);
            releaseVehicleData(data);
         }
      }
      PlayerInfo_g *info = (PlayerInfo_g *) content->findControlWithTag(0x226c9);
      if (info && info->takeChanged())
      {
         PlayerInfoRec_g rec;
         info->getInfo(&rec);
         findPlayerManager(manager)->sendPlayerInfo(rec.name, rec.squad, rec.team);
      }
   }
}

// 0x53c834 (slot 13)
bool WaitRoomDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   stopShellMusic();
   Console->evaluate("clientCursorOn();", true);
   GuiLoadDisplay *display = dynamic_cast<GuiLoadDisplay *>(canvas->getContentControl()->findControlWithTag(0x1fccd));
   if (display)
      display->setWaiting(false);
   return true;
}

// 0x53c8c8 (slot 29): the wait room screen became the content control: set up chat, vehicle lab and lists
void WaitRoomDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   SessionObject_g *session = (SessionObject_g *) manager->findObject(0x27c);
   bool dedicated;
   if (session->flag54 || session->info->mode != 3)
      dedicated = false;
   else
      dedicated = true;
   if (dedicated)
   {
      canvas->flag33d = true;
      Console->evaluate("clientCursorOff();", true);
   }
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      chat = new GuiChatRecieve;
      chat->position(8, 0xc);
      manager->addObject((SimObject *) chat);
      Control *log = newGui->findControlWithTag(0x228bd);
      log->addObject((SimObject *) chat);
      chat->onWake();
   }
   Console->evaluate("flushTextureCache();", true);
   Control *content = canvas->getContentControl();
   VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
   PlayerManager *pm = findPlayerManager(manager);
   PlayerRep_g *rep = pm->findClient(manager->getId());
   lab->setLimits(gLimit_6b76a4, gLimit_6b76ac, gLimit_6b76a8, gLimit_6b76b4, gLimit_6b76b0);
   lab->statsValid = true;
   lab->calculateStats();
   if (rep && rep->vehicleData && rep->vehicleExtra)
   {
      lab->setVehicleFromMemory((int)rep->vehicleData, rep->vehicleExtra, true);   // +0xdc is the size
      lab->setSaved(Console->getBoolVariable("$Gui::LoadedSavedVehicle", true));
   }
   else
   {
      const char *name = Console->getVariable("$client::Vehicle");
      Console->setBoolVariable("$Gui::LoadedSavedVehicle", true);
      if (name && *name)
         lab->setVehicle(name);
   }
   if (!lab->vehicle)
   {
      lab->rebuildAndSelect();
      Console->setBoolVariable("$Gui::LoadedSavedVehicle", true);
   }
   focusControl(0x1fcdb);
   lab->setTeamMode(gFlag_6b76b8);
   GuiButton *cancel = dynamic_cast<GuiButton *>(content->findControlWithTag(0x1fbdd));
   int cancelText = Console->getIntVariable("Gui::WaitRoomCancelText", 0);
   if (cancelText)
   {
      cancel->setText(SimTagDictionary::getString(manager, cancelText));
      if (cancelText == 0x1fd39)
      {
         cancel->position(0xb2, 0x1b6);
         cancel->extent.x = 0x86;
      }
      else
      {
         cancel->position(0xbf, 0x1b6);
         cancel->extent.x = 0x79;
      }
      Control *other = canvas->getContentControl()->findControlWithTag(0x1fcdd);
      other->setVisible(cancelText != 0x1fd39);
   }
   GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(content->findControlWithTag(0x1fe49));
   tab->setTabState(findPlayerManager(manager)->flag4d8);
   for (int i = 0; ; i++)
   {
      char name[256];
      sprintf(name, "$Gui::TransportActivateErr%d", i);
      const char *error = Console->getVariable(name);
      if (!error || !*error)
         break;
      Console->setVariable("Dlg::Error", error);
      canvas->onMessage(0, 0x1adb4);
   }
   Console->evaluate("deleteVariables(\"$Gui::TransportActivateErr*\");", true);
   buildLists();
   setHelpTagText(pm->motd);
}

// 0x53cd00: first call after the screen is created: make the nine TextFormat columns; then fill them from the vehicle / weapon /
// component lists (sorted by name, with the header of each group)
void WaitRoomDelegate::buildLists()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false) && !columns[0])
   {
      Control *content = canvas->getContentControl();
      Control *scroll = content->findControlWithTag(0x22b7b);
      GuiTextFormat *top = dynamic_cast<GuiTextFormat *>(content->findControlWithTag(0x22b7a));
      for (int i = 0; i < 9; i++)
      {
         GuiTextFormat *format = new GuiTextFormat;
         columns[i] = format;
         format->extent.x = top->extent.x;
         manager->addObject((SimObject *) format);
         scroll->addObject((SimObject *) columns[i]);
         columns[i]->setFont(0, 0x251e0);
         columns[i]->setFont(1, 0x251e2);
         columns[i]->setFont(2, 0x24e15);
         columns[i]->setFont(3, 0x251cb);
      }
      Vector<char> text;
      text.setSize(0x800);
      text.clear();
      Vector<ListEntry> list;
      VectorPtr<VehicleRec_g *> &vehicles = gVehicleList;
      for (int i = 0; i < vehicles.size(); i++)
      {
         if (vehicles[i]->type != 2 && vehicles[i]->available && !vehicles[i]->hidden)
         {
            ListEntry entry;
            entry.id = vehicles[i]->id;
            entry.name = SimTagDictionary::getString(vehicles[i]->nameTag);
            entry.restricted = vehicles[i]->restricted;
            if (entry.restricted && gLimit_6b76a4 != 0)
               entry.restricted = vehicles[i]->cost <= gLimit_6b76a4;
            entry.cost = vehicles[i]->cost;
            entry.kind = vehicles[i]->kind;
            list.push_back(entry);
         }
      }
      qsort(list.address(), list.size(), sizeof(ListEntry), compareEntries);
      appendHeader(this, 0, &text);
      for (int i = 0; i < list.size(); i++)
         appendRow(this, &text, list.address()[i]);
      list.clear();
      text.push_back(0);
      columns[0]->formatControlString(text.address(), columns[0]->extent.x, false, true);
      text.clear();
      for (int i = 0; i < gWeaponList.size(); i++)
      {
         if (gWeaponList[i]->id >= 100)
         {
            ListEntry entry;
            entry.id = gWeaponList[i]->id;
            entry.name = SimTagDictionary::getString(gWeaponList[i]->nameTag);
            entry.restricted = gWeaponList[i]->restricted;
            if (entry.restricted && gLimit_6b76a4 != 0)
               entry.restricted = gWeaponList[i]->cost <= gLimit_6b76a4;
            entry.cost = gWeaponList[i]->cost;
            entry.kind = gWeaponList[i]->kind;
            list.push_back(entry);
         }
      }
      qsort(list.address(), list.size(), sizeof(ListEntry), compareEntries);
      appendHeader(this, 1, &text);
      for (int i = 0; i < list.size(); i++)
         appendRow(this, &text, list.address()[i]);
      list.clear();
      text.push_back(0);
      columns[1]->formatControlString(text.address(), columns[1]->extent.x, false, true);
      text.clear();
      Vector<ListEntry> listA, listB, listC, listD, listE, listF, listG;
      for (int i = 0; i < gComponentList.size(); i++)
      {
         ListEntry entry;
         entry.id = gComponentList[i]->id;
         entry.name = SimTagDictionary::getString(gComponentList[i]->nameTag);
         entry.restricted = gComponentList[i]->restricted;
         if (entry.restricted && gLimit_6b76a4 != 0)
            entry.restricted = gComponentList[i]->cost <= gLimit_6b76a4;
         entry.cost = gComponentList[i]->cost;
         entry.kind = gComponentList[i]->kind;
         UInt32 flags = gComponentList[i]->flags;
         if (flags & 0x10)
            listA.push_back(entry);
         else if (flags & 4)
            listB.push_back(entry);
         else if (flags & 0x20)
            listC.push_back(entry);
         else if (flags & 1)
            listD.push_back(entry);
         else if (flags & 8)
            listE.push_back(entry);
         else if (flags & 0x200)
            listG.push_back(entry);
         else
            listF.push_back(entry);
      }
      qsort(listA.address(), listA.size(), sizeof(ListEntry), compareEntries);
      qsort(listB.address(), listB.size(), sizeof(ListEntry), compareEntries);
      qsort(listC.address(), listC.size(), sizeof(ListEntry), compareEntries);
      qsort(listD.address(), listD.size(), sizeof(ListEntry), compareEntries);
      qsort(listE.address(), listE.size(), sizeof(ListEntry), compareEntries);
      qsort(listF.address(), listF.size(), sizeof(ListEntry), compareEntries);
      qsort(listG.address(), listG.size(), sizeof(ListEntry), compareEntries);
      appendHeader(this, 2, &text);
      for (int i = 0; i < listA.size(); i++)
         appendRow(this, &text, listA.address()[i]);
      text.push_back(0);
      columns[2]->formatControlString(text.address(), columns[2]->extent.x, false, true);
      text.clear();
      appendHeader(this, 3, &text);
      for (int i = 0; i < listB.size(); i++)
         appendRow(this, &text, listB.address()[i]);
      text.push_back(0);
      columns[3]->formatControlString(text.address(), columns[3]->extent.x, false, true);
      text.clear();
      appendHeader(this, 4, &text);
      for (int i = 0; i < listC.size(); i++)
         appendRow(this, &text, listC.address()[i]);
      text.push_back(0);
      columns[4]->formatControlString(text.address(), columns[4]->extent.x, false, true);
      text.clear();
      appendHeader(this, 5, &text);
      for (int i = 0; i < listD.size(); i++)
         appendRow(this, &text, listD.address()[i]);
      text.push_back(0);
      columns[5]->formatControlString(text.address(), columns[5]->extent.x, false, true);
      text.clear();
      appendHeader(this, 6, &text);
      for (int i = 0; i < listE.size(); i++)
         appendRow(this, &text, listE.address()[i]);
      text.push_back(0);
      columns[6]->formatControlString(text.address(), columns[6]->extent.x, false, true);
      text.clear();
      appendHeader(this, 7, &text);
      for (int i = 0; i < listG.size(); i++)
         appendRow(this, &text, listG.address()[i]);
      text.push_back(0);
      columns[7]->formatControlString(text.address(), columns[7]->extent.x, false, true);
      text.clear();
      appendHeader(this, 8, &text);
      for (int i = 0; i < listF.size(); i++)
         appendRow(this, &text, listF.address()[i]);
      text.push_back(0);
      columns[8]->formatControlString(text.address(), columns[8]->extent.x, false, true);
      text.clear();
   }
}

};

// 0x53dbc8: append a string to a text buffer
void appendText(Vector<char> &buffer, const char *text)
{
   if (text)
      for (; *text; text++)
         buffer.push_back(*text);
}

namespace SimGui
{

// 0x53dc00: append the heading of the list for one team / kind (tags 0x1ff3c..0x1ff44)
void appendHeader(WaitRoomDelegate *self, int which, Vector<char> *text)
{
   switch (which)
   {
   case 0:
      appendText(*text, SimTagDictionary::getString(0x1ff3c));
      break;
   case 1:
      appendText(*text, SimTagDictionary::getString(0x1ff3d));
      break;
   case 2:
      appendText(*text, SimTagDictionary::getString(0x1ff3e));
      break;
   case 3:
      appendText(*text, SimTagDictionary::getString(0x1ff3f));
      break;
   case 4:
      appendText(*text, SimTagDictionary::getString(0x1ff40));
      break;
   case 5:
      appendText(*text, SimTagDictionary::getString(0x1ff41));
      break;
   case 6:
      appendText(*text, SimTagDictionary::getString(0x1ff42));
      break;
   case 8:
      appendText(*text, SimTagDictionary::getString(0x1ff44));
      break;
   case 7:
      appendText(*text, SimTagDictionary::getString(0x1ff43));
      break;
   }
}

// 0x53dcf4: append one list row (formatting tags <f0>/<f1>, columns <L45> <L71> <L90> <L0> of the TextFormat control)
void appendRow(WaitRoomDelegate *self, Vector<char> *text, ListEntry entry)
{
   if (entry.restricted)
      appendText(*text, "<f0>");
   else
      appendText(*text, "<f1>");
   if (entry.name)
      appendText(*text, entry.name);
   appendText(*text, "<L45>");
   switch (entry.kind)
   {
   case 2:
      appendText(*text, SimTagDictionary::getString(0x1ff46));
      break;
   case 1:
      appendText(*text, SimTagDictionary::getString(0x1ff45));
      break;
   case 4:
      appendText(*text, SimTagDictionary::getString(0x1ff48));
      break;
   default:
      appendText(*text, SimTagDictionary::getString(0x1ff47));
   }
   char cost[60];
   sprintf(cost, "%d", entry.cost);
   cost[59] = 0;
   appendText(*text, "<L71>");
   appendText(*text, cost);
   appendText(*text, "<L90>");
   if (entry.restricted)
      appendText(*text, SimTagDictionary::getString(0x1ff49));
   else
      appendText(*text, SimTagDictionary::getString(0x1ff4a));
   appendText(*text, "<L0>\n");
}

// 0x53de1c: give a tab control the focus (activating it first when it is active); retail casts to SimGui::GuiTabCtrl (descriptor 0x4c917c
// referenced at 0x53de3c; lead 2026-11-22: the relink showed it, the agent's GuiButton came from a byte-identical twin)
void WaitRoomDelegate::focusControl(int tag)
{
   Control *content = canvas->getContentControl();
   GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(content->findControlWithTag(tag));
   if (tab)
   {
      if (tab->active)
         tab->onAction();
      canvas->makeFirstResponder(tab);
   }
}

// 0x53de84: lock / unlock the buttons while the ready state changes
void WaitRoomDelegate::setButtonsEnabled(bool enabled)
{
   Control *content = canvas->getContentControl();
   GuiButton *button = (GuiButton *) content->findControlWithTag(0x1fcdb);
   button->disabled = enabled;
   button->setUpdate();
   ((PlayerInfo_g *) content->findControlWithTag(0x226c9))->setEditable(enabled);
   button = (GuiButton *) content->findControlWithTag(0x1fcd3);
   button->disabled = enabled;
   button->setUpdate();
   ((VehicleLab_g *) content->findControlWithTag(0x2259c))->setEnabled(enabled);
}

// 0x53def4: the server answered a ready request (reason: 1..4 = why the player's vehicle was refused)
void WaitRoomDelegate::checkVehicleAllowed(int playerId, int reason)
{
   Control *content = canvas->getContentControl();
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientChanged(playerId);
   if (manager->getId() == playerId)
   {
      PlayerManager *pm = findPlayerManager(manager);
      if (pm)
      {
         PlayerRep_g *rep = pm->findClient(playerId);
         if (rep)
         {
            if (ready && !rep->flagC8)
            {
               setButtonsEnabled(false);
               switch (reason)
               {
               case 1:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd41));
                  break;
               case 2:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd48));
                  break;
               case 3:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd49));
                  break;
               case 4:
                  Console->setVariable("Dlg::Error", "Your Vehicle Type is not allowed on this server");
                  break;
               }
               canvas->onMessage(0, 0x1adb4);
               ready = false;
            }
            updateButtons();
         }
      }
   }
}

// 0x53e040 .. 0x53e1d0: five small dispatchers that hand one value to the pages (names GUESSES: the callers are in other files)
void WaitRoomDelegate::setTabA(int v)
{
   Control *content = canvas->getContentControl();
   PageA_g *a = (PageA_g *) content->findControlWithTag(0x22921);
   if (a)
      a->onClientChanged(v);
   PlayerInfo_g *info = (PlayerInfo_g *) content->findControlWithTag(0x226c9);
   if (info)
      info->selectPlayer(v);
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientChanged(v);
   ((VehicleLab_g *) content->findControlWithTag(0x2259c))->refresh();
   GuiAdminController *c = (GuiAdminController *) content->findControlWithTag(0x229e9);
   if (c)
      c->playerChanged(v);
}

void WaitRoomDelegate::setTabB(int v)
{
   Control *content = canvas->getContentControl();
   PageA_g *a = (PageA_g *) content->findControlWithTag(0x22921);
   if (a)
      a->onClientAdded(v);
   PlayerInfo_g *info = (PlayerInfo_g *) content->findControlWithTag(0x226c9);
   if (info)
      info->selectPlayer(v);
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientAdded(v);
   GuiAdminController *c = (GuiAdminController *) content->findControlWithTag(0x229e9);
   if (c)
      c->playerAdded(v);
}

void WaitRoomDelegate::setTabC(int v)
{
   Control *content = canvas->getContentControl();
   PageA_g *a = (PageA_g *) content->findControlWithTag(0x22921);
   if (a)
      a->onClientRemoved(v);
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientRemoved(v);
   GuiAdminController *c = (GuiAdminController *) content->findControlWithTag(0x229e9);
   if (c)
      c->playerRemoved(v);
}

void WaitRoomDelegate::setTabD(int v)
{
   Control *content = canvas->getContentControl();
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onVehicleChanged(v);
   VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
   lab->refresh();
   lab->setPhase(v);
}

void WaitRoomDelegate::setTabE()
{
   Control *content = canvas->getContentControl();
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->showMissionName();
}

// 0x53e1ec: format a message with <tTAG> references to tag-dictionary strings into the TextFormat control, then lay the lists out
void WaitRoomDelegate::setHelpTagText(const char *text)
{
   Control *content = canvas->getContentControl();
   GuiTextFormat *format = dynamic_cast<GuiTextFormat *>(content->findControlWithTag(0x22b7a));
   Vector<char> buffer;
   buffer.setSize(0x800);
   buffer.clear();
   if (text)
   {
      const char *p = text;
      while (*p)
      {
         if (strnicmp(p, "<t", 2) == 0)
         {
            char name[256];
            p += 2;
            int n = 0;
            char *dst = name;
            while (n < 255 && *p && *p != '>')
            {
               *dst = *p++;
               n++;
               dst++;
            }
            if (*p)
               p++;
            name[n] = 0;
            const char *value = 0;
            if (name[0])
               value = SimTagDictionary::getString(SimTagDictionary::getDefine(name));
            if (value)
               for (; *value; value++)
                  buffer.push_back(*value);
         }
         else
            buffer.push_back(*p++);
      }
   }
   buffer.push_back(0);
   format->formatControlString(buffer.address(), format->extent.x, false, true);
   layoutLists();
}

// 0x53e3bc: stack the nine TextFormat columns under the first and size the scroll control to them
void WaitRoomDelegate::layoutLists()
{
   Control *content = canvas->getContentControl();
   Control *scroll = content->findControlWithTag(0x22b7b);
   GuiTextFormat *format = dynamic_cast<GuiTextFormat *>(content->findControlWithTag(0x22b7a));
   format->extent.y = format->getTextHeight();
   scroll->extent.y = format->position.y + format->extent.y + 0xf;
   if (columns[0])
   {
      int y = format->position.y + format->extent.y + 5;
      for (int i = 0; i < 9; i++)
      {
         columns[i]->position(format->position.x, y);
         columns[i]->extent.x = format->extent.x;
         columns[i]->extent.y = columns[i]->getTextHeight();
         y += columns[i]->extent.y + 5;
      }
      scroll->extent.y = columns[8]->position.y + columns[8]->extent.y + 0xf;
   }
   scroll->resize(scroll->position, scroll->extent);
}

// 0x53e4fc (slot 27): the kick / ban dialog is pushed: fill in its text for the player
void WaitRoomDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (dialogGui->getTag() == 0x1adc9)
   {
      GuiTextWrap *wrap = dynamic_cast<GuiTextWrap *>(dialogGui->findControlWithTag(0x1fe9a));
      bool kick = Console->getBoolVariable("$Gui::Kick", true);
      const char *format = SimTagDictionary::getString(kick ? 0x1fe9a : 0x1fe9b);
      const char *player = Console->getVariable("$Gui::PlayerNameToKickBan");
      char buffer[259];
      sprintf(buffer, format, player, player);
      wrap->TextWrap::setText(buffer);
      GuiButton *button = dynamic_cast<GuiButton *>(dialogGui->findControlWithTag(0x229eb));
      button->setText(SimTagDictionary::getString(kick ? 0x1fe98 : 0x1fe99));
   }
}

// 0x53e5fc (slot 28): a dialog was answered (delete vehicle / unsaved vehicle / leave / kick or ban)
Int32 WaitRoomDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   Control *content = canvas->getContentControl();
   PlayerInfo_g *info = (PlayerInfo_g *) content->findControlWithTag(0x226c9);
   switch (dialogGui->getTag())
   {
   case 0x1adb9:
      {
         TextWrap *question = dynamic_cast<TextWrap *>(dialogGui->findControlWithTag(0x223c3));
         if (strcmp(question->text, SimTagDictionary::getString(0x1fed1)) == 0)
         {
            if (message == 0x1adb1)
            {
               VehicleLab_g *lab = (VehicleLab_g *) canvas->getContentControl()->findControlWithTag(0x2259c);
               if (lab)
                  lab->deleteCustomVehicle();
            }
            return 0;
         }
         if (strcmp(question->text, SimTagDictionary::getString(0x1ff08)) == 0)
         {
            if (message == 0x1adb1)
               confirmed = true;
            return 0;
         }
         if (message == 0x1adb1)
         {
            flag5d = true;
            PlayerManager *pm = findPlayerManager(manager);
            if (pm)
               pm->suicide();
            if (dialogReturns)
               showTab(0x2259c);
            else if (info)
               info->applyPending(true);
         }
         else if (dialogReturns)
            focusControl(getVisibleTabMessage());
         else if (info)
            info->applyPending(false);
         dialogReturns = false;
      }
      break;
   case 0x1adc9:
      if (message != 0x1adb2)
      {
         char buffer[256];
         dynamic_cast<GuiTextEdit *>(dialogGui->findControlWithTag(0x1fe9c))->getText(buffer);
         int id = Console->getIntVariable("$Gui::PlayerIdToKickBan", 0);
         if (id)
         {
            if (Console->getBoolVariable("$Gui::Kick", true))
               Console->evaluatef("kick(%d,\"%s\");", id, buffer);
            else
               Console->evaluatef("ban(%d, 20, \"%s\");", id, buffer);
         }
      }
   }
   return 0;
}



};
