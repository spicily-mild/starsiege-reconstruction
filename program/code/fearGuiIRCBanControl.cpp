// Reconstruction (retail 1.000), Starsiege-only form of Tribes FearGui::FGIRCBanControl (tribes/program/code/fearGuiIRCBanControl.cpp):
// SimGui::GuiIRCBanControl (RTTI name). Layout and names: ircBan_p.h.
// BOUNDS (evidence 2026-11-27): code 0x4bf958-0x4bff24, data from 0x6cd764 ($IRCMsg::BanUser, the first literal; the vtable 0x6cd7e0 follows the literals).
//  * 0x4bf958 is the constructor (calls Control::Control, stores the vtables 0x6cd7e0 / Responder 0x6cd8b8): the file start. Before it lie the
//    GuiIRCAwayControl functions 0x4bf698-0x4bf950 (constructor 0x4bf698, destructor 0x4bf6b4, onWake 0x4bf6e8, Responder::onMessage 0x4bf828, the
//    type descriptors 0x4bf8ec and the Responder thunk 0x4bf950: its own 1999 file, no Tribes counterpart, vtable 0x6cd648; its literals
//    0x6cd60d-0x6cd648 precede this file's). That file is not part of this run (its constructor is outside the assigned range).
//  * 0x4bf974 dtor, 0x4bf9a8 onWake, 0x4bfad0 onSimMessageEvent, 0x4bfc44 processEvent, 0x4bfc5c onMessage, the type-descriptor block 0x4bfeb8
//    (100 B) and the Responder thunk 0x4bff1c (this - 0x6c, jumps to onMessage; the Ban control's own, not the channel list's). 0x4bff24 is the
//    qsort callback of fearGuiIRCChannelList.cpp (swapped).
//  * Retail differs from the Tribes file: no banner FGTextFormat (no "<JC>People banned from" line, no AssertFatal), the list is a
//    SimGui::GuiTextList (addEntry, not addEntryBack), the two error pop-ups the Tribes file has commented out are active (Dlg::Error, tags
//    0x20037 / 0x20038, then root->onMessage(this, 0x1adb4)).
#include "ircBan_p.h"

namespace SimGui
{

// 0x4bf958
GuiIRCBanControl::GuiIRCBanControl()
{
}

// 0x4bf974 (slot 7)
GuiIRCBanControl::~GuiIRCBanControl()
{
}

// 0x4bf9a8 (slot 44)
void GuiIRCBanControl::onWake()
{
   char szBuf[256];
   const char *lpszUser;

   ban = (ActiveCtrl *)findControlWithTag(0x233f5);
   unban = (ActiveCtrl *)findControlWithTag(0x233f6);
   edit = (TextEdit *)findControlWithTag(0x233f3);
   list = (GuiTextList *)findControlWithTag(0x233f4);

   edit->setText("");
   edit->active = false;
   ban->active = false;
   unban->active = false;
   list->active = false;

   objIRCClient = IRCClient::find(manager);
   objIRCClient->setNotifyObject(this);
   IRCClient::Channel *channel = objIRCClient->findChannel(NULL);
   objIRCClient->requestBanList(channel->name);

   if ((lpszUser = Console->getVariable("$IRCMsg::BanUser")) != NULL)
   {
      sprintf(szBuf, "/WHO %s", lpszUser);
      objIRCClient->send(szBuf);
   }

   fGotUserInfo = false;
   fGotBanList = false;
}

// 0x4bfad0 (message 0x102d82 = ban list arrived, 0x102d83 = end of WHO)
bool GuiIRCBanControl::onSimMessageEvent(const SimMessageEvent *event)
{
   switch (event->message)
   {
      case 0x102d82:
      {
         VectorPtr<const char *> *banned = objIRCClient->getBanList();

         for (int i = 0; i < banned->size(); i++)
         {
            list->addEntry((*banned)[i]);
         }

         fGotBanList = true;

         if (fGotUserInfo)
         {
            edit->active = true;
            ban->active = true;
            unban->active = true;
            list->active = true;
         }
         break;
      }

      case 0x102d83:
      {
         IRCClient::Person *person = objIRCClient->findPerson(Console->getVariable("$IRCMsg::BanUser"));

         if (person)
         {
            char szBuf[256];
            char *lpszTok;

            if ((lpszTok = strchr(person->identity, '@')) != NULL)
            {
               sprintf(szBuf, "*!*%s", lpszTok);
            }
            else
            {
               strcpy(szBuf, person->identity);
            }
            edit->setText(szBuf);
         }

         fGotUserInfo = true;

         if (fGotBanList)
         {
            edit->active = true;
            ban->active = true;
            unban->active = true;
            list->active = true;
         }
         break;
      }
   }
   return true;
}

// 0x4bfc44 (slot 8)
bool GuiIRCBanControl::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      onEvent(SimMessageEvent);
   }

   return Parent::processEvent(event);
}

// 0x4bfc5c (Responder::onMessage, thunk 0x4bff1c). Unlike Tribes, retail shows the error pop-up (the Tribes lines are commented out).
DWORD GuiIRCBanControl::onMessage(SimObject *obj, DWORD dwMsg)
{
   switch (dwMsg)
   {
      case 0x233f4:
      {
         const char *lpszText;

         lpszText = list->getSelectedText();

         if (lpszText)
         {
            edit->setText(lpszText);
         }
         break;
      }

      case 0x233f5:
      {
         char szBuf[256];
         char szTwo[512];
         IRCClient::Channel *channel;

         edit->getText(szBuf);
         channel = objIRCClient->findChannel(NULL);

         if (strlen(szBuf) && channel)
         {
            if (list->findEntry(szBuf) == -1)
            {
               sprintf(szTwo, "/MODE %s +b %s", channel->name, szBuf);
               objIRCClient->send(szTwo);
               list->addEntry(szBuf);
            }
         }
         else
         {
            Console->setVariable("$Dlg::Error", SimTagDictionary::getString(manager, 0x20037));
            root->onMessage(this, 0x1adb4);
         }
         break;
      }

      case 0x233f6:
      {
         int iSel;
         char szBuf[256];
         char szTwo[512];
         IRCClient::Channel *channel;

         edit->getText(szBuf);
         channel = objIRCClient->findChannel(NULL);

         if (strlen(szBuf) && channel)
         {
            if ((iSel = list->findEntry(szBuf)) != -1)
            {
               sprintf(szTwo, "/MODE %s -b %s", channel->name, szBuf);
               objIRCClient->send(szTwo);
               list->setSelected(iSel);
               list->removeSelected();

               list->setSelected(iSel);

               if (list->getSelectedIndex() == -1)
               {
                  list->setSelected(iSel - 1);
               }

               if (list->getNumEntries() == 0)
               {
                  edit->setText("");
               }
            }
         }
         else
         {
            Console->setVariable("$Dlg::Error", SimTagDictionary::getString(manager, 0x20038));
            root->onMessage(this, 0x1adb4);
         }
         break;
      }
   }

   return Parent::onMessage(obj, dwMsg);
}

};
