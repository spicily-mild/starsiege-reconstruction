// Reconstruction (retail 1.000), Starsiege-only: vcustw7 run (2026-12-05), SimGui::GuiVehCustController, the functions the whole-file draft
// vehCustController.cpp left unwritten or not matching: updatePanel 0x4efa34, the slot-51 handler 0x4f10e0 (vehicleLab__vehiclePanelInteractions)
// and the file-level Inventory's static constructor/destructor 0x4f26b4/0x4f26c0. Bounds: the file is the one vehCustController.cpp decided (starts at the
// constructor 0x4ee97c, ends with the Responder thunks before 0x4f27cc; its comment holds the evidence: _DATA 0x6d9098..0x6d9408); this file only adds
// functions inside it, so it has no bounds of its own. Names are GUESSES (vehCust_w7_p.h, a copy of vehCustController_p.h with GuiButton's two members).
#include "vehCust_w7_p.h"

extern bool validateSaveName(const char *name, SimGui::Canvas *canvas);   // 0x4bf3a0 (guiEnterTextEdit_p2.cpp)
extern bool gFlag_74d85c;        // 0x74d85c (GUESS 0.1: the campaign flag, as PlayerManager.cpp)

struct LabWeaponsB : LabWeapons { WeaponMount *mountAt(int i) { return i >= mounts.size() ? (WeaponMount *) 0 : &mounts[i]; } };   // the in-range test the other way round (as 0x4f10e0 shows it)

namespace SimGui
{

// 0x4efa34 (GUESS name): lays out and fills the buttons of the panel: one row per mount slot (tags 0x22538..), per weapon (0x22540..) and the
// skin/name rows 0x22546..0x22549; the rows of slots that do not exist are hidden, the others stacked downwards by rowHeight + 15
void GuiVehCustController::updatePanel()
{
   char name[80];
   LabShapeQuery q;
   char text[256];
   char skin[256];
   setUpdate();
   Point2I cur(1, firstRowTop + 0x1a);
   bool enabled = gFlag_74d85c || root->getContentControl()->getTag() != 0x186b3 || !factoryVehOnly;
   int slotCount = vehicle ? vehicle->def->slotList.getCount() : 0;
   int n = 1;
   int i;
   for (i = 0x22538; i <= 0x2253f; i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(findControlWithTag(i));
      if (b)
      {
         bool show = vehicle && i - 0x22538 < slotCount;
         b->setVisible(show);
         b->active = show && enabled;
         b->position.x = cur.x;
         b->position.y = cur.y;
         if (show)
            cur.y += rowHeight + 15;
         if (vehicle && show)
         {
            PairB *slot = ((LabMounts *) vehicle)->at(i - 0x22538);
            const char *s = SimTagDictionary::getString(manager, componentTypeShortId((MountRef **) slot));
            if (s == 0)
            {
               const char *fmt = SimTagDictionary::getString(manager, 0x1fd2e);
               sprintf(name, fmt, n++);
               b->setText(name);
            }
            else
               b->setText(s);
            CompRec *comp = findComponent(slot->b);
            const char *label = "none";
            if (comp)
               label = SimTagDictionary::getString(manager, comp->longNameTag);
            b->setLabelText(label);
            SlotDef *def = slot->slot;
            if (def)
            {
               switch (def->maxSize)
               {
                  case 0: b->setKeyText("s"); break;
                  case 1: b->setKeyText("m"); break;
                  case 2: b->setKeyText("l"); break;
                  case 3: b->setKeyText("x"); break;
               }
            }
         }
      }
   }
   LabWeapons *weapons = vehicle ? (LabWeapons *) vehicle->weapons : 0;
   int weaponCount = weapons ? weapons->mounts.size() : 0;
   for (i = 0x22540; i <= 0x22545; i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(findControlWithTag(i));
      if (b)
      {
         bool show = vehicle && i - 0x22540 < weaponCount;
         b->setVisible(show);
         b->active = show && enabled;
         b->position.x = cur.x;
         b->position.y = cur.y;
         if (show)
            cur.y += rowHeight + 15;
         if (vehicle && show)
         {
            const char *label = "none";
            Weapon *w = weapons->at(i - 0x22540);
            if (w)
            {
               WeaponData *wd = findWeaponData(w->typeId);
               if (wd)
                  label = SimTagDictionary::getString(manager, wd->longNameTag);
            }
            b->setLabelText(label);
            int k = i - 0x22540;
            WeaponMount *m = k >= weapons->mounts.size() ? (WeaponMount *) 0 : &weapons->mounts[k];
            switch (m->info->level)
            {
               case 0: b->setKeyText("s"); break;
               case 1: b->setKeyText("m"); break;
               case 2: b->setKeyText("l"); break;
               case 3: b->setKeyText("x"); break;
            }
         }
      }
   }
   GuiButton *b = dynamic_cast<GuiButton *>(findControlWithTag(0x22546));
   if (b)
   {
      bool show = vehicle != 0;
      b->setVisible(show);
      b->active = show && enabled;
      b->position.x = cur.x;
      b->position.y = cur.y;
      if (show)
         cur.y += rowHeight + 15;
      if (vehicle && show)
      {
         q.type = 0x494;
         q.flag8 = 0;
         q.unk10 = 0;
         q.unk14 = 0;
         vehicle->processQuery(&q);
         ESShapeInstance *inst = q.inst;
         if (inst->hasSkinTexture())
         {
            inst->getSkinName(skin);
            if (strnicmp(skin, "skins\\", 6) == 0)
               strcpy(text, skin + 6);
            else
               strcpy(text, skin);
         }
         else
            strcpy(text, SimTagDictionary::getString(manager, 0x1fcbf));
         b->setLabelText(text);
      }
   }
   Control *c = findControlWithTag(0x22547);
   b = dynamic_cast<GuiButton *>(c);
   if (b)
   {
      bool show = vehicle != 0;
      b->setVisible(show);
      b->active = show && enabled;
      b->position.x = cur.x;
      b->position.y = cur.y;
      if (show)
         cur.y += rowHeight + 15;
   }
   b = dynamic_cast<GuiButton *>(findControlWithTag(0x22548));
   if (b)
      b->active = vehicle && enabled;
   b = dynamic_cast<GuiButton *>(findControlWithTag(0x22549));
   if (b)
      b->active = true;
   calculateVehicleStats();
}


// the inline string copy of retail 0x4f10e0 (a null source gives 0; as esCSDelegate_ul2.cpp)
inline char *dupStr(const char *s) { if (!s) return 0; return strcpy(new char[strlen(s) + 1], s); }

// 0x4f10e0 slot 51 (the retail scripting-table name vehicleLab__vehiclePanelInteractions, carried): a button or list of the vehicle lab was pressed
DWORD GuiVehCustController::onMessage(SimObject *sender, DWORD msg)
{
   char name[256];
   char label[256];
   LabShapeQuery skinQ;
   char skin[256];
   char weaponLabel[256];
   WeaponSetQuery setQ;
   LabShapeQuery loadQ;
   int tag;
   GuiCompList *list = dynamic_cast<GuiCompList *>(findControlWithTag(0x22564));
   GuiTitleWin *title = dynamic_cast<GuiTitleWin *>(findControlWithTag(0x22560));
   switch (msg)
   {
      case 0x1fd51:
         setVehicle((const char *) 0);
         break;
      case 0x1fcc8:
         buildVehicleList(true);
         break;
      case 0x1fcc9:
         buildVehicleList(false);
         break;
      case 0x22549:
         {
            tag = 0x1fcc9;
            setPanelVisible(0x22588);
            if (vehicle)
               if (hasVehExtension(vehicle->getDisplayName()))
                  tag = 0x1fcc8;
            GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(findControlWithTag(tag));
            if (tab && tab->active)
               tab->onAction();
         }
         break;
      case 0x22548:
         setPanelVisible(0x22574);
         initVehicleSave();
         break;
      case 0x2258b:
         selectVehicle(0);
         setPanelVisible(0x22556);
         break;
      case 0x2258c:
         Console->setVariable("$Dlg::Confirm", SimTagDictionary::getString(0x1fed1));
         onMessage(0, 0x1adb9);
         return 0;
      case 0x22589:
         {
            GuiTextListS *l = dynamic_cast<GuiTextListS *>(findControlWithTag(0x22589));
            if (l)
               selectVehicle(((TextList_g *) l)->getSelectedText());
         }
         break;
      case 0x2258a:
         {
            GuiTextListS *l = dynamic_cast<GuiTextListS *>(findControlWithTag(0x22589));
            if (l)
            {
               if (((TextList_g *) l)->getSelectedText() != 0)
               {
                  GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(findControlWithTag(0x1fcc8));
                  if (tab && tab->vehTab)
                     sprintf(name, "%s.veh", ((TextList_g *) l)->getSelectedText());
                  else
                     sprintf(name, "%s.fvh", ((TextList_g *) l)->getSelectedText());
                  setVehicle(name);
               }
               else
                  setVehicle((const char *) 0);
            }
            setPanelVisible(0x22556);
            changed = true;
         }
         break;
      case 0x22576:
         {
            GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(findControlWithTag(0x22575));
            char saveName[81] = "";
            if (edit)
            {
               edit->getText(saveName);
               if (!validateSaveName(saveName, root))
                  return msg;
               if (loadVehicleFile(saveName))
                  setPanelVisible(0x22556);
            }
         }
         break;
      case 0x22577:
         setPanelVisible(0x22556);
         updatePanel();
         break;
      case 0x22561:
         changed = true;
         nameChanged = false;
         setPanelVisible(0x22556);
         if (isCampaignGame() && !list->campaignMode)
         {
            switch (list->slotIndex)
            {
            case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            {
               int old = 0;
               PairB *p = ((LabMounts *) vehicle)->at(list->slotIndex);
               if (p)
                  old = p->b;
               swapComponent(old, i1cc);
            }
            break;
            case 8: case 9: case 10: case 11: case 12: case 13:
            {
               int old = 0;
               Weapon *w = ((LabWeapons *) vehicle->weapons)->at(list->slotIndex - 8);
               if (w)
                  old = w->typeId;
               swapWeapon(old, i1cc);
            }
            break;
            }
         }
         updatePanel();
         break;
      case 0x22575:
         saveEditFieldFocus();
         break;
      case 0x22547:
         {
            GuiFireChainController *fc = dynamic_cast<GuiFireChainController *>(findControlWithTag(0x22b26));
            if (fc)
               fc->setVehicle(vehicle);
            setPanelVisible(0x2259d);
         }
         break;
      case 0x22b24:
         {
            GuiFireChainController *fc = dynamic_cast<GuiFireChainController *>(findControlWithTag(0x22b26));
            if (fc)
            {
               fc->applyGroups();
               if (vehicle)
                  vehicle->sub_46fe98();
            }
            setPanelVisible(0x22556);
            changed = true;
            nameChanged = false;
         }
         break;
      case 0x22b25:
         setPanelVisible(0x22556);
         break;

      case 0x22538: case 0x22539: case 0x2253a: case 0x2253b:
      case 0x2253c: case 0x2253d: case 0x2253e: case 0x2253f:
         {
            setPanelVisible(0x22560);
            PairB *slot = ((LabMounts *) vehicle)->at(msg - 0x22538);
            i1cc = slot->b;
            const char *src = "";
            GuiButton *btn = dynamic_cast<GuiButton *>(findControlWithTag(msg));
            if (btn)
               src = btn->textPtr();
            strcpy(label, src);
            strcat(label, " ");
            switch (slot->slot->maxSize)
            {
               case 0: strcat(label, SimTagDictionary::getString(0x1fde0)); break;
               case 1: strcat(label, SimTagDictionary::getString(0x1fde1)); break;
               case 2: strcat(label, SimTagDictionary::getString(0x1fde2)); break;
               case 3: strcat(label, SimTagDictionary::getString(0x1fde3)); break;
            }
            title->setText(label);
            if (isCampaignGame())
               list->labInventory = &labInventory;
            else
               list->labInventory = 0;
            list->buildComponentList(i1b0, msg - 0x22538, i1cc, 0);
         }
         break;
      case 0x22546:
        {
         setPanelVisible(0x22560);
         skinQ.type = 0x494;
         skinQ.flag8 = 0;
         skinQ.unk10 = 0;
         skinQ.unk14 = 0;
         vehicle->processQuery(&skinQ);
         ESShapeInstance *inst = skinQ.inst;
         if (skinName)
            delete[] skinName;
         if (inst->hasSkinTexture())
         {
            inst->getSkinName(skin);
            skinName = dupStr(skin);
         }
         title->setText(SimTagDictionary::getString(manager, 0x1fcb7));
         list->buildComponentList(i1b0, 0xe, 0, 0);
        }
         break;
      case 0x22540: case 0x22541: case 0x22542: case 0x22543: case 0x22544: case 0x22545:
         {
            int k = msg - 0x22540;
            strcpy(weaponLabel, SimTagDictionary::getString(manager, 0x1fcad + k));
            strcat(weaponLabel, ": ");
            WeaponMount *m = ((LabWeaponsB *) vehicle->weapons)->mountAt(k);
            MountInfo *info = m->info;
            switch (info->level)
            {
               case 0: strcat(weaponLabel, SimTagDictionary::getString(0x1fde0)); break;
               case 1: strcat(weaponLabel, SimTagDictionary::getString(0x1fde1)); break;
               case 2: strcat(weaponLabel, SimTagDictionary::getString(0x1fde2)); break;
               case 3: strcat(weaponLabel, SimTagDictionary::getString(0x1fde3)); break;
            }
            title->setText(weaponLabel);
            selectWeaponMount(k);
         }
         break;
      case 0x22562:
         switch (list->slotIndex)
         {
         case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            if (isCampaignGame() && list->campaignMode)
            {
               int old = 0;
               PairB *p = ((LabMounts *) vehicle)->at(list->slotIndex);
               if (p)
                  old = p->b;
               vehicle->mountComponent(list->slotIndex, i1cc);
               if (old > 0)
                  swapComponent(i1cc, old);
               else
                  swapComponent(i1cc, 0);
            }
            else
               vehicle->mountComponent(list->slotIndex, i1cc);
            break;
         case 8: case 9: case 10: case 11: case 12: case 13:
            setQ.type = 0x492;
            setQ.mount = list->slotIndex - 8;
            setQ.weapon = i1cc ? new Weapon(i1cc) : 0;
            setQ.old = 0;
            if (setQ.weapon)
               manager->addObject(setQ.weapon);
            vehicle->processQuery(&setQ);
            if (setQ.old)
               manager->deleteObject(setQ.old);
            if (isCampaignGame() && list->campaignMode)
            {
               if (setQ.old)
               {
                  int id = setQ.old->typeId;
                  swapWeapon(i1cc, id);
               }
               else
                  swapWeapon(i1cc, 0);
            }
            break;
         case 14:
            loadQ.type = 0x494;
            loadQ.flag8 = 0;
            loadQ.unk10 = 0;
            loadQ.unk14 = 0;
            vehicle->processQuery(&loadQ);
            {
               ESShapeInstance *inst = loadQ.inst;
               SimManager *m = manager;
               LabResHolder *rh = (LabResHolder *) m->findObject(2);
               inst->loadSkin(skinName, *(rh ? rh->rm : 0));
            }
            break;
         }
         setPanelVisible(0x22556);
         break;
   }
   setUpdate();
   return Responder::onMessage(sender, msg);
}

};
