// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiServerInfoList, part 2 of guiServerInfo.cpp: retail 0x4fb21c-0x4fc1df (the list class: 10 functions; the row compare
// callback 0x4fb02c before it is not written in this part) and the data 0x6da3c8-0x6da677 (statics, header literals, literals, the vtable 0x6da508 and the Responder vtable 0x6da634).
// Bounds and layout: guiServerInfo.cpp, guiServerInfo.h.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (C38, in this order)
#include "grdFile.h"
#include "simAction.h"
#include "guiServerInfo.h"

// 0x6da3c8 / 0x6da3cc: the sort key and direction of the list being sorted (set by sort(), read by the row compare callback)
static int sortKeyNow = 0;
static bool sortIncNow = true;

// 0x4fb02c: the row compare callback (compareServerRows) is NOT in this part: its bytes differ from retail in one idiom (see guiServerInfo.cpp); the retail copy stays delinked.
int _USERENTRY compareServerRows(const void *pa, const void *pb);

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
