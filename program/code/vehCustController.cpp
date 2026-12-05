// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiVehCustController, the vehicle customisation screen ("vehicle lab"), WHOLE-FILE draft in
// retail address order; the lead's swaps lines cut it into parts at function starts (vehCustController_pN.cpp are the parts that matched).
// BOUNDS (evidence, decided from the code; file name GUESS 0.3): the file starts at the constructor 0x4ee97c. The 0x4ee880-0x4ee97c block before it
// (252 B: a getElapsed/reset helper pair and the eight Responder thunk starts 0x4ee89c..0x4ee960) is the standard GUI-file END block of the previous file
// (SimGui::GuiPlayerInfoController, 0x4ee64c..); the previous file's _DATA ends at 0x6d9098 (its Responder vtable). This file's _DATA starts there:
// 0x6d9098.. the zero templates of the local `char x[81] = ""` initialisers (0x4f1004 copies 20 dwords + 1 byte from 0x6d9098) and of the other
// local initialisers (0x6d90ec..0x6d9134, owned by the functions that were not written), then the int table 0x6d913c (six ints 8..13, read by 0x4f1fa0),
// then the default-argument literals ".dtb .dtf .sae" at 0x6d9154 (grdBlock.h, grdFile.h, simAction.h in that order, BORLAND_QUIRKS C38), then the literals
// in function order (0x6d9163 "Dlg::Status" of 0x4eed6c ... 0x6d931f), the type-descriptor words and the vtable 0x6d9330 (52 slots), then the Responder
// vtable 0x6d9408. The file ends with the static constructor/destructor pair of the file-level Inventory (0x4f26b4, 0x4f26c0), the Responder::onMessage thunk
// 0x4f26d0 (add eax,-0x6c; jmp 0x4f10e0), the inline communal functions that follow it (0x4f26d8.., a float getter, a pointer clearer and more) and the
// other thunks to 0x4f27cc. GuiStatusDisp's constructor 0x4f27cc (the vtable user of SimGui::GuiStatusDisp, base SimpleText) is the HEAD of the NEXT file,
// whose swapped twin 0x4f2838 (GuiStatusDisp::onAdd) follows it; the two setters this file calls (0x4f2878 setIntValue, 0x4f289c setValue) belong to it.
// Not written (see recon/notes/reports/vehcust_2026-11-22.md): updatePanel 0x4efa34, calculateVehicleStats 0x4f0184, onMessage 0x4f10e0 (3,364 B, slot 51).
// Function names: the vtable overrides are the base classes' names; the vehicleLab__* names are the retail scripting-table names; everything else is a
// GUESS (0.3), see vehCustController_p.h for the layout evidence. Swapped parts (vehCustController_p1 .. p10) are cut from this draft by
// recon/program/tools_vehcust/mkparts.py; the functions in the draft that are not in a part are DIFF or functional (see the report).
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal of the code (C38)
#include "grdFile.h"
#include "simAction.h"
#include "vehCustController_p.h"

static int weaponGroupIds[6] = { 8, 9, 10, 11, 12, 13 };   // retail 0x6d913c (GUESS name: the six weapon mount slot type numbers 8..13)
#define IDITG_VEHCUST 0x10c8f2                               // the description tag every inspect value of this control carries (GUESS name)
SaveGame::Inventory labInventory;           // retail 0x720d64 (static constructor 0x4f26b4, destructor 0x4f26c0); counts the vehicle lab has used


namespace SimGui
{

// 0x4ee97c
GuiVehCustController::GuiVehCustController()
{
   vehicle = 0;
   i1b0 = 0;
   f1b4 = 0;
   f1b8 = 0;
   i1cc = 0;
   i1d0 = 0;
   changed = false;
   panelTag = 0x22556;
   teamMode = false;
   f1bc = 0;
   f1c0 = 0;
   f1c4 = 0;
   f1c8 = 0;
   rowHeight = 0;
   b1e8 = false;
   b1e9 = false;
   b1ea = true;
   nameChanged = false;
}


// 0x4eea24
bool GuiVehCustController::onAdd()
{
   if (!Parent::onAdd())
      return false;
   labInventory.clear();
   if (isCampaignGame())
      vehicleLab_prepare();
   return true;
}

// 0x4eea54
void GuiVehCustController::onRemove()
{
   if (vehicle)
   {
      clearNotify(vehicle);
      manager->deleteObject(vehicle);
   }
   vehicle = 0;
   Parent::onRemove();
}

// 0x4eea8c
void GuiVehCustController::onWake()
{
   setPanelVisible(0x22556);
   updatePanel();
   TextWrap *title = dynamic_cast<TextWrap *>(findControlWithTag(0x225a3));
   if (title)
      title->setText(0);
   clearHudPrefs();
}


// 0x4eeae8 (GUESS name): a campaign game is loaded (the lab then limits the components to the campaign's inventory)
bool isCampaignGame()
{
   if (gSaveGame.flag16f0 && gSaveGame.campaign->usePlanetInv)
      return true;
   return false;
}

// 0x4eeb04 (GUESS name): adds the counts of an inventory to the lab's, for the components and weapons whose level the campaign has reached
void labAddInventory(SaveGame::Inventory *inv, int level)
{
   int i;
   for (i = 0; i < 0x400; i++)
   {
      int n = inv->b[i];
      if (n > 0)
      {
         CompRec *rec = findComponent(i);
         if (rec)
            if (rec->techLevel <= level)
               labInventory.b[i] += n;
      }
   }
   for (i = 0; i < 0x100; i++)
   {
      int n = inv->a[i];
      if (n > 0)
      {
         LabWeaponView *w = (LabWeaponView *) findWeaponData(i);
         if (w)
            if (w->level <= level)
               labInventory.a[i] += n;
      }
   }
   for (i = 0; i < 0x40; i++)
   {
      int n = inv->c[i];
      if (n > 0)
         labInventory.c[i] += n;
   }
}

// 0x4eebb8 (GUESS name)
void GuiVehCustController::countVehicle()
{
   vehicleLab_unload(vehicle);
}

};

// 0x4eebc4 (name from SaveGame.h): counts the components, weapons and the vehicle type of a vehicle into the lab inventory
void vehicleLab_unload(SimObject *vehObj)
{
   int n = ((Vehicle *) vehObj)->def->slotList.count;
   for (int i = 0; i < n; i++)
   {
      PairB *m = ((LabMounts *) vehObj)->at(i);
      if (m->b)
         labInventory.b[m->b]++;
   }
   WeaponArray *w = ((Vehicle *) vehObj)->weapons;
   int count = w->mounts.size();
   for (int j = 0; j < count; j++)
   {
      Weapon *wp = ((LabWeapons *) w)->at(j);
      if (wp)
         labInventory.a[wp->typeId]++;
   }
   labInventory.c[((Vehicle *) vehObj)->vehicleId]++;
}

// 0x4eec60 (name from SaveGame.h): takes components and weapons off the vehicle that the lab inventory does not have (true when it changed it)
bool vehicleLab_check(SimObject *vehObj, SimManager *manager)
{
   Vehicle *v = (Vehicle *) vehObj;
   bool changed = false;
   int n = v->def->slotList.count;
   for (int i = 0; i < n; i++)
   {
      PairB *m = ((LabMounts *) v)->at(i);
      if (m->b)
      {
         if (labInventory.b[m->b] > 0)
            labInventory.b[m->b]--;
         else
         {
            v->mountComponent(i, 0);
            changed = true;
         }
      }
   }
   WeaponArray *w = v->weapons;
   int count = w->mounts.size();
   for (int j = 0; j < count; j++)
   {
      Weapon *wp = ((LabWeapons *) w)->at(j);
      if (wp)
      {
         if (labInventory.a[wp->typeId] > 0)
            labInventory.a[wp->typeId]--;
         else
         {
            Weapon *old = 0;
            w->setWeaponAt(j, 0, &old);
            if (old)
               manager->deleteObject(old);
            changed = true;
         }
      }
   }
   labInventory.c[v->vehicleId]--;
   return changed;
}

namespace SimGui
{

// 0x4eed6c (GUESS name)
void GuiVehCustController::checkVehicle()
{
   if (vehicleLab_check(vehicle, manager))
   {
      Console->setVariable("Dlg::Status", SimTagDictionary::getString(0x1fdf1));
      root->onMessage(0, 0x1adb3);
   }
}


// 0x4eedb4 (GUESS name): takes every component and weapon off the vehicle that the server's rules do not allow (wrong type, not available,
// above the tech level limit) and, unless silent, tells the player why through the status dialog
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 84.4%: only the choice of registers differs from retail.
void labUnsuitable(SimManager *manager, Vehicle *v, bool silent)
{
   bool wrongType = false;
   bool unavailable = false;
   bool tooHigh = false;
   unsigned mask = v->getNetFlags();
   int n = v->def->slotList.count;
   int i;
   for (i = 0; i < n; i++)
   {
      PairB *m = ((LabMounts *) v)->at(i);
      if (m->b)
      {
         LabCompView *c = (LabCompView *) findComponent(m->b);
         if ((c->mask14 & mask) == 0 || c->avail == 0 || (techLevelLimit != 0 && techLevelLimit < c->level))
         {
            v->mountComponent(i, 0);
            if (c->avail == 0)
               unavailable = true;
            else if ((c->mask14 & mask) == 0)
               wrongType = true;
            else
               tooHigh = true;
         }
      }
   }
   WeaponArray *w = v->weapons;
   int count = w->mounts.size();
   for (i = 0; i < count; i++)
   {
      Weapon *wp = ((LabWeapons *) w)->at(i);
      if (wp)
      {
         LabWeaponView *d = (LabWeaponView *) wp->data;
         if ((d->mask94 & mask) == 0 || d->avail178 == 0 || (techLevelLimit != 0 && techLevelLimit < d->level))
         {
            Weapon *old = 0;
            w->setWeaponAt(i, 0, &old);
            if (old)
               manager->deleteObject(old);
            if (d->avail178 == 0)
               unavailable = true;
            else if ((d->mask94 & mask) == 0)
               wrongType = true;
            else
               tooHigh = true;
         }
      }
   }
   if (wrongType && !silent)
   {
      Canvas *canvas = (Canvas *) manager->findObject("simCanvas");
      if (canvas)
      {
         Console->setVariable("Dlg::Status", SimTagDictionary::getString(0x1feec));
         canvas->onMessage(0, 0x1adb3);
      }
   }
   if (unavailable && !silent)
   {
      Canvas *canvas = (Canvas *) manager->findObject("simCanvas");
      if (canvas)
      {
         Console->setVariable("Dlg::Status", SimTagDictionary::getString(0x1ff24));
         canvas->onMessage(0, 0x1adb3);
      }
   }
   if (tooHigh && !silent)
   {
      Canvas *canvas = (Canvas *) manager->findObject("simCanvas");
      if (canvas)
      {
         Console->setVariable("Dlg::Status", SimTagDictionary::getString(0x1ff33));
         canvas->onMessage(0, 0x1adb3);
      }
   }
}

// 0x4ef06c (GUESS name): a component of the vehicle was exchanged: moves the lab's count from the old id to the new one
void GuiVehCustController::swapComponent(int oldId, int newId)
{
   if (oldId != newId)
   {
      if (oldId != 0)
         labInventory.b[oldId]--;
      if (newId != 0)
         labInventory.b[newId]++;
   }
}

// 0x4ef088 (GUESS name): the same for a weapon
void GuiVehCustController::swapWeapon(int oldId, int newId)
{
   if (oldId != newId)
   {
      if (oldId != 0)
         labInventory.a[oldId]--;
      if (newId != 0)
         labInventory.a[newId]++;
   }
}

// 0x4ef0a4 (GUESS name): forgets the $hudPref:: console variables of the weapon groups and the sensor that the vehicle's own HUD settings use
void GuiVehCustController::clearHudPrefs()
{
   char name[80];
   Console->removeVariable("$hudPref::sensorActive");
   Console->removeVariable("$hudPref::sensorRange");
   for (int g = 0; g <= 3; g++)
   {
      sprintf(name, "$hudPref::weaponGroup%dSelected", g);
      Console->removeVariable(name);
      sprintf(name, "$hudPref::weaponGroup%dMode", g);
      Console->removeVariable(name);
      if (g != 3)
      {
         for (int i = 0; i < 12; i++)
         {
            sprintf(name, "$hudPref::weaponGroup%dWeapon%d", g, i);
            Console->removeVariable(name);
         }
      }
   }
   Console->removeVariable("$hudPref::weaponGroup");
}

};

// 0x4ef150 (name from SaveGame.h): fills the lab inventory from the campaign's inventory, the pilot's own and the vehicles already in the
// four save slots (which have their parts counted as used)
void vehicleLab_prepare()
{
   labInventory.clear();
   SaveGame::Inventory *inv = gSaveGame.campaign->getInventory(gMissionBriefInfo->planet);
   SaveGame::Inventory *own = &gSaveGame.inventory;
   SimGui::labAddInventory(inv, gSaveGame.campaign->techLevel);
   SimGui::labAddInventory(own, 0x80);
   for (int i = 0; i < 4; i++)
   {
      SaveBlob *blob = &gSaveGame.blobs[i];
      if (blob->size > 0 && blob->data)
      {
         Vehicle *v = loadVehicleFromMemory(blob->size, blob->data);
         int n = findVehicleDefinition(v->vehicleId)->slotList.count;
         for (int j = 0; j < n; j++)
         {
            CompRec *c = findComponent((unsigned short) v->slotCopy[j]);
            if (c)
               labInventory.b[c->id]--;
         }
         WeaponList list = v->weapons->sel;   // (was ->list, W-060)
         for (int k = 0; k < list.count; k++)
         {
            int id = list.ids[k];
            if (id)
               labInventory.a[id]--;
         }
         labInventory.c[v->vehicleId]--;
         delete v;
      }
   }
}

namespace SimGui
{

// 0x4ef274
void GuiVehCustController::onDeleteNotify(SimObject *obj)
{
   if (obj == vehicle)
      vehicle = 0;
   Parent::onDeleteNotify(obj);
}


// 0x4ef28c (GUESS name): saves the vehicle under the name the player typed (true when it was saved; otherwise the old name is put back and
// the error dialog is shown)
bool GuiVehCustController::loadVehicleFile(const char *name)
{
   if (!vehicle)
      return false;
   char oldName[256];
   char path[256];
   strcpy(oldName, vehicle->getDisplayName());
   vehicle->setDisplayName(name);
   sprintf(path, "vehicles\\%s", vehicle->getDisplayName());
   if (vehicle->fileStore(path, 0) != 0)
   {
      if (hasVehExtension(oldName))
      {
         vehicleLab__determineVehicleFileExtension(oldName);
         vehicle->setDisplayName(oldName);
      }
      else
         vehicle->setDisplayName(0);
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fcbe));
      root->onMessage(0, 0x1adb4);
      return false;
   }
   setNameText(0);
   nameChanged = true;
   changed = true;
   return true;
}

// 0x4ef3ac (GUESS name): makes the vehicle of that file the one being edited (0: none)
void GuiVehCustController::setVehicle(const char *name)
{
   if (vehicle)
   {
      if (isCampaignGame())
         countVehicle();
      clearNotify(vehicle);
      manager->deleteObject(vehicle);
   }
   vehicle = 0;
   if (name)
   {
      if (vehicleLab_isLoaded((int) vehicle, name, manager, b1e8))
      {
         updatePanel();
         changed = true;
         return;
      }
      vehicle = (Vehicle *) findFvhObject(name, manager);
      if (vehicle)
      {
         vehicle->disabled = true;
         vehicle->unk9b8 = 1;
         manager->addObject(vehicle);
         deleteNotify(vehicle);
         vehicle->sub_46fe98();
         if (isCampaignGame())
            checkVehicle();
         if (root->getContentControl()->getTag() == 0x186b3)
            labUnsuitable(manager, vehicle, false);
      }
   }
   GuiVehicleView *view = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557));
   if (view)
      view->setVehicle(vehicle);
   GuiCompList *list = dynamic_cast<GuiCompList *>(findControlWithTag(0x22564));
   if (list && vehicle)
      list->setVehicle(vehicle);
   updatePanel();
   changed = true;
   setNameText(0);
   nameChanged = true;
}

// 0x4ef544 (GUESS name): shows the vehicle's name (or the text given) in the name field
void GuiVehCustController::setNameText(const char *name)
{
   TextWrap *text = dynamic_cast<TextWrap *>(findControlWithTag(0x225a3));
   if (text)
   {
      if (name != 0)
         text->setText(name);
      else if (vehicle == 0)
         text->setText("");
      else
      {
         char buf[256];
         strcpy(buf, vehicle->getDisplayName());
         vehicleLab__determineVehicleFileExtension(buf);
         text->setText(buf);
      }
   }
}

// 0x4ef5f8 (GUESS name): makes the vehicle stored in a memory block (a save slot, a client's choice) the one being edited
void GuiVehCustController::setVehicleFromMemory(int size, const void *data, bool interactive)
{
   if (vehicle)
   {
      clearNotify(vehicle);
      manager->deleteObject(vehicle);
   }
   vehicle = 0;
   vehicle = loadVehicleFromMemory(size, data);
   if (vehicle)
   {
      vehicle->disabled = true;
      vehicle->unk9b8 = 1;
      manager->addObject(vehicle);
      deleteNotify(vehicle);
      vehicle->sub_46fe98();
      if (root->getContentControl()->getTag() == 0x186b3)
         labUnsuitable(manager, vehicle, !interactive);
   }
   if (interactive || !hasChildren())
   {
      GuiVehicleView *view = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557));
      if (view)
         view->setVehicle(vehicle);
   }
   GuiCompList *list = dynamic_cast<GuiCompList *>(findControlWithTag(0x22564));
   if (list && vehicle)
      list->setVehicle(vehicle);
   updatePanel();
   if (interactive)
      changed = true;
   setNameText(0);
   nameChanged = true;
}

};

// 0x4ef76c (name from SaveGame.h): true when the vehicle file of that name cannot be used: the pilot's inventory does not have its vehicle type
// (another vehicle of that type is already in a save slot), or, with b set, the type is not available or above the tech level limit
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 77.8%: only the choice of registers differs from retail.
bool vehicleLab_isLoaded(int a, const char *name, SimManager *manager, char b)
{
   if (!SimGui::isCampaignGame() && !b)
      return false;
   Vehicle *v = (Vehicle *) findFvhObject(name, manager);
   if (!v)
      return true;
   if (SimGui::isCampaignGame() && labInventory.c[v->vehicleId] == 0 && (a == 0 || ((Vehicle *) a)->vehicleId != v->vehicleId))
   {
      delete v;
      return true;
   }
   if (b)
   {
      LabVehDefView *def = (LabVehDefView *) findVehicleDefinition(v->vehicleId);
      if (def->avail17c == 0 || (techLevelLimit != 0 && techLevelLimit < def->level))
      {
         delete v;
         return true;
      }
   }
   delete v;
   return false;
}

namespace SimGui
{

// 0x4ef844 (GUESS name): switches the team mode of the lab (the team's totals are shown in the status displays)
void GuiVehCustController::setTeamMode(bool on)
{
   setUpdate();
   teamMode = on;
   GuiStatusDisp *d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd40));
   if (d)
   {
      d->setVisible(on);
      d->setValue(1, f1c0);
   }
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd3f));
   if (d)
   {
      d->setVisible(on);
      d->setValue(1, f1bc);
   }
   if (teamMode)
      sumTeamStats();
   calculateVehicleStats();
}

// 0x4ef920 (GUESS name): adds up the combat value (+0x1c4) and the mass (+0x1c8) of the other vehicles of the player's team
void GuiVehCustController::sumTeamStats()
{
   m_fpuSetControlState(0xf7f);
   PlayerManager *pm = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (pm)
   {
      f1c4 = 0;
      f1c8 = 0;
      LabPlayerRep *me = pm->findClient(manager->getId());
      if (me)
      {
         for (int i = 0; i < pm->clients.size(); i++)
         {
            LabPlayerRep *other = pm->clients[i];
            if (me->id != other->id && me->team == other->team && other->vehicleDataSize != 0 && other->vehicleData != 0)
            {
               Vehicle *v = loadVehicleFromMemory(other->vehicleDataSize, other->vehicleData);
               if (v)
               {
                  f1c4 = v->combat418 + f1c4;
                  f1c8 = v->mass414 + f1c8;
                  delete v;
               }
            }
         }
      }
   }
}


// 0x4f0824 (vehicleLab__selectVehicle): shows the vehicle file of that name (0: the vehicle being edited) in the vehicle view
void GuiVehCustController::selectVehicle(const char *name)
{
   char file[256];
   GuiVehicleView *view = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557));
   if (name == 0)
      view->setVehicle(vehicle);
   else
   {
      GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(findControlWithTag(0x1fcc8));
      if (tab && tab->vehTab)
         sprintf(file, "%s.veh", name);
      else
         sprintf(file, "%s.fvh", name);
      view->showFile(file);
   }
   setNameText(name);
   calculateVehicleStats();
}

// 0x4f0900 (vehicleLab__setPanelVisible): shows the panel with that tag and hides the others
void GuiVehCustController::setPanelVisible(int tag)
{
   panelTag = tag;
   Control *c = findControlWithTag(0x22560);
   if (c)
      c->setBranchVisible(tag == 0x22560, true);
   c = findControlWithTag(0x22556);
   if (c)
      c->setVisible(tag == 0x22556);
   c = findControlWithTag(0x22574);
   if (c)
      c->setVisible(tag == 0x22574);
   c = findControlWithTag(0x22588);
   if (c)
      c->setVisible(tag == 0x22588);
   c = findControlWithTag(0x2259d);
   if (c)
      c->setVisible(tag == 0x2259d);
   if (root)
      root->rebuildTabList();
   calculateVehicleStats();
}

// 0x4f09d8 (twin job10 name hasChildren, GUESS 0.2): another panel than the first one is showing
bool GuiVehCustController::hasChildren()
{
   return panelTag != 0x22556;
}

// 0x4f09ec (GUESS name): the name ends in ".veh"
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 91.3%: only the choice of registers differs from retail.
bool GuiVehCustController::hasVehExtension(const char *name)
{
   int len = strlen(name);
   if (len < 4)
      return false;
   if (stricmp(name + len - 4, ".veh") == 0)
      return true;
   return false;
}

// 0x4f0a20 (vehicleLab__determineVehicleFileExtension): cuts a ".veh" or ".fvh" off the end of the name
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 96.7%: only the choice of registers differs from retail.
void GuiVehCustController::vehicleLab__determineVehicleFileExtension(char *name)
{
   int len = strlen(name);
   if (len >= 4)
   {
      if (stricmp(name + len - 4, ".veh") == 0)
         name[len - 4] = 0;
      else if (stricmp(name + len - 4, ".fvh") == 0)
         name[len - 4] = 0;
   }
}

};

// 0x4f0a6c (vehicleLab__getVehicleFileNames, declared in SaveGame.h): cuts the directory off a file name
void vehicleLab_getVehicleFileNames(char *name)
{
   char *slash = strrchr(name, '\\');
   if (slash && slash != name)
      strcpy(name, slash + 1);
}

namespace SimGui
{

// 0x4f0aac (vehicleLab__buildVehicleList): fills the list of the vehicle files (veh: custom vehicles, else the factory .fvh files)
void GuiVehCustController::buildVehicleList(bool veh)
{
   GuiTextListS *list = dynamic_cast<GuiTextListS *>(findControlWithTag(0x22589));
   if (list == 0)
      return;
   ((TextList_g *) list)->clear();
   bool show;
   if (veh && !gSaveGame.flag16f0 && root->getContentControl()->getTag() == 0x186b3 && factoryVehOnly)
      show = false;
   else
      show = true;
   if (show)
   {
      const char *pattern = veh ? "*.veh" : "*.fvh";
      const char *dirPattern = veh ? "vehicles\\*.veh" : "vehicles\\*.fvh";
      char name[256];
      FindMatch fm((char *) pattern, 256);
      LabResHolder *rh = (LabResHolder *) manager->findObject(2);
      ResourceManager *rm = rh ? rh->rm : 0;
      rm->findMatches(&fm);
      int i;
      for (i = 0; i < fm.numMatches(); i++)
      {
         strcpy(name, fm.matchList[i]);
         vehicleLab_getVehicleFileNames(name);
         if (!vehicleLab_isLoaded((int) vehicle, name, manager, b1e8))
         {
            vehicleLab__determineVehicleFileExtension(name);
            if (name[0])
               ((TextList_g *) list)->addEntry(name);
         }
      }
      WIN32_FIND_DATA fd;
      HANDLE h = FindFirstFile(dirPattern, &fd);
      if (h != INVALID_HANDLE_VALUE)
      {
         do
         {
            strcpy(name, fd.cFileName);
            vehicleLab_getVehicleFileNames(name);
            if (!vehicleLab_isLoaded((int) vehicle, name, manager, b1e8))
            {
               vehicleLab__determineVehicleFileExtension(name);
               if (name[0])
                  ((TextList_g *) list)->addEntry(name);
            }
         } while (FindNextFile(h, &fd));
         FindClose(h);
      }
      ((TextList_g *) list)->sort();
      int sel = 0;
      if (vehicle)
      {
         strcpy(name, vehicle->getDisplayName());
         vehicleLab__determineVehicleFileExtension(name);
         sel = ((TextList_g *) list)->findEntry(name);
         if (sel < 0)
            sel = 0;
      }
      ((TextList_g *) list)->setSelected(sel);
   }
   SimpleText *button = dynamic_cast<SimpleText *>(findControlWithTag(0x2258a));
   if (button)
      button->active = ((TextList_g *) list)->getNumEntries() != 0;
   button = dynamic_cast<SimpleText *>(findControlWithTag(0x2258c));
   if (button)
   {
      bool on;
      if (!veh || ((TextList_g *) list)->getNumEntries() == 0)
         on = false;
      else
         on = true;
      button->active = on;
   }
}

// 0x4f0df8 (vehicleLab__deleteCustomVehicle): deletes the custom vehicle file that is selected in the list
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 78.8%: only the choice of registers differs from retail.
void GuiVehCustController::deleteCustomVehicle()
{
   TextList_g *l = (TextList_g *) dynamic_cast<GuiTextListS *>(findControlWithTag(0x22589));
   if (l)
   {
      char path[512];
      sprintf(path, "vehicles\\%s.veh", l->getSelectedText());
      int sel = l->getSelectedIndex();
      DeleteFile(path);
      l->removeSelected();
      if (l->getNumEntries() <= sel)
         sel = l->getNumEntries() - 1;
      l->setSelected(sel);
      onMessage(0, 0x22589);
      SimpleText *button = dynamic_cast<SimpleText *>(findControlWithTag(0x2258a));
      if (button)
         button->active = l->getNumEntries() != 0;
      button = dynamic_cast<SimpleText *>(findControlWithTag(0x2258c));
      if (button)
         button->active = l->getNumEntries() != 0;
      SimGame::get()->setDefaultSearchPath(Console->getVariable("$consoleWorld::defaultSearchPath"), 0);
   }
}

// 0x4f0f54 (vehicleLab__initVehicleSave): puts the vehicle's name in the name field of the save panel
void GuiVehCustController::initVehicleSave()
{
   GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(findControlWithTag(0x22575));
   if (edit)
   {
      if (vehicle != 0)
      {
         char buf[256];
         strcpy(buf, vehicle->getDisplayName());
         vehicleLab__determineVehicleFileExtension(buf);
         edit->setText(buf);
      }
      else
         edit->setText("");
      saveEditFieldFocus();
   }
}

// 0x4f1004 (vehicleLab__saveEditFieldFocus): the save button is active when the name field holds more than white space
void GuiVehCustController::saveEditFieldFocus()
{
   GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(findControlWithTag(0x22575));
   char text[81] = "";
   if (edit)
      edit->getText(text);
   char *p = text;
   while (*p && isspace(*p))
      p++;
   SimpleText *button = dynamic_cast<SimpleText *>(findControlWithTag(0x22576));
   if (button)
      button->active = *p != 0;
   setUpdate();
}

// 0x4f10c0 (GUESS name)
void GuiVehCustController::rebuildAndSelect()
{
   buildVehicleList(false);
   onMessage(this, 0x2258a);
}


// 0x4f1e04 slot 43: keeps the vehicle view's visibility in step with the control and marks the weapon mount whose button the mouse is on
void GuiVehCustController::onPreRender()
{
   if (vehicle)
   {
      GuiVehicleView *view = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557));
      if (view)
      {
         DWORD visible = flags & Visible;
         if ((visible != 0) != b1e9 || b1ea)
         {
            view->setVisible(visible != 0);
            b1e9 = (flags & Visible) != 0;
            b1ea = false;
         }
         Control *panel = findControlWithTag(0x22556);
         if (panel == 0 || !panel->isVisible())
            view->setMarker(0);
         else
         {
            Control *c = root->getMouseLockedControl();
            if (c == 0)
               c = root->getMouseControl();
            if (c == 0)
               view->setMarker(0);
            else if (c->getTag() - 0x22540U < 6)
            {
               WeaponArray *w = vehicle->weapons;
               int index = c->getTag() - 0x22540;
               if (w->mounts.size() >= index + 1)
               {
                  WeaponMount *mount = ((LabWeapons *) w)->mountAt(index);
                  TMat3F *tm = sub_494ee0(mount);
                  Point3F pos = tm->p;
                  view->setMarker(&pos);
               }
            }
            else
               view->setMarker(0);
         }
      }
   }
}

// 0x4f1fa0 (GUESS name): a weapon mount button was pressed: shows the component panel and fills it with the components that fit the mount
void GuiVehCustController::selectWeaponMount(int index)
{
   setPanelVisible(0x22560);
   WeaponArray *w = vehicle->weapons;
   if (w->mounts.size() >= index + 1)
   {
      WeaponMount *mount = ((LabWeapons *) w)->mountAt(index);
      Weapon *wp = mount->weapon;
      GuiCompList *list = dynamic_cast<GuiCompList *>(findControlWithTag(0x22564));
      i1cc = wp ? wp->typeId : 0;
      if (list)
      {
         if (isCampaignGame())
            list->labInventory = &labInventory;
         else
            list->labInventory = 0;
         list->buildComponentList(i1b0, weaponGroupIds[index], *(int *) ((char *) mount + 0x24), i1cc);
      }
   }
}

// 0x4f2084 (GUESS name): the server tells that this client's vehicle changed: loads the one the player manager holds for it
void GuiVehCustController::onPlayerVehicle(SimObjectId id)
{
   SimManager *m = manager;
   if (factoryVehOnly && m->getId() == id)
   {
      PlayerManager *pm = dynamic_cast<PlayerManager *>(m->findObject(0x273));
      LabPlayerRep *rep = pm->findClient(manager->getId());
      setVehicleFromMemory(rep->vehicleDataSize, rep->vehicleData, false);
   }
}

// 0x4f20fc (GUESS name): the vehicle's file image
void GuiVehCustController::saveVehicle(char **mem, int *len)
{
   *mem = 0;
   *len = 0;
   if (vehicle)
      vehicle->saveToMemory(mem, len);
}

// 0x4f211c slot 11
void GuiVehCustController::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Inspect_Str name;
   insp->read(IDITG_VEHCUST, name);
   insp->read(IDITG_VEHCUST, i1b0);
   insp->read(IDITG_VEHCUST, f1b4);
   insp->read(IDITG_VEHCUST, rowHeight);
   insp->read(IDITG_VEHCUST, firstRowTop);
   if (name[0])
      setVehicle(name);
   updatePanel();
}

// 0x4f21f0 slot 12
void GuiVehCustController::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   Inspect_Str name;
   name[0] = 0;
   insp->write(IDITG_VEHCUST, name);
   insp->write(IDITG_VEHCUST, i1b0);
   insp->write(IDITG_VEHCUST, f1b4);
   insp->write(IDITG_VEHCUST, rowHeight);
   insp->write(IDITG_VEHCUST, firstRowTop);
}

// 0x4f22fc (GUESS name): the message that tells which limit the vehicle exceeds (0: none)
const char *GuiVehCustController::limitMessage()
{
   const char *msg = vehicle->limitError((float) i1b0, f1b8, f1b4);
   if (msg == 0)
   {
      if (teamMode)
         msg = vehicle->teamLimitError(f1c0, f1c8, f1bc, f1c4);
      if (msg == 0)
      {
         int n = vehicle->def->slotList.count;
         for (int i = 0; i < n; i++)
         {
            PairB *m = ((LabMounts *) vehicle)->at(i);
            if (m->slot->mask == 0x10 && m->b == 0)
               return SimTagDictionary::getString(0x1fdec);
            if (m->slot->mask == 4 && m->b == 0)
               return SimTagDictionary::getString(0x1fded);
            if (m->slot->mask == 0x20 && m->b == 0)
               return SimTagDictionary::getString(0x1fdee);
         }
         msg = 0;
      }
   }
   return msg;
}

// 0x4f240c (GUESS name)
void GuiVehCustController::refreshPanel(bool buttonsOnly)
{
   switch (panelTag)
   {
      case 0x22560:
         onMessage(this, 0x22562);
         break;
      case 0x22574:
         onMessage(this, 0x22577);
         break;
      case 0x22588:
         onMessage(this, 0x2258b);
         break;
   }
   if (buttonsOnly)
   {
      Control *panel = findControlWithTag(0x22556);
      for (SimSet::iterator it = panel->begin(); it != panel->end(); it++)
      {
         GuiButton *b = dynamic_cast<GuiButton *>(*it);
         if (b)
         {
            b->active = false;
            b->setUpdate();
         }
      }
   }
   else
      updatePanel();
}

// 0x4f24d4 slot 1: nine unused Int32s, then the two layout values (no part of the 1999 save format is known)
Persistent::Base::Error GuiVehCustController::write( StreamIO &sio, int version, int user )
{
   Int32 unused = 0;
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(firstRowTop);
   sio.write(rowHeight);
   return Parent::write(sio, version, user);
}

// 0x4f25dc slot 0
Persistent::Base::Error GuiVehCustController::read( StreamIO &sio, int version, int user )
{
   Int32 unused;
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&firstRowTop);
   sio.read(&rowHeight);
   return Parent::read(sio, version, user);
}

};
