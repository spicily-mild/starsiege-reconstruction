// Reconstruction (retail 1.000), Starsiege-only: part 1 of simGuiAdminPlayerList.cpp: retail 0x506920-0x506d38 (GuiAdminPlayerList's other
// functions, the whole of GuiAdminController, its ten Responder thunks). The head (constructor 0x506888 + onWake 0x5068ac) stays in the main file:
// onWake differs in registers only (the vptr temp of the dynamic_cast is edx in retail, eax here), so no swap line covers it. Bounds, layout, names:
// simGuiAdminPlayerList.cpp, guiAdminPlayerList_p.h.
#include <string.h>
#include "guiAdminPlayerList_p.h"
#include "PlayerManager.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "guiButton_p.h"        // the kick/ban buttons: retail casts to GuiButton (descriptor 0x4c834c; lead 2026-12-01, was ActiveCtrl: the relink linked 0x45b89c)

namespace SimGui
{

// 0x506920
void GuiAdminPlayerList::addPlayer(int id)
{
   if (!findPlayer(id))
   {
      SimManager *m = manager;
      PlayerManager::PlayerRep *r = dynamic_cast<PlayerManager *>(m->findObject(0x273))->findClient(id);
      insertEntry(r->name);
      textList[0].data = (void *) id;
      int sel;
      char had = getSelectedPlayer(sel);
      sort();
      if (had)
         selectPlayer(sel);
   }
}

// 0x5069b0
bool GuiAdminPlayerList::getSelectedPlayer(int &id)
{
   if (selectedRow == -1)
      return false;
   id = (int) textList[selectedRow].data;
   return true;
}

// 0x5069d0
void GuiAdminPlayerList::selectPlayer(int id)
{
   for (int i = 0; i < textList.size(); i++)
   {
      if (id == (int) textList[i].data)
      {
         setSelected(i);
         return;
      }
   }
   setSelected(-1);
}

// 0x506a08: swaps the row to the front and drops it
void GuiAdminPlayerList::removePlayer(int id)
{
   if (textList.size() != 0)
   {
      Entry *e = findPlayer(id);
      if (e)
      {
         Entry tmp = *e;
         *e = textList[0];
         textList[0] = tmp;
         removeFirst();
      }
   }
}

// 0x506a74
void GuiAdminPlayerList::refreshPlayer(int id)
{
   int sel;
   bool had = getSelectedPlayer(sel);
   removePlayer(id);
   addPlayer(id);
   if (had)
      selectPlayer(sel);
}

// 0x506aac
GuiTextList::Entry *GuiAdminPlayerList::findPlayer(int id)
{
   for (int i = 0; i < textList.size(); i++)
      if (id == (int) textList[i].data)
         return &textList[i];
   return 0;
}

// 0x506ae0 (the vtables come with it)
GuiAdminController::GuiAdminController()
{
   list = 0;
}

// 0x506b04: the kick and ban buttons (tags 0x1fe98, 0x1fe99) are active while a player is selected
void GuiAdminController::updateButtons()
{
   bool on = list && list->getSelectedIndex() >= 0;
   GuiButton *kick = dynamic_cast<GuiButton *>(findControlWithTag(0x1fe98));
   if (on != kick->active)
   {
      kick->active = on;
      kick->setUpdate();
   }
   GuiButton *ban = dynamic_cast<GuiButton *>(findControlWithTag(0x1fe99));
   if (on != ban->active)
   {
      ban->active = on;
      ban->setUpdate();
   }
}

// 0x506bb4, slot 43
void GuiAdminController::onPreRender()
{
   updateButtons();
}

// 0x506bbc, slot 44
void GuiAdminController::onWake()
{
   list = dynamic_cast<GuiAdminPlayerList *>(findControlWithTag(0x229ea));
}

// 0x506bf8, Responder slot 51
DWORD GuiAdminController::onMessage(SimObject *sender, DWORD msg)
{
   DWORD r;
   switch (msg)
   {
      case 0x1fe98:
      case 0x1fe99:
      {
         int id;
         if (list->getSelectedPlayer(id))
         {
            Console->setIntVariable("$Gui::PlayerIdToKickBan", id);
            Console->setVariable("$Gui::PlayerNameToKickBan", list->getSelectedText());
            Console->setBoolVariable("$Gui::Kick", msg == 0x1fe98);
            root->onMessage(0, 0x1adc9);
            r = 0;
         }
         else
            r = 0;
         break;
      }
      default:
         r = Responder::onMessage(sender, msg);
   }
   return r;
}

// 0x506c94
void GuiAdminController::playerAdded(int id)
{
   if (id != (int) manager->getId())
      if (list)
         list->addPlayer(id);
}

// 0x506cb0
void GuiAdminController::playerRemoved(int id)
{
   if (id != (int) manager->getId())
      if (list)
         list->removePlayer(id);
}

// 0x506ccc
void GuiAdminController::playerChanged(int id)
{
   if (id != (int) manager->getId())
      if (list)
         list->refreshPlayer(id);
}

};
