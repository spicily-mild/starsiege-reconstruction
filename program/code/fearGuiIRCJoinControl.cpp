// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCJoinControl (GUESS name 0.4 for the file; the class name is RTTI), back-port of
// Tribes FearGui::FGIRCJoinControl (tribes/program/code/fearGuiIRCJoinControl.cpp). Bounds (evidence): 0x4c24d4 is the constructor (calls
// Control::Control; stores the two vtables 0x6ce0e8 / Responder 0x6ce1c0): the file start, right after the type-descriptor block of the
// help control (see fearGuiIRCHelp.cpp). The file ends with the Responder thunk 0x4c28d8 (8 B); 0x4c28e0 is the constructor of the next class
// (GuiIRCActiveTextFormat). The class's getClass / TaggedClass are in another file's tail (no IMPLEMENT_PERSISTENT here).
// Retail 1.000 differs from the Tribes file: no AssertFatal, onWake does not set the check box or request the list (it only
// finds the client, associates edit and list, and fills the default channels), the check box branch of onMessage is the "all channels"
// request only (tag 0x233cf), and the default channels come from the global vector 0x74c0ec, not from $IRC::ChannelNameN variables.
#include "ircJoin_p.h"

namespace SimGui
{

// 0x4c24d4
GuiIRCJoinControl::GuiIRCJoinControl()
{
}

// 0x4c24f0 (slot 7)
GuiIRCJoinControl::~GuiIRCJoinControl()
{
}

// 0x4c2524 (slot 44)
void GuiIRCJoinControl::onWake()
{
   objIRCClient = IRCClient::find(manager);

   if (Console->getBoolVariable("$Gui::NoAutoCreate") == false)
   {
      GuiIRCActiveTextEdit *edit = (GuiIRCActiveTextEdit *)findControlWithTag(0x233cc);
      GuiIRCChannelList *list = (GuiIRCChannelList *)findControlWithTag(0x233cd);

      edit->associateList(list);
      getDefaultChannelList();
   }
}

// 0x4c2580
void GuiIRCJoinControl::getDefaultChannelList()
{
   GuiIRCChannelList *list = (GuiIRCChannelList *)findControlWithTag(0x233cd);
   GuiFancyScrollList_g *scroll = (GuiFancyScrollList_g *)findControlWithTag(0x233ce);

   Vector<DefaultChannelSlot> &channels = defaultChannels;

   if (channels.size() == 0)
      scroll->setEnabled(false);

   for (int i = 0; i < channels.size(); i++)
   {
      DefaultChannel *def = channels[i].entry;
      IRCClient::Channel *channel = objIRCClient->findChannel(def->name, false);

      if (channel)
         list->addChannel(channel->name, channel->topic, false);
      else
         list->addChannel(def->name, def->topic, false);
   }
}

// 0x4c260c (Responder::onMessage; 0x1adb1 = OK, 0x1adb2 = cancel, 0x1adb4 = the error pop-up message)
DWORD GuiIRCJoinControl::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x233cd:
   {
      TextEdit *edit = (TextEdit *)findControlWithTag(0x233cc);
      GuiIRCChannelList *list = (GuiIRCChannelList *)findControlWithTag(0x233cd);

      if (edit && list)
      {
         const char *channel = list->getSelectedChannel();
         if (channel)
            edit->setText(channel);
      }
      break;
   }

   case 0x233cf:
   {
      ActiveCtrl *button = (ActiveCtrl *)findControlWithTag(0x233cf);
      GuiIRCChannelList *list = (GuiIRCChannelList *)findControlWithTag(0x233cd);

      list->clear();
      objIRCClient->setNotifyObject(this);
      objIRCClient->requestChannelList();
      button->active = false;
      break;
   }

   case 0x1adb1:
   {
      char buf[256];
      TextEdit *edit = (TextEdit *)findControlWithTag(0x233cc);

      edit->getText(buf);
      if (strlen(buf))
         Console->setVariable("$IRCMsg::Channel", buf);
      else
      {
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1ffea));
         root->onMessage(NULL, 0x1adb4);
         return 0;
      }

      edit = (TextEdit *)findControlWithTag(0x233d0);
      edit->getText(buf);
      if (strlen(buf))
         Console->setVariable("$IRCMsg::Key", buf);
      break;
   }

   case 0x1adb2:
      szChannel[0] = '\0';
      break;
   }

   return Parent::onMessage(sender, msg);
}

// 0x4c2784 (message 0x102d75 = IRC channel list arrived)
bool GuiIRCJoinControl::onSimMessageEvent(const SimMessageEvent *event)
{
   switch (event->message)
   {
   case 0x102d75:
   {
      char buf[256];
      VectorPtr<IRCClient::Channel *> *channels = objIRCClient->getChannelList();
      TextEdit *edit = (TextEdit *)findControlWithTag(0x233cc);
      GuiIRCChannelList *list = (GuiIRCChannelList *)findControlWithTag(0x233cd);
      GuiFancyScrollList_g *scroll = (GuiFancyScrollList_g *)findControlWithTag(0x233ce);

      if (list)
      {
         scroll->setEnabled(true);
         for (int i = 0; i < channels->size(); i++)
            list->addChannel((*channels)[i]->name, (*channels)[i]->topic, false);

         getDefaultChannelList();
         edit->getText(buf);
         list->showMatches(buf);
      }
      ActiveCtrl *button = (ActiveCtrl *)findControlWithTag(0x233cf);
      button->active = true;
      return true;
   }
   }
   return false;
}

// 0x4c285c (slot 8)
bool GuiIRCJoinControl::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      onEvent(SimMessageEvent);
   }
   return Parent::processEvent(event);
}

};
