// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiAdminPlayerList and SimGui::GuiAdminController (run `adminplayerl`, 2026-12-01).
// File name a GUESS. BOUNDS (evidence): starts at the constructor 0x506888 (the function before, 0x506858, is GuiShutDownNotifyController::processEvent
// [vtable slot 8 of another class, no private data]); ends with the ten Responder thunks of the controller 0x506ce8-0x506d38; 0x506d40 is the
// helper set (helperSet_506d40.cpp). Data 0x6dbc77 (the three console variable names) up to the vtables 0x6dbcc0 / 0x6dbde8 (the class
// vtable users are 0x506ae0 and 0x506888). Layout and names: guiAdminPlayerList_p.h.
#include <string.h>
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"
#include "guiAdminPlayerList_p.h"
#include "PlayerManager.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "simGuiActiveCtrl.h"

namespace SimGui
{

// 0x506888 (the vtables come with it)
GuiAdminPlayerList::GuiAdminPlayerList()
{
   noDuplicates = false;
}

static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }
// 0x5068ac, slot 44 (b_shutdown 2026-12-03: the dynamic_cast sits in a static inline helper findPM, which makes the vptr temp edx: strict 100%, a guess at the 1999 shape): every player but the local one
void GuiAdminPlayerList::onWake()
{
   Parent::onWake();
   PlayerManager *pm = findPM(manager);
   if (pm)
   {
      Vector<PlayerManager::PlayerRep *> &clients = pm->clients;
      for (int i = 0; i < clients.size(); i++)
      {
         if (clients[i]->id != manager->getId())
            addPlayer(clients[i]->id);
      }
   }
}

};
