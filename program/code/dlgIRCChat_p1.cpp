// Reconstruction (retail 1.000), Starsiege-only, PART 1 of dlgIRCChat.cpp (retail 0x52ab74-0x52b1a4: IRCDelegate constructor, destructor, onAdd, the helpers, onNewContentControl, onSimMessageEvent, processEvent; literals 0x6dfde0-0x6dfef0). The whole file's notes: dlgIRCChat.cpp; layout: recon/include/dlgIRCChat_p.h.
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
   commandLine = (IRCTextEdit_dc *) content->findControlWithTag(0x233b6);
   status = (StatusText_dc *) content->findControlWithTag(0x233c1);
   view = (GuiIRCView *) content->findControlWithTag(0x233b5);
   scroll = (ScrollCtrl_dc *) content->findControlWithTag(0x233c2);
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

};
