// Reconstruction (retail 1.000), Starsiege-only: part 2 of simGuiChatRecieve.cpp, retail 0x4f58cc-0x4f6317: the three chat-dispatcher helpers
// (file start) and SimGui::GuiChatController (constructor, onAdd, onRemove, removeObject, onDeleteNotify, the three client handlers, onWake,
// onKeyDown, sendChat, onMessage, the four inline virtuals and the two Responder thunks). Data 0x6d9bb0-0x6d9d27: ".dtb" ".dtf" ".sae",
// "Gui::NoAutoCreate" twice, "Dlg::Error", the type descriptor pointer, the vtable 0x6d9bfc and the Responder vtable 0x6d9cd8.
// Bounds, layout and names: simGuiChatRecieve.cpp, guiChatRecieve_p.h.
#include "grdBlock.h"
#include "grdFile.h"
#include "guiChatRecieve_p.h"

// 0x4f58cc, 0x4f5908, 0x4f5940: the same three helpers as actionCoordinator_p1.cpp (0x45915c-0x4591d0), a copy per file (own names: the originals are public)
void chatCtrlSendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

void chatCtrlSendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

void chatCtrlSendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}

extern bool teamPlay;                  // 0x6b76b8 (PlayerManager.cpp)
extern BYTE allowedTeams;              // 0x6b76bb (PlayerManager.cpp)
inline BYTE teamMask() { return !teamPlay ? 0xf : allowedTeams; }   // as in PlayerManager.cpp (retail inlines it here too)
inline BYTE teamBit(int i) { if (i >= 0 && i < 4) return 1 << i; return 0; }   // GUESS 0.2: the bit of team i, 0 outside 0..3

namespace SimGui
{

static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }
static inline PlayerManager::PlayerRep *findRep(SimManager *m, int id) { PlayerManager *pm = findPM(m); return pm ? pm->findClient(id) : 0; }
static inline bool findRep2(SimManager *m, int id, PlayerManager::PlayerRep *&rep) { PlayerManager *pm = findPM(m); return pm && (rep = pm->findClient(id)) != 0; }

// 0x4f597c
GuiChatController::GuiChatController()
{
   array = 0;
}

// 0x4f59a0 (slot 13)
bool GuiChatController::onAdd()
{
   if (!Control::onAdd())
      return false;
   return true;
}

// 0x4f59b8 (slot 14)
void GuiChatController::onRemove()
{
   Control::onRemove();
}

// 0x4f59c0 (slot 24; the same function as the twin ChatController_g::onDeleteNotify)
void GuiChatController::removeObject(SimObject *obj)
{
   if (obj == array)
      array = 0;
   Control::removeObject(obj);
}

// 0x4f59d8 (slot 18; the twin EventManager_g::onDeleteNotify)
void GuiChatController::onDeleteNotify(SimObject *obj)
{
   if (obj == array)
      array = 0;
   SimSet::onDeleteNotify(obj);
}

// 0x4f59f0: a client joined: add its button (unless it is the local client or already listed)
void GuiChatController::onClientAdded(int id)
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false) && manager->getId() != id && array)
   {
      PlayerManager *pm = findPM(manager);
      if (pm)
      {
         PlayerManager::PlayerRep *rep = pm->findClient(id);
         if (rep)
         {
            for (Control::iterator it = array->begin(); it < array->end(); it++)
               if (static_cast<GuiButton *>(*it)->value == id)
                  return;
            GuiButton *b = new GuiButton;
            manager->addObject(b);
            array->addObject(b);
            b->setStyle(4);
            b->value = id;
            b->setText(rep->name);
            b->extent.x = 0xfa;
            b->message = 0x22922;
         }
      }
   }
}

// 0x4f5b34: a client left: delete its button
void GuiChatController::onClientRemoved(int id)
{
   if (array)
   {
      for (Control::iterator it = array->begin(); it < array->end(); it++)
      {
         if (id == static_cast<GuiButton *>(*it)->value)
         {
            manager->deleteObject(*it);
            return;
         }
      }
   }
}

// 0x4f5b7c: a client changed (its name): update the text of its button
void GuiChatController::onClientChanged(int id)
{
   if (id != manager->getId() && array)
   {
      PlayerManager *pm = findPM(manager);
      if (pm)
      {
         PlayerManager::PlayerRep *rep = pm->findClient(id);
         if (rep)
         {
            for (Control::iterator it = array->begin(); it < array->end(); it++)
            {
               GuiButton *b = static_cast<GuiButton *>(*it);
               if (id == b->value)
               {
                  b->setText(rep->name);
                  return;
               }
            }
         }
      }
   }
}

// 0x4f5c28 (slot 44): find the button array and fill it
void GuiChatController::onWake()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      array = dynamic_cast<GuiActiveArray *>(findControlWithTag(0x22922));
      if (array)
      {
         array->cellSize = Point2I(0xff, 0xf);
         array->gap = Point2I(0, 0);
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b, Point2I(0, 0));
         b->setStyle(4);
         b->value = 4;
         b->checked = true;
         b->setUpdate();
         b->setText(SimTagDictionary::getString(manager, 0x1fcf0));
         b->message = 0x22922;
         b->extent.x = 0xfa;
         if (teamPlay)
         {
            BYTE mask = teamMask();
            int value = 0;
            int tag = 0x1fcf1;
            int row = 1;
            for (int i = 0; i < 4; i++, value++, tag++)
            {
               if (teamBit(i) & mask)
               {
                  b = new GuiButton;
                  manager->addObject(b);
                  array->addObject(b, Point2I(0, row++));
                  b->setStyle(4);
                  b->value = value;
                  b->setText(SimTagDictionary::getString(manager, tag));
                  b->message = 0x22922;
                  b->extent.x = 0xfa;
               }
            }
         }
         PlayerManager *pm = findPM(manager);
         if (pm)
         {
            Vector<PlayerManager::PlayerRep *> *v = &pm->clients;
            for (int i = 0; i < v->size(); i++)
            {
               if ((*v)[i]->id != manager->getId())
               {
                  b = new GuiButton;
                  manager->addObject(b);
                  array->addObject(b);
                  b->setStyle(4);
                  b->value = (*v)[i]->id;
                  b->setText((*v)[i]->name);
                  b->message = 0x22922;
                  b->extent.x = 0xfa;
               }
            }
         }
      }
   }
}

// 0x4f5f2c (slot 52): Enter sends the text of the edit field (tag 0x1fc63), Escape clears it
void GuiChatController::onKeyDown(const Event &event)
{
   GuiTextEdit *edit = (GuiTextEdit *) findControlWithTag(0x1fc63);
   if (edit)
   {
      switch (edit->lastKey)
      {
         case 0x1c:
         {
            char text[256];
            edit->getText(text);
            char *p = text;
            while (*p && isspace(*p))
               p++;
            if (*p)
            {
               for (char *q = p; *q; q++)
                  if (*q == '"')
                     *q = '\'';
               if (sendChat(p))
                  edit->setText("");
               edit->lastKey = 0x39;
               return;
            }
            break;
         }
         case 1:
            edit->setText("");
            edit->lastKey = 0x39;
            return;
      }
   }
   Responder::onKeyDown(event);
}

// 0x4f5fec: send a chat line to the checked targets; false (with the error dialog) when none is checked
bool GuiChatController::sendChat(const char *text)
{
   ActionCoordinator *ac = ActionCoordinator::find(manager);
   if (ac && ac->chatFlooded())
      return true;
   Control::iterator it;
   GuiButton *b;
   for (it = array->begin(); it < array->end(); it++)
   {
      b = static_cast<GuiButton *>(*it);
      if (b->value == 4 && b->checked)
      {
         chatCtrlSendDelayed(manager, 0xf, 0, text, 0, 0.0f);
         return true;
      }
   }
   BYTE mask = 0;
   bool sent = false;
   for (it = array->begin(); it < array->end(); it++)
   {
      b = static_cast<GuiButton *>(*it);
      if (b->checked)
      {
         switch (b->value)
         {
            case 4: break;
            case 0: mask |= 1; break;
            case 1: mask |= 2; break;
            case 2: mask |= 4; break;
            case 3: mask |= 8; break;
         }
      }
   }
   if (mask != 0)
   {
      chatCtrlSendDelayed(manager, mask, 0, text, 0, 0.0f);
      sent = true;
   }
   for (it = array->begin(); it < array->end(); it++)
   {
      b = static_cast<GuiButton *>(*it);
      if (b->checked)
      {
         switch (b->value)
         {
            case 0: case 1: case 2: case 3: case 4:
               break;
            default:
            {
               PlayerManager *pm = findPM(manager);
               if (pm)
               {
                  PlayerManager::PlayerRep *rep = pm->findClient(b->value);
                  if (rep && (rep->team & mask) == 0)
                  {
                     chatCtrlSendDelayed(manager, b->value, 0, text, 0, 0.0f);
                     sent = true;
                  }
               }
            }
         }
      }
   }
   if (mask == 0 && sent)
      chatCtrlSendDelayed(manager, manager->getId(), 0, text, 0, 0.0f);
   if (!sent)
   {
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x20039));
      root->onMessage(0, 0x1adb4);
      return false;
   }
   return true;
}

// 0x4f623c (slot 51): a click on one of the target buttons: "all" and the others exclude each other
DWORD GuiChatController::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x22922:
      {
         GuiButton *clicked = dynamic_cast<GuiButton *>(sender);
         if (clicked)
         {
            bool all = clicked->value == 4;
            for (Control::iterator it = array->begin(); it < array->end(); it++)
            {
               GuiButton *b = static_cast<GuiButton *>(*it);
               if (all)
               {
                  if (b->value != 4)
                  {
                     b->checked = false;
                     b->setUpdate();
                  }
               }
               else if (b->value == 4)
               {
                  b->checked = false;
                  b->setUpdate();
               }
            }
         }
      }
   }
   return Responder::onMessage(sender, msg);
}

};
