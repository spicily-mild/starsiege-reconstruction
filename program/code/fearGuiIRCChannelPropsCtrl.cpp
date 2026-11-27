// Reconstruction (retail 1.000), Starsiege-only form of Tribes FearGui::FGIRCChannelPropertiesControl
// (tribes/program/code/fearGuiIRCChannelPropsCtrl.cpp): SimGui::GuiIRCChannelPropsControl (RTTI name). Layout and names: ircBan_p.h.
// BOUNDS (evidence 2026-11-27): code 0x4c0c7c-0x4c17ec, data from 0x6cdb40 (the literals "status", "/TOPIC %s :%s" ... before the vtable 0x6cdbcc).
//  * 0x4c0c7c is the constructor (the first user of the vtables 0x6cdbcc / Responder 0x6cdca4); before it the GuiFancyList destructor 0x4c0b88
//    ends fearGuiIRCChannelList.cpp. 0x4c0cb0 dtor, 0x4c0ce4 onWake, 0x4c1100 onMessage, the type-descriptor block 0x4c1778 (108 B) and the
//    Responder thunk 0x4c17e4; 0x4c17ec is the constructor of fearGuiIRCConnect.cpp.
//  * "CUT SHORT?" (brief) is answered: the file is whole. Retail differs from the Tribes file only in details: no AssertFatal on the client, the
//    banner / toggle buttons are SimGui::GuiButton (state byte +0x3d8, set directly then setUpdate), tags are the retail numbers.
#include "ircBan_p.h"

namespace SimGui
{

// 0x4c0c7c
GuiIRCChannelPropsControl::GuiIRCChannelPropsControl()
   : objIRCClient(NULL), fCanSetTopic(false), fCanSetProps(false)
{
}

// 0x4c0cb0 (slot 7)
GuiIRCChannelPropsControl::~GuiIRCChannelPropsControl()
{
}

// 0x4c0ce4 (slot 44). Retail has no AssertFatal on the client; the button state is set directly (Tribes setMode).
void GuiIRCChannelPropsControl::onWake()
{
   char szBuf[15];
   TextEdit *edit;
   TextWrap *wrap;
   GuiButton *button;
   ActiveCtrl *control;
   IRCClient::Person *person;
   IRCClient::Channel *channel;
   IRCClient::PersonInfo *info;

   fCanSetTopic = false;
   fCanSetProps = false;
   objIRCClient = IRCClient::find(manager);

   person = objIRCClient->getMe();
   channel = objIRCClient->findChannel(NULL);

   wrap = (TextWrap *)findControlWithTag(0x23407);

   if (person && channel)
   {
      info = channel->findPerson(person->nick);

      if (info)
      {
         if (info->flags & IRCClient::PERSON_OPERATOR)
         {
            fCanSetTopic = true;
            fCanSetProps = true;
            wrap->setText(SimTagDictionary::getString(manager, 0x2000c));
         }
         else if (!(channel->flags & IRCClient::CHANNEL_TOPIC_LIMITED))
         {
            fCanSetTopic = true;
            fCanSetProps = false;

            if (info->flags & IRCClient::PERSON_SPEAKER ||
               !(channel->flags & IRCClient::CHANNEL_MODERATED))
            {
               wrap->setText(SimTagDictionary::getString(manager, 0x2000d));
            }
            else
            {
               wrap->setText(SimTagDictionary::getString(manager, 0x2000e));
            }
         }
         else
         {
            fCanSetTopic = false;
            fCanSetProps = false;

            wrap->setText(SimTagDictionary::getString(manager, 0x2000f));
         }
      }

      button = (GuiButton *)findControlWithTag(0x233fe);
      button->checked = (bool)(channel->flags & IRCClient::CHANNEL_MODERATED);
      button->setUpdate();

      button = (GuiButton *)findControlWithTag(0x233ff);
      button->checked = (bool)(!(channel->flags & IRCClient::CHANNEL_TOPIC_LIMITED));
      button->setUpdate();

      button = (GuiButton *)findControlWithTag(0x23400);
      button->checked = (bool)(channel->flags & IRCClient::CHANNEL_INVITE);
      button->setUpdate();

      button = (GuiButton *)findControlWithTag(0x23401);
      button->checked = (bool)(channel->flags & IRCClient::CHANNEL_SECRET);
      button->setUpdate();

      button = (GuiButton *)findControlWithTag(0x23402);
      button->checked = (bool)(channel->flags & IRCClient::CHANNEL_PRIVATE);
      button->setUpdate();

      edit = (TextEdit *)findControlWithTag(0x233fd);
      edit->setText(channel->topic ? channel->topic : "");

      edit = (TextEdit *)findControlWithTag(0x23404);
      if (channel->personLimit > 0)
      {
         sprintf(szBuf, "%d", channel->personLimit);
         edit->setText(szBuf);
      }
      else
      {
         edit->setText("0");
      }

      edit = (TextEdit *)findControlWithTag(0x23406);
      edit->setText(channel->key ? channel->key : "");

      button = (GuiButton *)findControlWithTag(0x23403);
      bool limited = channel->personLimit > 0;     // a named bool: the direct form compiled the setg into dl after the mov eax,edi (variant of 2026-11-27)
      button->checked = limited;
      button->setUpdate();

      button = (GuiButton *)findControlWithTag(0x23405);
      button->checked = (bool)(channel->key && strlen(channel->key));
      button->setUpdate();
   }

   control = (ActiveCtrl *)findControlWithTag(0x233fd);
   control->active = fCanSetTopic;

   control = (ActiveCtrl *)findControlWithTag(0x233fe);
   control->active = fCanSetProps;

   control = (ActiveCtrl *)findControlWithTag(0x233ff);
   control->active = fCanSetProps;

   control = (ActiveCtrl *)findControlWithTag(0x23400);
   control->active = fCanSetProps;

   control = (ActiveCtrl *)findControlWithTag(0x23401);
   control->active = fCanSetProps;

   control = (ActiveCtrl *)findControlWithTag(0x23402);
   control->active = fCanSetProps;

   control = (ActiveCtrl *)findControlWithTag(0x23403);
   control->active = fCanSetProps;

   control = (ActiveCtrl *)findControlWithTag(0x23404);
   control->active = fCanSetProps && channel && (channel->personLimit > 0);

   control = (ActiveCtrl *)findControlWithTag(0x23405);
   control->active = fCanSetProps;

   control = (ActiveCtrl *)findControlWithTag(0x23406);
   control->active = fCanSetProps && channel && (channel->key && strlen(channel->key));
}

// 0x4c1100 (Responder::onMessage, thunk 0x4c17e4; 0x1adb1 = OK)
DWORD GuiIRCChannelPropsControl::onMessage(SimObject *obj, DWORD dwMsg)
{
   switch (dwMsg)
   {
      case 0x23403:
      {
         GuiButton *button = (GuiButton *)findControlWithTag(0x23403);
         ActiveCtrl *control = (ActiveCtrl *)findControlWithTag(0x23404);

         control->active = button->checked;
         control->setUpdate();
         break;
      }

      case 0x23405:
      {
         GuiButton *button = (GuiButton *)findControlWithTag(0x23405);
         ActiveCtrl *control = (ActiveCtrl *)findControlWithTag(0x23406);

         control->active = button->checked;
         control->setUpdate();
         break;
      }

      case 0x23402:
      {
         GuiButton *button1 = (GuiButton *)findControlWithTag(0x23402);
         GuiButton *button2 = (GuiButton *)findControlWithTag(0x23401);

         if (button1->checked)
         {
            button2->checked = false;
            button2->setUpdate();
         }
         break;
      }

      case 0x23401:
      {
         GuiButton *button1 = (GuiButton *)findControlWithTag(0x23401);
         GuiButton *button2 = (GuiButton *)findControlWithTag(0x23402);

         if (button1->checked)
         {
            button2->checked = false;
            button2->setUpdate();
         }
         break;
      }

      case 0x1adb1:
      {
         unsigned int iLen = 0;
         IRCClient::Channel *channel;
         GuiButton *button;
         TextEdit *edit;
         char szTopic[256];
         char szMode[256], szText[50], szExtra[256];

         memset(szMode, '\0', 256);
         memset(szText, '\0', 50);
         memset(szExtra, '\0', 256);
         memset(szTopic, '\0', 256);

         channel = objIRCClient->findChannel(NULL);

         if (channel && stricmp(channel->name, "status"))
         {
            if (fCanSetTopic)
            {
               edit = (TextEdit *)findControlWithTag(0x233fd);
               edit->getText(szText);
               if (channel->topic == NULL || strcmp(szText, channel->topic))
               {
                  sprintf(szTopic, "/TOPIC %s :%s", channel->name, szText);
               }
            }

            if (fCanSetProps)
            {
               iLen = sprintf(szMode, "/MODE %s ", channel->name);

               button = (GuiButton *)findControlWithTag(0x23403);
               edit = (TextEdit *)findControlWithTag(0x23404);
               if (button->checked)
               {
                  edit->getText(szText);

                  if (strlen(szText) == 0)
                  {
                     strcpy(szText, "0");
                  }

                  if (atoi(szText) > 0)
                  {
                     if (!(channel->flags & IRCClient::CHANNEL_LIMITED) ||
                         (atoi(szText) != channel->personLimit))
                     {
                        sprintf(szMode + strlen(szMode), "+l %s ", szText);
                     }
                  }
                  else
                  {
                     if (channel->flags & IRCClient::CHANNEL_LIMITED)
                     {
                        strcat(szMode, "-l ");
                     }
                  }
               }
               else if (channel->flags & IRCClient::CHANNEL_LIMITED)
               {
                  strcat(szMode, "-l ");
               }

               button = (GuiButton *)findControlWithTag(0x23405);
               edit = (TextEdit *)findControlWithTag(0x23406);
               if (button->checked)
               {
                  edit->getText(szText);

                  if ((channel->flags & IRCClient::CHANNEL_HAS_KEY) &&
                      (strlen(szText) == 0 || (channel->key && strcmp(szText, channel->key))))
                  {
                     sprintf(szExtra, "/MODE %s -k %s", channel->name, channel->key);
                  }

                  if (strlen(szText) &&
                     (!(channel->flags & IRCClient::CHANNEL_HAS_KEY) ||
                        strcmp(channel->key, szText)))
                  {
                     sprintf(szMode + strlen(szMode), "+k %s ", szText);
                  }
               }
               else if ((channel->flags & IRCClient::CHANNEL_HAS_KEY) && channel->key)
               {
                  sprintf(szExtra, "/MODE %s -k %s", channel->name, channel->key);
               }

               button = (GuiButton *)findControlWithTag(0x233fe);
               if (button->checked)
               {
                  if (!(channel->flags & IRCClient::CHANNEL_MODERATED))
                  {
                     strcat(szMode, "+m");
                  }
               }
               else if (channel->flags & IRCClient::CHANNEL_MODERATED)
               {
                  strcat(szMode, "-m");
               }

               button = (GuiButton *)findControlWithTag(0x233ff);
               if (button->checked)
               {
                  if (channel->flags & IRCClient::CHANNEL_TOPIC_LIMITED)
                  {
                     strcat(szMode, "-t");
                  }
               }
               else if (!(channel->flags & IRCClient::CHANNEL_TOPIC_LIMITED))
               {
                  strcat(szMode, "+t");
               }

               button = (GuiButton *)findControlWithTag(0x23400);
               if (button->checked)
               {
                  if (!(channel->flags & IRCClient::CHANNEL_INVITE))
                  {
                     strcat(szMode, "+i");
                  }
               }
               else if (channel->flags & IRCClient::CHANNEL_INVITE)
               {
                  strcat(szMode, "-i");
               }

               button = (GuiButton *)findControlWithTag(0x23401);
               if (button->checked)
               {
                  if (!(channel->flags & IRCClient::CHANNEL_SECRET))
                  {
                     strcat(szMode, "+s");
                  }
               }
               else if (channel->flags & IRCClient::CHANNEL_SECRET)
               {
                  strcat(szMode, "-s");
               }

               button = (GuiButton *)findControlWithTag(0x23402);
               if (button->checked)
               {
                  if (!(channel->flags & IRCClient::CHANNEL_PRIVATE))
                  {
                     strcat(szMode, "+p");
                  }
               }
               else if (channel->flags & IRCClient::CHANNEL_PRIVATE)
               {
                  strcat(szMode, "-p");
               }
            }
         }

         if (strlen(szTopic))
         {
            objIRCClient->send(szTopic);
         }

         if (strlen(szExtra))
         {
            objIRCClient->send(szExtra);
         }

         if (strlen(szMode) > iLen)
         {
            objIRCClient->send(szMode);
         }
         break;
      }
   }

   return Parent::onMessage(obj, dwMsg);
}

};
