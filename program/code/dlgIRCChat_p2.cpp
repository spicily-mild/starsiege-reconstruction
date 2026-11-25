// Reconstruction (retail 1.000), Starsiege-only, PART 2 of dlgIRCChat.cpp (retail 0x52b1a4-0x52b71c: preRender and onKeyDown; literals 0x6dfef0-0x6dff04). The whole file's notes: dlgIRCChat.cpp; layout: recon/include/dlgIRCChat_p.h.
#include <windows.h>
#include "simAction.h"
#include "dlgIRCChat_p.h"

namespace SimGui
{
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

};
