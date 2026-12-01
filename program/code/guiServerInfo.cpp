// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiServerInfoController and SimGui::GuiServerInfoList: whole-file DRAFT of two 1999 files
// in retail address order (guiServerInfo_p1.cpp and guiServerInfo_p2.cpp are the parts cut from it by recon/program/tools_srvinfo/mkparts.py; the
// lead's swaps lines come from the parts). Layout and names (all GUESSES except the RTTI names): guiServerInfo.h.
// BOUNDS (evidence, srvinfo 2026-11-23): this is TWO files, not one.
//  * File A (controller): code 0x4fa8c4-0x4faf37 (constructor, onWake = vtable slot 44, four client handlers 0x4fada0/0x4fae34/0x4faec8/0x4faedc,
//    showMissionName 0x4faef0), then the compiler's inline helper block 0x4faf38-0x4fb02b (the Axis/Timer helper set: float getters, Timer::reset and
//    getElapsed callers; not written, the delinker keeps it; it is the END block of file A, the controller has no Responder thunks of its own).
//    Data 0x6da280-0x6da3c7: ".dtb" ".dtf" ".sae" (C38), "Gui::NoAutoCreate", the type descriptor pointer, the vtable 0x6da2b0 (51 slots), the
//    Responder vtable 0x6da384 (entries are Control's thunks in other files). The previous file's Responder vtable ends at 0x6da280.
//  * File B (list): code 0x4fb02c-0x4fc40b: the row compare callback 0x4fb02c (qsort callback pushed by sort(), no strings), the constructor 0x4fb21c
//    (first user of vtable 0x6da508), onAdd, sort, onRemove, onRenderCell, onWake, addClient/updateClient/removeClient/updateVehicle, the Vector<ServerInfo>
//    dtor/ctor/resize triple 0x4fc1e0/0x4fc210/0x4fc22c (48/28/152 B, template output), the ten 8-byte Responder thunks 0x4fc2c8-0x4fc317 (each `add eax,-0x6c / jmp`
//    to an ActiveCtrl/GuiFancyList Responder override) and the 244 B helper block 0x4fc318-0x4fc40b (as file A's end block; not written).
//    Data 0x6da3c8-0x6da677: the two statics of the compare callback (sort key 0x6da3c8, direction 0x6da3cc), ".dtb" ".dtf" ".sae", the "$client::GFLServerInfo*"
//    literals, "%d" "%.2f" "%.2f", the type descriptor pointer, the vtable 0x6da508 (73 slots) and the Responder vtable 0x6da634.
//  * 0x4fc40c is the next file's constructor (GuiFireChainController); its data starts at 0x6da678 (".sae" ".dtb" ".dtf").
// NOT in the parts: the compare callback (one idiom differs, see its comment) and the five controller functions 0x4fada0-0x4faf37, which
// waitRoomDelegate_p5 calls under placeholder names (SimGui::PageB_g::m4fada0 ...): swapping them gives UNRESOLVED-AFTER-SWAP until that file is renamed.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" (C38)
#include "grdFile.h"
#include "simAction.h"
#include "guiServerInfo.h"

namespace SimGui
{

// 0x4fa8c4
GuiServerInfoController::GuiServerInfoController()
{
   scroll = 0;
   list = 0;
}

// 0x4fa8f0 (slot 44): build the list and show the server's settings
void GuiServerInfoController::onWake()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      scroll = new GuiFancyScrollList;
      scroll->position.set(6, 0x65);
      scroll->extent.set(0x210, 0xbb);
      manager->addObject(scroll);
      addObject(scroll);
      list = new GuiServerInfoList;
      manager->addObject(list);
      list->onWake();
      scroll->setList(list);
      scroll->resize(scroll->position, scroll->extent);
      SimpleText *text = dynamic_cast<SimpleText *>(findControlWithTag(0x22986));
      if (text)
         text->setText(curMission);
      text = dynamic_cast<SimpleText *>(findControlWithTag(0x22987));
      if (text)
         text->setText(SimTagDictionary::getString(manager, teamPlay ? 0x1fc35 : 0x1fc34));
      text = dynamic_cast<SimpleText *>(findControlWithTag(0x22991));
      if (text)
         text->setText(SimTagDictionary::getString(manager, dropInProgress ? 0x1fc08 : 0x1fc09));
      GuiStatusDisp *disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x22988));
      if (disp)
         disp->setIntValue(0, techLevelLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298e));
      if (disp)
         disp->setIntValue(0, fragLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x22990));
      if (disp)
         disp->setIntValue(0, spawnLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298f));
      if (disp)
         disp->setIntValue(0, timeLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x22989));
      if (disp)
         disp->setValue(0, combatValueLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298b));
      if (disp)
         disp->setValue(0, massLimit);
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298c));
      if (disp)
      {
         disp->setVisible(teamPlay);
         disp->setValue(0, teamMassLimit);   // tag 0x2298c IDSIC_MAX_MASS_PER_TEAM; retail reads 0x6b76b4, which ESCSDelegate::onAdd 0x45e772 fills from $server::TeamMassLimit; was teamCombatValueLimit
      }
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298a));
      if (disp)
      {
         disp->setVisible(teamPlay);
         disp->setValue(0, teamCombatValueLimit);   // tag 0x2298a IDSIC_MAX_COMBAT_VALUE_PER_TEAM (tables/tag_refs_retail.csv); was teamMassLimit (names crossed, 2026-11-30)
      }
      disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298d));
      if (disp)
      {
         disp->setIntValue(1, maxPlayers);
         PlayerManager *pm = getPM(manager);
         if (pm)
         {
            Vector<SIPlayerRep *> *v = &pm->clients;
            disp->setIntValue(0, v->size());
         }
      }
   }
}

// 0x4fada0
void GuiServerInfoController::onClientAdded(int id)
{
   if (list)
      list->addClient(id);
   GuiStatusDisp *disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298d));
   if (disp)
   {
      PlayerManager *pm = getPM(manager);
      if (pm)
      {
         Vector<SIPlayerRep *> *v = &pm->clients;
         disp->setIntValue(0, v->size());
      }
   }
}

// 0x4fae34
void GuiServerInfoController::onClientRemoved(int id)
{
   if (list)
      list->removeClient(id);
   GuiStatusDisp *disp = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x2298d));
   if (disp)
   {
      PlayerManager *pm = getPM(manager);
      if (pm)
      {
         Vector<SIPlayerRep *> *v = &pm->clients;
         disp->setIntValue(0, v->size());
      }
   }
}

// 0x4faec8
void GuiServerInfoController::onClientChanged(int id)
{
   if (list)
      list->updateClient(id);
}

// 0x4faedc
void GuiServerInfoController::onVehicleChanged(int id)
{
   if (list)
      list->updateVehicle(id);
}

// 0x4faef0
void GuiServerInfoController::showMissionName()
{
   SimpleText *text = dynamic_cast<SimpleText *>(findControlWithTag(0x22986));
   if (text)
      text->setText(curMission);
}

};

// 0x6da3c8 / 0x6da3cc: the sort key and direction of the list being sorted (set by sort(), read by the row compare callback)
static int sortKeyNow = 0;
static bool sortIncNow = true;

// 0x4fb02c: qsort callback, compares two rows by the column being sorted (GUESS 0.4); ties fall through to the player id.
// DIFFERENCE (stop rule, two rounds + the permuter): 495 B retail, 493 B here, one idiom: for column 0 (the ready flag) retail computes `less = !a->ready`
// as `movsx ebx,al / cmp ebx,1 / sbb ebx,ebx / neg ebx`; bcc here gives `test al,al / sete bl / and ebx,1` for every spelling tried (bool/char/int casts,
// ==0, <1, ternary, if chain). Everything else of the function is identical.
int _USERENTRY compareServerRows(const void *pa, const void *pb)
{
   const ServerInfo *a = (const ServerInfo *) pa;
   const ServerInfo *b = (const ServerInfo *) pb;
   bool tie = false;
   bool less = true;
   switch (sortKeyNow)
   {
      case 0:
         if (a->ready == b->ready)
            tie = true;
         else
            less = !a->ready;
         break;
      case 1:
         {
            int c = stricmp(a->name, b->name);
            if (c == 0)
               tie = true;
            else
               less = c < 0;
         }
         break;
      case 2:
         {
            int c = stricmp(a->squad, b->squad);
            if (c == 0)
               tie = true;
            else
               less = c < 0;
         }
         break;
      case 3:
         if (a->vehicleName == b->vehicleName)
            tie = true;
         else if (a->vehicleName == 0)
            less = true;
         else if (b->vehicleName == 0)
            less = false;
         else
         {
            int c = stricmp(a->vehicleName, b->vehicleName);
            if (c == 0)
               tie = true;
            else
               less = c < 0;
         }
         break;
      case 4:
         if (a->level == b->level)
            tie = true;
         else
            less = a->level < b->level;
         break;
      case 5:
         if (a->f94 == b->f94)
            tie = true;
         else
            less = a->f94 < b->f94;
         break;
      case 6:
         if (a->f90 == b->f90)
            tie = true;
         else
            less = a->f90 < b->f90;
         break;
      case 7:
         if (a->team == b->team)
            tie = true;
         else
            less = a->team < b->team;
         break;
   }
   if (tie)
      less = b->id > a->id;
   if (less)
   {
      int r = -1;
      if (!sortIncNow)
         r += 2;
      return r;
   }
   int r = 1;
   if (!sortIncNow)
      r += -2;
   return r;
}

namespace SimGui
{

// 0x4fb21c
GuiServerInfoList::GuiServerInfoList()
   : servers(5)
{
   numColumns = 8;
   fixedSize.set(2, 1);
   fontNameTagHL = 0x251de;
   fontNameTagDisabled = 0x251df;
   numRows = 0;
   varPrefix = "$client::GFLServerInfo";
}

// 0x4fb28c
bool GuiServerInfoList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   strcpy(columns[0].name, SimTagDictionary::getString(manager, 0x1fc06));
   setColumnLimits(0, 30, 300);
   setColumnWidth(0, Console->getIntVariable("$client::GFLServerInfo0", 75));
   strcpy(columns[1].name, SimTagDictionary::getString(manager, 0x1fcf6));
   setColumnLimits(1, 30, 300);
   setColumnWidth(1, Console->getIntVariable("$client::GFLServerInfo1", 160));
   int col = 2;
   if (teamPlay)
   {
      strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fcf8));
      setColumnLimits(col, 30, 300);
      setColumnWidth(col, Console->getIntVariable("$client::GFLServerInfo7", 60));
      columns[col++].id = 7;
   }
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fcf7));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLServerInfo2", 160));
   columns[col++].id = 2;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fcf9));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLServerInfo3", 160));
   columns[col++].id = 3;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fcfa));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLServerInfo4", 120));
   columns[col++].id = 4;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fcfb));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLServerInfo5", 100));
   columns[col++].id = 5;
   strcpy(columns[col].name, SimTagDictionary::getString(manager, 0x1fcfc));
   setColumnLimits(col, 30, 300);
   setColumnWidth(col, Console->getIntVariable("$client::GFLServerInfo6", 140));
   columns[col++].id = 6;
   numColumns = col;
   sortKey = Console->getIntVariable("$client::GFLServerInfoSort", 1);
   if (numColumns <= sortKey)
      sortKey = 0;
   sortIncreasing = Console->getBoolVariable("$client::GFLServerInfoSortInc", true);
   sort();
   loadColumns();
   return true;
}

// 0x4fb724
void GuiServerInfoList::sort()
{
   sortKeyNow = sortKey;
   sortIncNow = sortIncreasing;
   if (servers.size() > 2)
      m_qsort(&servers[1], servers.size() - 1, sizeof(ServerInfo), compareServerRows);
}

// 0x4fb768
void GuiServerInfoList::onRemove()
{
   for (int i = 0; i < servers.size(); i++)
   {
      delete [] servers[i].vehicleName;
      servers[i].vehicleName = 0;
   }
   Parent::onRemove();
}

// 0x4fb7b4: draw one cell of a row: the ready mark, the name, the squad, the vehicle, its level, its numbers or the team colour
void GuiServerInfoList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   GFXFont *font = (row == selectedRow) ? hFontHL : hFontDisabled;
   bool drawText = true;
   const char *text = 0;
   char buf[128];
   switch (columns[col].id)
   {
      case 0:
         text = servers[row].ready ? SimTagDictionary::getString(manager, 0x1fcf5) : 0;
         break;
      case 1:
         text = servers[row].name;
         break;
      case 2:
         text = servers[row].squad;
         break;
      case 3:
         text = servers[row].vehicleName;
         break;
      case 4:
         sprintf(buf, "%d", servers[row].level);
         text = buf;
         break;
      case 5:
         sprintf(buf, "%.2f", servers[row].f94);
         text = buf;
         break;
      case 6:
         sprintf(buf, "%.2f", servers[row].f90);
         text = buf;
         break;
      case 7:
         {
            drawText = false;
            RectI r(pos.x + 3, pos.y + 3, pos.x + 30, pos.y + cellHeight - 4);
            int tag = 0;
            switch (servers[row].team)
            {
               case 1: tag = 0xe8; break;
               case 4: tag = 0xeb; break;
               case 2: tag = 0xe9; break;
               case 8: tag = 0xea; break;
            }
            if (tag)
               sfc->drawRect3d_f(&r, 1.0f, tag);
         }
         break;
   }
   if (drawText && text && *text)
   {
      Point2I textPos(4, ((cellHeight - font->getHeight()) >> 1) - 3);
      textPos += pos;
      sfc->drawText_p(font, &textPos, text);
   }
   Parent::onRenderCell(sfc, col, pos, row);
}

// 0x4fbab4 (slot 44): the local client's row first, then every client the player manager knows
void GuiServerInfoList::onWake()
{
   ServerInfo local;
   local.id = manager->getId();
   local.ready = false;
   local.name[0] = 0;
   local.squad[0] = 0;
   local.vehicleName = 0;
   local.f90 = 0;
   local.f94 = 0;
   local.level = 0;
   local.team = 0;
   servers.push_front(local);
   setNumRows(servers.size());
   PlayerManager *pm = getPM(manager);
   if (pm)
   {
      Vector<SIPlayerRep *> *v = &pm->clients;
      for (int i = 0; i < v->size(); i++)
      {
         addClient((*v)[i]->id);
         updateVehicle((*v)[i]->id);
      }
   }
}

// 0x4fbbcc: add (or refresh) the row of a client
void GuiServerInfoList::addClient(SimObjectId id)
{
   PlayerManager *pm = getPM(manager);
   if (pm)
   {
      SIPlayerRep *rep = pm->findClient(id);
      if (rep)
      {
         for (int i = 0; i < servers.size(); i++)
         {
            if (id == servers[i].id)
            {
               updateClient(id);
               return;
            }
         }
         ServerInfo s;
         s.id = id;
         s.ready = rep->ready;
         strcpy(s.name, rep->name);
         strcpy(s.squad, rep->squad);
         s.vehicleName = 0;
         s.team = rep->team;
         if (id == manager->getId())
         {
            servers.erase(0);
            servers.push_front(s);
         }
         else
            servers.push_back(s);
         setNumRows(servers.size());
         sort();
         setUpdate();
      }
   }
}

// 0x4fbdbc: copy a client's ready flag, name, squad and team into its row
void GuiServerInfoList::updateClient(SimObjectId id)
{
   PlayerManager *pm = getPM(manager);
   if (pm)
   {
      SIPlayerRep *rep = pm->findClient(id);
      if (rep)
      {
         int i = 0;
         for (ServerInfo *p = servers.address(); i < servers.size(); i++, p++)
            if (p->id == id)
               break;
         if (i != servers.size())
         {
            servers[i].id = id;
            servers[i].ready = rep->ready;
            strcpy(servers[i].name, rep->name);
            strcpy(servers[i].squad, rep->squad);
            servers[i].team = rep->team;
            sort();
            setUpdate();
         }
      }
   }
}

// 0x4fbf0c: remove the row of a client (the local client's row stays)
void GuiServerInfoList::removeClient(SimObjectId id)
{
   if (id != manager->getId())
   {
      for (int i = 0; i < servers.size(); i++)
      {
         if (id == servers[i].id)
         {
            delete [] servers[i].vehicleName;
            servers[i].vehicleName = 0;
            servers.erase(i);
            setNumRows(servers.size());
            return;
         }
      }
      sort();
      setUpdate();
   }
}

// 0x4fbfdc: load a client's vehicle from the data it sent and show its name and numbers in the row
void GuiServerInfoList::updateVehicle(SimObjectId id)
{
   PlayerManager *pm = getPM(manager);
   if (pm)
   {
      SIPlayerRep *rep = pm->findClient(id);
      if (rep)
      {
         int i = 0;
         for (ServerInfo *p = servers.address(); i < servers.size(); i++, p++)
            if (p->id == id)
               break;
         if (i != servers.size())
         {
            SIVehicle *veh;
            bool none = false;
            if (rep->vehicleDataSize == 0 || rep->vehicleData == 0)
               none = true;
            else
            {
               veh = loadVehicleFromMemory(rep->vehicleDataSize, rep->vehicleData);
               if (!veh)
                  none = true;
            }
            delete [] servers[i].vehicleName;
            servers[i].vehicleName = 0;
            if (none)
            {
               servers[i].f90 = 0;
               servers[i].f94 = 0;
               servers[i].level = 0;
            }
            else
            {
               SIVehDef *def = findVehicleDefinition(veh->definitionId);
               if (def)
               {
                  const char *name = SimTagDictionary::getString(manager, def->nameTag);
                  if (name && *name)
                  {
                     servers[i].vehicleName = new char[strlen(name) + 1];
                     strcpy(servers[i].vehicleName, name);
                  }
                  servers[i].level = veh->i41c;
                  servers[i].f90 = veh->f418;
                  servers[i].f94 = veh->f414;
               }
               delete veh;
            }
            sort();
            setUpdate();
         }
      }
   }
}

};
