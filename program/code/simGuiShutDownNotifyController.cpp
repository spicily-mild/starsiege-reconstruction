// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiShutDownNotifyController (run `shutdownnoti`, 2026-12-01). File name a GUESS.
// Layout and names: guiShutDownNotifyController_p.h.
// BOUNDS (evidence): starts at 0x506668 (onWake, 12 B): the ten Responder thunks 0x506618-0x506660 before it end the GuiActionList file
// (guiActionList.cpp says so). Ends with processEvent 0x506858 (48 B): the next function 0x506888 is the constructor of
// GuiAdminPlayerList (simGuiAdminPlayerList.cpp starts there). This class's constructor and vtable 0x6d5614 are in other files (vtable
// users are only the 0x5066c8 event allocation: Persistent bases). Data 0x6dbc34: the tag table (two ints), ".sae" (C38 header), then
// the literals "messageBox(0, \"%s\", true);" and "Dlg::Error" up to 0x6dbc68; ".dtb" at 0x6dbc68 belongs to the next file.
#include "simAction.h"          // ".sae" literal (C38)
#include "guiShutDownNotifyController_p.h"

// the two panel tags (retail 0x6dbc34; GUESS names)
struct PanelTags { int v[2]; };
static PanelTags panelTags = { { 0x223bf, 0x223be } };

namespace SimGui
{

// 0x506668 (slot 44)
void GuiShutDownNotifyController::onWake()
{
   showPanel(0x223be);
}

// 0x506674: show the panel with this tag, hide the other (GUESS 0.3)
void GuiShutDownNotifyController::showPanel(int tag)
{
   PanelTags t = panelTags;
   for (int i = 0, *p = t.v; i < 2; i++, p++)
      findControlWithTag(*p)->setVisible(*p == tag);
}

// 0x5066c8 (slot 51)
DWORD GuiShutDownNotifyController::onMessage(SimObject *sender, DWORD msg)
{
   char buf[256];

   if (msg == 0x2338c)
   {
      GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(findControlWithTag(0x2338b));
      edit->getText(buf);
      int n = strlen(buf);
      bool ok = n != 0;
      if (ok)
      {
         ok = false;
         for (int i = 0; i < n; i++)
            if (!isspace(buf[i]))
            {
               ok = true;
               break;
            }
      }
      if (ok)
      {
         Console->evaluatef("messageBox(0, \"%s\", true);", buf);
         showPanel(0x223bf);
         SimMessageEvent::post(this, manager->getCurrentTime() + 2.0f, 0);
      }
      else
      {
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fe73));
         root->onMessage(NULL, 0x1adb4);
      }
   }
   return Parent::onMessage(sender, msg);
}

// 0x506858 (slot 8)
bool GuiShutDownNotifyController::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimMessageEventType:
      {
         const SimMessageEvent *e = static_cast<const SimMessageEvent *>(event);
         if (e->message == 0)
         {
            onMessage(this, 0x223c0);
            return true;
         }
         break;
      }
   }
   return Parent::processEvent(event);
}

};
