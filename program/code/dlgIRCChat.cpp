// Reconstruction (retail 1.000), Starsiege-only form of the Tribes file program/code/dlgIRCChat.cpp: the IRC chat window's delegate, retail class
// SimGui::IRCDelegate (RTTI; the Tribes class is IRCChatDelegate). Names are GUESSES (0.3-0.5) except the class names and the IRCClient/Control/Canvas
// members; layout: recon/include/dlgIRCChat_p.h.
// Bounds (evidence, ircview 2026-11-24): the file starts at 0x52ab74 (the IRCDelegate constructor, first user of the vtable 0x6e0250) and ends at 0x52c498:
// 0x52c41c is the type descriptor of IRCDelegate (92 B, emitted with the vtable), 0x52c478 / 0x52c480 are the empty inline virtuals setHelpTag /
// setHelpText of Delegate (slots 30 / 31, emitted with the vtable) and 0x52c488 / 0x52c490 the Responder thunks of onMessage / onKeyDown; 0x52c498 is
// the ScanX data class of another file. The literals begin at 0x6dfde0 with ".sae" (header default-argument literals, C38).
// Differences from the Tribes file (retail 1.000 shows): no FGIRCNicknames / FGIRCTextEdit / FGUniversalButton (the Fear* gui classes are
// GuiIRCListBox, GuiIRCTextEdit ...); the controls are looked up once in onNewContentControl and cached; the status line, the channel and people lists
// are refilled from preRender every 0.1 s; the dialogs are the Starsiege *.dlg screens pushed with GuiPushDialog(simCanvas, "...");
// the Tribes shortcuts (/msg, /m, /w), the NickInvalid/NickInUse dialogs and the joinServer password path are not in retail.
#include <windows.h>
#include "simAction.h"
#include "dlgIRCChat_p.h"

namespace SimGui
{

// 0x52ab74 (C30: emits the type descriptor, the vtable, the Responder vtable and the Responder thunks)
IRCDelegate::IRCDelegate()
{
   shownChannelId = -1;
   dialogDepth = 0;
   pendingMsg = 0;
   lastMessage = NULL;
}

// 0x52abc8 (slot 7)
IRCDelegate::~IRCDelegate()
{
}

// 0x52abfc (slot 13)
bool IRCDelegate::onAdd()
{
   if (Parent::onAdd())
   {
      ircClient = IRCClient::find(manager);
      ircClient->setNotifyObject(this);
      canvas = (Canvas *) manager->findObject("simCanvas");
      timer.reset();
      return true;
   }
   return false;
}

// 0x52ac5c
void IRCDelegate::pushDialog(const char *dialog)
{
   Console->evaluatef("GuiPushDialog(simCanvas, \"%s\");", dialog);
}

// 0x52ac74: finds the controls of the chat screen by their tags
void IRCDelegate::findControls(Control *content)
{
   channelList = (IRCList_dc *) content->findControlWithTag(0x233b3);
   peopleList = (IRCList_dc *) content->findControlWithTag(0x233b4);
   btn98 = (ActiveCtrl *) content->findControlWithTag(0x233c0);
   btn9c = (ActiveCtrl *) content->findControlWithTag(0x233bc);
   btna0 = (ActiveCtrl *) content->findControlWithTag(0x233bd);
   btnJoin = (ActiveCtrl *) content->findControlWithTag(0x233b8);
   btnOptions = (ActiveCtrl *) content->findControlWithTag(0x233b7);
   commandLine = (GuiIRCTextEdit *) content->findControlWithTag(0x233b6);
   status = (StatusText_dc *) content->findControlWithTag(0x233c1);
   view = (GuiIRCView *) content->findControlWithTag(0x233b5);
   scroll = (ScrollCtrl *) content->findControlWithTag(0x233c2);
}

// 0x52ad44: enables / disables the command line, both lists and two buttons
void IRCDelegate::setActive(bool on)
{
   commandLine->active = on;
   commandLine->setUpdate();
   peopleList->active = on;
   peopleList->setUpdate();
   channelList->active = on;
   channelList->setUpdate();
   btn9c->active = on;
   btn9c->setUpdate();
   btna0->active = on;
   btna0->setUpdate();
}

// 0x52adb4 (slot 29)
void IRCDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   SimMessageEvent event;
   findControls(newGui);
   btn98->active = true;
   btnOptions->active = true;
   canvas->setHelpCtrl(new GuiIRCHelpCtrl);
   peopleList->setIconColumns(1);
   channelList->setIconColumns(2);
   if (ircClient->getState() == 0x102d6c)
   {
      if (ircClient->getChannels()->size() <= 1)
         onMessage(this, 0x233b8);
      else
         setActive(true);
   }
   else
   {
      setActive(false);
      if (ircClient->getState() == 0x102d6e)
      {
         if ((event.message = Console->getIntVariable("$IRCMsg::ConnectMsg", 0)) != 0)
            onSimMessageEvent(&event);
         else
            pushDialog("IRCOptions.dlg");
      }
   }
}

// 0x52aee4: the IRC client's notifications
bool IRCDelegate::onSimMessageEvent(const SimMessageEvent *event)
{
   switch (event->message)
   {
   case 0x102d6c:
      {
         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         if (ircClient->getChannels()->size() > 1)
         {
            setActive(true);
            btn98->active = true;
            btnOptions->active = true;
            break;
         }
         char buf[1028];
         if (channel)
         {
            if (strlen(channel->topic))
               sprintf(buf, "%s - %s", channel->name, channel->topic);
            else
               strcpy(buf, channel->name);
         }
         else
            buf[0] = 0;
         status->setText(buf);
         onMessage(this, 0x233b8);
         break;
      }
   case 0x102d7d:
      pushDialog("IRCInvited.dlg");
      break;
   case 0x102cb4:
   case 0x102d6f:
   case 0x102d70:
   case 0x102d71:
   case 0x102d74:
   case 0x102d77:
      pushDialog("IRCOptions.dlg");
      break;
   case 0x102ca8:
      Console->setVariable("$Dlg::Error", Console->getVariable("$IRCMsg::Status"));
      canvas->onMessage(this, 0x1adb4);
      break;
   case 0x102d7b:
      Console->setVariable("$Dlg::Error", Console->getVariable("$IRCMsg::Status"));
      canvas->onMessage(this, 0x1adb4);
      break;
   case 0x102d7a:
      Console->setVariable("$Dlg::Error", Console->getVariable("$IRCMsg::Status"));
      canvas->onMessage(this, 0x1adb4);
      break;
   case 0x102d78:
      Console->setVariable("$Dlg::Error", Console->getVariable("$IRCMsg::Status"));
      canvas->onMessage(this, 0x1adb4);
      break;
   case 0x102d84:
      pushDialog("IRCJoin.dlg");
      Console->setVariable("$Dlg::Error", Console->getVariable("$IRCMsg::Status"));
      canvas->onMessage(this, 0x1adb4);
      break;
   }
   return true;
}

// 0x52b18c (slot 8)
bool IRCDelegate::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimMessageEventType:
         return onSimMessageEvent((const SimMessageEvent *) event);
   }
   return Parent::processEvent(event);
}

// 0x52b1a4 (slot 23): every 0.1 s refills the channel list, the people list of the current channel and the status line; shows new messages
void IRCDelegate::preRender()
{
   Point2I pos;
   Point2I ext;
   Resource<GFXFont> font;
   char text[1028];
   IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
   if (timer.getElapsed() >= 0.1f)
   {
      VectorPtr<IRCClient::Channel *> *channels = ircClient->getChannels();
      pos = channelList->position;
      channelList->clearRows();
      for (int i = 0; i < channels->size(); i++)
      {
         channelList->addRow((*channels)[i]->name,
                             ((*channels)[i]->newMessages() && channel != (*channels)[i]) ? 0x271cb : 0,
                             (*channels)[i]->isPrivate() ? 0x271ca : 0, 0);
      }
      channelList->resize(pos, channelList->extent);
      channelList->setSelected(channel ? ((TextList_g *) channelList)->findEntry(channel->name) : -1);
      if (channel)
      {
         const char *sel = peopleList->getSelectedText();
         if (!sel)
            sel = "";
         const char *unusedEmpty = "";
         strcpy(text, sel);
         pos = peopleList->position;
         peopleList->clearRows();
         for (int i = 0; i < channel->members.size(); i++)
         {
            IRCClient::PersonInfo *pi = &channel->members[i];
            Int32 icon;
            if (pi->person->flags & IRCClient::PERSON_IGNORE)
               icon = 0x271c9;
            else if (pi->person->flags & IRCClient::PERSON_AWAY)
               icon = 0x271c8;
            else if (pi->flags & IRCClient::PERSON_OPERATOR)
               icon = 0x271cc;
            else if ((pi->flags & IRCClient::PERSON_SPEAKER) || !(channel->flags & IRCClient::CHANNEL_MODERATED))
               icon = 0x271d0;
            else
               icon = 0x271ce;
            peopleList->addRow(pi->person->nick, icon, 0, pi->flags | pi->person->flags);
         }
         peopleList->resize(pos, peopleList->extent);
         peopleList->setSelected(text[0] ? ((TextList_g *) peopleList)->findEntry(text) : -1);
      }
   }
   if (channel)
   {
      if (strlen(channel->topic))
         sprintf(text, "%s - %s", channel->name, channel->topic);
      else
         strcpy(text, channel->name);
      font = status->getFont();
      if (font.operator bool())
      {
         ext = status->extent;
         if (ext.x < font->getStrWidth(text))
         {
            ext.x -= font->getStrWidth(" ...");
            while (ext.x < font->getStrWidth(text))
               text[strlen(text) - 1] = 0;
            strcat(text, " ...");
         }
      }
   }
   else
      text[0] = 0;
   status->setText(text);
   status->setUpdate();
   btnJoin->active = ircClient->getState() == 0x102d6c && dialogDepth == 0;
   btnJoin->setUpdate();
   if (channel)
   {
      if (channel->id != shownChannelId || !lastMessage)
      {
         view->clear();
         shownChannelId = channel->id;
         lastMessage = (IRCClient::Message *) channel->messages.getHead();
         while (lastMessage)
         {
            view->addMessage(lastMessage->text);
            lastMessage = lastMessage->next;
         }
         lastMessage = (IRCClient::Message *) channel->messages.getTail();
         channel->flags &= ~IRCClient::CHANNEL_NEWMESSAGE;
         scroll->scrollTo(0, -view->extent.y);
      }
      else if (channel->newMessages())
      {
         lastMessage = lastMessage->next;
         while (lastMessage)
         {
            view->addMessage(lastMessage->text);
            lastMessage = lastMessage->next;
         }
         lastMessage = (IRCClient::Message *) channel->messages.getTail();
         channel->flags &= ~IRCClient::CHANNEL_NEWMESSAGE;
         scroll->scrollTo(0, -view->extent.y);
      }
   }
}

// 0x52b6a0 (slot 32, Responder::onKeyDown): a printable key goes to the command line
void IRCDelegate::onKeyDown(const Event &event)
{
   if (commandLine->active && dialogDepth == 0 && isprint(event.ascii))
   {
      if (canvas->getFirstResponder() != commandLine)
      {
         canvas->makeFirstResponder(commandLine);
         commandLine->onKeyDown(event);
         return;
      }
   }
   Parent::onKeyDown(event);
}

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

// 0x52bdb4 (slot 27): an IRC dialog goes up; the invited dialog shows who invited you to which room
void IRCDelegate::onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message)
{
   if (dialogDepth == 0)
   {
      setActive(false);
      btn98->active = false;
      btnOptions->active = false;
   }
   dialogDepth++;
   switch (dialogGui->getTag())
   {
   case 0x1add1:
      {
         const char *fmt = SimTagDictionary::getString(manager, 0x1fff1);
         const char *person = Console->getVariable("$IRCMsg::InvitePerson");
         const char *channel = Console->getVariable("$IRCMsg::InviteChannel");
         if (fmt && *fmt && person && *person && channel && *channel)
         {
            char *text = new char[strlen(fmt) + strlen(person) + strlen(channel) - 3];
            if (text)
            {
               sprintf(text, fmt, person, channel);
               ((TextWrap *) dialogGui->findControlWithTag(0x233e9))->setText(text);
               delete [] text;
            }
         }
      }
   }
}

// 0x52bebc (slot 28)
Int32 IRCDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   char buf[512];
   dialogDepth--;
   if (dialogDepth == 0)
   {
      btn98->active = true;
      btnOptions->active = true;
   }
   switch (dialogGui->getTag())
   {
   case 0x1adc8:
      if (message == 0x1adb1)
      {
         const char *server;
         const char *nick;
         int port;
         const char *real;
         server = Console->getVariable("$IRCMsg::NewServer");
         port = Console->getIntVariable("$IRCMsg::NewPort", 0);
         nick = Console->getVariable("$IRC::NickName");
         real = Console->getVariable("$IRC::RealName");
         if (ircClient->getState() != 0x102d6c)
         {
            if (strlen(nick) && strlen(real) && strlen(server))
            {
               Console->setVariable("$IRC::Server", server);
               Console->setIntVariable("$IRC::ServerPort", port);
               ircClient->connect();
            }
            return 0;
         }
         if (stricmp(server, Console->getVariable("$IRC::Server")) || port != Console->getIntVariable("$IRC::ServerPort", 0))
         {
            ircClient->disconnect();
            Console->setVariable("$IRC::Server", server);
            Console->setIntVariable("$IRC::ServerPort", port);
            ircClient->connect();
         }
         IRCClient::Person *me = ircClient->getMe();
         if (me && (strcmp(me->nick, nick) || strcmp(me->real, real)))
         {
            sprintf(buf, "/nick %s", nick);
            ircClient->send(buf);
         }
      }
      else if (ircClient->getState() != 0x102d6c)
         return 0;
      break;
   case 0x1adca:
      if (message == 0x1adb1)
      {
         const char *channel = Console->getVariable("$IRCMsg::Channel");
         const char *key = Console->getVariable("$IRCMsg::Key");
         if (strlen(channel))
         {
            sprintf(buf, "/JOIN %s %s", channel, key);
            ircClient->send(buf);
         }
      }
      ircClient->setNotifyObject(this);
      break;
   case 0x1adcb:
      {
         IRCClient::Person *me = ircClient->getMe();
         if (me && (me->flags & IRCClient::PERSON_AWAY))
         {
            if (message == 0x1adb1)
               ircClient->send("/away");
            if (pendingMsg)
            {
               onMessage(this, pendingMsg);
               pendingMsg = 0;
            }
         }
         else if (message == 0x1adb1)
         {
            const char *awayMsg = Console->getVariable("$IRCMsg::AwayMsg");   // 171st: named first: retail's literal order puts "$IRCMsg::AwayMsg" before "/away %s" (name a GUESS)
            sprintf(buf, "/away %s", awayMsg);
            Console->setVariable("$IRCMsg::AwayMsg", "");
            ircClient->send(buf);
         }
      }
      break;
   case 0x1fbf3:
      if (message == 0x1adb1)
      {
         Control *edit = dialogGui->findControlWithTag(0x222e5);
         if (edit)
         {
            char text[256];
            ((TextEdit *) edit)->getText(text);
            Console->evaluatef("joinServer($Client::ConnectTo, \"%s\", \"irc.gui\");", text);
         }
      }
      break;
   case 0x1add1:
      {
         const char *str;
         if (message == 0x1adb1)
         {
            const char *room = Console->getVariable("$IRCMsg::InviteChannel");
            if (room && *room)
            {
               sprintf(buf, "/join %s", room);
               ircClient->send(buf);
            }
         }
         str = Console->getVariable("$IRCMsg::InvitePerson");
         UnivButton_dc *ignore = (UnivButton_dc *) dialogGui->findControlWithTag(0x233ea);
         if (str && *str && ignore && ignore->set)
            ircClient->ignore(str, true);
      }
      break;
   case 0x1adcd:
      if (message == 0x1adb1)
      {
         const char *nick;
         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         nick = Console->getVariable("$IRCMsg::KickPerson");
         if (nick && channel)
         {
            const char *reason = Console->getVariable("$IRCMsg::KickReason");
            sprintf(buf, "/kick %s %s :%s", channel->name, nick, (reason && *reason) ? reason : "Goodbye");
            ircClient->send(buf);
         }
      }
      break;
   case 0x1adce:
      ircClient->setNotifyObject(this);
      break;
   case 0x1adcc:
      if (message == 0x1adb1)
      {
         const char *person = Console->getVariable("$IRCMsg::InvitePerson");
         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         if (channel && person && *person)
         {
            sprintf(buf, "/invite %s %s", person, channel->name);
            ircClient->send(buf);
         }
      }
      break;
   }
   if (dialogDepth == 0)
      setActive(true);
   return 0;
}

};
