// Reconstruction (retail 1.000), Starsiege-only, PART 3 of dlgIRCChat.cpp (retail 0x52b71c-0x52bdb4: onMessage; literals 0x6dff04-0x6e0049). onDialogPush is part 4 (its literals start and end mid-dword). The whole file's notes: dlgIRCChat.cpp; layout: recon/include/dlgIRCChat_p.h.
#include <windows.h>
#include "simAction.h"
#include "dlgIRCChat_p.h"

namespace SimGui
{
// 0x52b71c (slot 33, Responder::onMessage)
DWORD IRCDelegate::onMessage(SimObject *sender, DWORD msg)
{
   char buf[256];
   switch (msg)
   {
   case 0x233b6:
      {
         IRCClient::Person *me = ircClient->getMe();
         if (me)
         {
            if (pendingMsg == 0 && (me->flags & IRCClient::PERSON_AWAY))
            {
               pendingMsg = msg;
               pushDialog("IRCAway.dlg");
            }
            else
            {
               commandLine->getText(buf);
               commandLine->addHistory(buf);
               ircClient->send(buf);
               commandLine->setText("");
            }
         }
         return 0;
      }
   case 0x233b3:
      {
         IRCClient::Channel *channel;
         const char *nick;
         nick = channelList->getSelectedText();
         channel = ircClient->findChannel(NULL, false);
         if (nick && channel)
         {
            if (strcmp(nick, channel->name))
               ircClient->setCurrentChannel(nick);
         }
         return 0;
      }
   case 0x233b8:
      Console->setVariable("$IRCMsg::Channel", "");
      Console->setVariable("$IRCMsg::Key", "");
      pushDialog("IRCJoin.dlg");
      return 0;
   case 0x233b9:
      {
         IRCClient::Channel *channel;
         channel = ircClient->findChannel(NULL, false);
         if (channel)
         {
            sprintf(buf, "/part %s", channel->name);
            ircClient->send(buf);
         }
         return 0;
      }
   case 0x233be:
      {
         IRCClient::Person *me = ircClient->getMe();
         if (me)
         {
            if (me->flags & IRCClient::PERSON_AWAY)
               ircClient->send("/away");
            else
               pushDialog("IRCAway.dlg");
         }
         return 0;
      }
   case 0x233af:
      {
         const char *nick = peopleList->getSelectedText();
         if (nick)
         {
            sprintf(buf, "/PING %s", nick);
            ircClient->send(buf);
         }
         return 0;
      }
   case 0x233bb:
      Console->setVariable("$IRCMsg::InvitePerson", "");
      pushDialog("IRCInvite.dlg");
      break;
   case 0x233ae:
      {
         const char *nick;
         nick = peopleList->getSelectedText();
         if (nick)
         {
            ircClient->findChannel(nick, true);
            sprintf(buf, "/JOIN %s", nick);
            ircClient->send(buf);
         }
         return 0;
      }
   case 0x233ad:
      {
         const char *nick = peopleList->getSelectedText();
         if (nick)
         {
            sprintf(buf, "/WHOIS %s", nick);
            ircClient->send(buf);
         }
         return 0;
      }
   case 0x233b2:
      {
         IRCClient::Channel *channel;
         const char *nick;
         channel = ircClient->findChannel(NULL, false);
         nick = peopleList->getSelectedText();
         if (nick && channel && channel->findPerson(nick))
         {
            sprintf(buf, SimTagDictionary::getString(manager, 0x1fffe), nick);
            Console->setVariable("$IRCMsg::KickPerson", nick);
            Console->setVariable("$IRCMsg::DlgBanner", buf);
            pushDialog("IRCKick.dlg");
         }
         return 0;
      }
   case 0x233b1:
      {
         IRCClient::Channel *channel;
         const char *nick;
         channel = ircClient->findChannel(NULL, false);
         nick = peopleList->getSelectedText();
         if (nick && channel && channel->findPerson(nick))
         {
            sprintf(buf, SimTagDictionary::getString(manager, 0x1ffff), channel->name);
            Console->setVariable("$IRCMsg::DlgBanner", buf);
            Console->setVariable("$IRCMsg::BanUser", nick);
            pushDialog("IRCBan.dlg");
         }
         return 0;
      }
   case 0x233bd:
      {
         IRCClient::Person *me = ircClient->getMe();
         if (me)
         {
            commandLine->getText(buf);
            if (strlen(buf))
            {
               if (pendingMsg == 0 && (me->flags & IRCClient::PERSON_AWAY))
               {
                  pendingMsg = msg;
                  pushDialog("IRCAway.dlg");
               }
               else
               {
                  commandLine->addHistory(buf);
                  ircClient->sendAction(buf);
                  commandLine->setText("");
               }
               return 0;
            }
         }
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1ffed));
         canvas->onMessage(NULL, 0x1adb4);
         return 0;
      }
   case 0x233b7:
      pushDialog("IRCOptions.dlg");
      return 0;
   case 0x233bc:
      {
         const char *nick;
         nick = peopleList->getSelectedText();
         if (nick)
         {
            if (strcmp(nick, ircClient->getMe()->nick))
            {
               commandLine->getText(buf);
               if (strlen(buf))
               {
                  commandLine->addHistory(buf);
                  ircClient->send(buf, nick);
                  commandLine->setText("");
                  return 0;
               }
            }
         }
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1ffec));
         canvas->onMessage(NULL, 0x1adb4);
         return 0;
      }
   case 0x233ba:
      {
         IRCClient::Channel *channel;
         const char *nick;
         channel = ircClient->findChannel(NULL, false);
         nick = peopleList->getSelectedText();
         if (nick && channel)
         {
            IRCClient::PersonInfo *pi = channel->findPerson(nick);
            if (pi)
               ircClient->ignore(nick, !(pi->person->flags & IRCClient::PERSON_IGNORE));
         }
         return 0;
      }
   case 0x233bf:
      {
         const char *nick = peopleList->getSelectedText();
         if (nick)
            ircClient->setOperator(nick);
         return 0;
      }
   case 0x233c3:
      {
         const char *nick = peopleList->getSelectedText();
         if (nick)
            ircClient->setSpectator(nick);
         return 0;
      }
   case 0x233c4:
      {
         const char *nick = peopleList->getSelectedText();
         if (nick)
            ircClient->setSpeaker(nick);
         return 0;
      }
   case 0x233b0:
      {
         const char *nick = channelList->getSelectedText();
         if (nick && stricmp(nick, "status"))
            pushDialog("IRCChannelProps.dlg");
         return 0;
      }
   case 0x233c0:
      return canvas->onMessage(this, 0x186ad);
   }
   return Parent::onMessage(sender, msg);
}

};
