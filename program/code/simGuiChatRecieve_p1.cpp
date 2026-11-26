// Reconstruction (retail 1.000), Starsiege-only: part 1 of simGuiChatRecieve.cpp, retail 0x4f50ec-0x4f57d7: the three chat-dispatcher helpers (file
// start), SimGui::GuiChatRecieve (constructor, onAdd, onRemove, onRender, resize, onPreRender, onWake, layout, addMessage) and the eight
// Responder thunks 0x4f5790-0x4f57d0. Data 0x6d9a2c-0x6d9baf: ".sae" ".dtb" ".dtf", the line colour tags and format strings, the type descriptor
// pointer, the vtable 0x6d9a5c and the Responder vtable 0x6d9b6c. Bounds, layout and names: simGuiChatRecieve.cpp, guiChatRecieve_p.h.
#include "guiChatRecieve_p.h"
#include "grdBlock.h"
#include "grdFile.h"

// 0x4f50ec, 0x4f5128, 0x4f5160: the same three helpers as actionCoordinator_p1.cpp (0x45915c-0x4591d0), a copy per file; unused here but emitted (own names: the originals are public)
void chatRecvSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

void chatRecvSendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

void chatRecvSendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}

static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // as in actionCoordinator.cpp

namespace SimGui
{

// 0x4f519c
GuiChatRecieve::GuiChatRecieve()
{
   scroll = 0;
   list = 0;
   followBottom = true;
}

// 0x4f51d0 (slot 13)
bool GuiChatRecieve::onAdd()
{
   if (!SimpleText::onAdd())
      return false;
   scroll = new GuiScrollCtrl;
   scroll->forceHScrollBar = 1;
   scroll->forceVScrollBar = 0;
   scroll->pbaTag = 0x29811;
   manager->addObject(scroll);
   addObject(scroll);
   list = new Control;
   manager->addObject(list);
   scroll->addObject(list);
   list->setStable(true);
   manager->assignId(this, 0x27f);
   resize(position, extent);
   return true;
}

// 0x4f52b4 (slot 44): show the lines already received (object 0x287 holds the chat messages, newest first)
void GuiChatRecieve::onWake()
{
   SimManager *mgr = manager;
   SimObjectList &msgs = static_cast<HudMsgSet *>(mgr->findObject(0x287))->items();
   for (int i = msgs.size() - 1; i >= 0; i--)
      addMessage(reinterpret_cast<HudChatMsg *>(msgs[i]), false);
}

// 0x4f52f4 (slot 30; the same function as the twin ComboPopUp::onRender)
void GuiChatRecieve::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   renderChildControls(sfc, offset, updateRect);
}

// 0x4f5318 (slot 14)
void GuiChatRecieve::onRemove()
{
   Control::onRemove();
}

// 0x4f5320 (slot 32)
void GuiChatRecieve::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   position = newPosition;
   extent = newExtent;
   scroll->position.set(0, 0);
   scroll->extent = extent;
   list->extent.x = 0x203;
   layout();
   setUpdate();
}

// 0x4f539c (slot 43): follow the newest line while its bottom is inside the view
void GuiChatRecieve::onPreRender()
{
   if (list->size() != 0)
   {
      SimObject **e = list->end();
      e--;
      followBottom = static_cast<Control *>(*e)->position.y + list->position.y < scroll->extent.y;
   }
}

// 0x4f53ec: stack the lines, size the list and keep the view at the newest line (or where it was)
void GuiChatRecieve::layout()
{
   Point2I oldPos = list->position;
   int y = 0;
   Point2I oldExt = list->extent;
   TextFormat *t = 0;
   for (Control::iterator it = list->begin(); it < list->end(); it++)
   {
      t = static_cast<TextFormat *>(*it);
      t->position.set(0, y);
      t->extent.y = t->getHeight();
      y += t->extent.y - 4;
   }
   if (list->size() == 0)
      list->extent.y = 10;
   else
      list->extent.y = y + 6;
   list->position.set(0, 0);
   if (list->extent.y > scroll->extent.y)
   {
      if (followBottom)
         list->position.y = scroll->extent.y - list->extent.y;
      else
      {
         list->position.y = oldPos.y - (list->extent.y - oldExt.y) + t->extent.y;
         if (list->position.y > 0)
            list->position.y = 0;
         if (scroll->extent.y - list->extent.y > list->position.y)
            list->position.y = scroll->extent.y - list->extent.y;
      }
   }
   list->resize(list->position, list->extent);
}

// 0x4f5584: add one chat line (the same code as HudMtrChatRecieve::addLine, simGuiHudChat.cpp)
void GuiChatRecieve::addMessage(HudChatMsg *msg, bool sound)
{
   GuiTextFormat *t;
   SimObject *first;
   if (list->size() >= 30)
   {
      first = *list->begin();
      t = dynamic_cast<GuiTextFormat *>(first);
      list->removeObject(t);
   }
   else
   {
      t = new GuiTextFormat;
      manager->addObject(t);
      setFontSet(t, 0x251e0);
   }
   list->addObject(t);
   t->extent.x = list->extent.x;
   char buf[1024];
   if (hudLocalId(manager) == msg->targetId)
      strcpy(buf, "<F0>");
   else if (msg->senderId == 0x800)
      strcpy(buf, "<F3>");
   else
      strcpy(buf, "<F4>");
   if (msg->senderId == 0x800)
      strcpy(buf, msg->text);
   else
   {
      PlayerManager *pm = findPM(manager);
      PlayerManager::PlayerRep *rep = pm->findClient(msg->senderId);
      if (rep && msg->senderId != msg->targetId)
         sprintf(buf + 4, "%s: %s", rep->name, msg->text);
      else
         sprintf(buf + 4, "%s", msg->text);
   }
   t->formatControlString(buf, t->extent.x, false, true);
   layout();
   if (sound)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *) m->findObject(0x15);
      if (sfx)
         sfx->play(0x70ac8);
   }
}

};
