// Reconstruction (retail 1.000, Starsiege-only; class run `cmd` 2026-11-26). The whole 1999 file of SimGui::HudMtrCommand, the command menu of the HUD
// (the player opens it with a key: a list of numbered squad orders, 1-9 picks one, 0 turns the page, ESC closes it).
// Bounds (evidence): the file starts with the HudMtrCommand constructor 0x526e00 (vtable 0x6df530, RTTI 748 B) right after the previous file's tail (the
// HudMtrTimer helper block 0x526ce4-0x526dfa and its Responder thunk 0x526cdc) and ends with the nine 8-byte Responder thunks 0x5280e8-0x528128 (vtable
// 0x6df680, this -0x6c); the functions at 0x528130.. (SimObject callbacks of a dialog, the id 0x286 call) belong to the HudDlgChat file (vtable 0x6df6xx,
// its data ".sae .dtb .dtf" at 0x6df6c5 follows our vtables). Statics: 0x5280a4/0x5280c4 construct/destroy the two command lists (BSS 0x72b788, 0x72b798).
// Data: 0x6df3a8 the statics (int, 5 bytes, int[3], int[11]), ".dtb .dtf .sae" (C38 light headers), the literals, the RTTI/vtable at 0x6df52c.
// The functions that no other project knows by name are GUESSES (0.2-0.3, see simGuiHudCommand.h); issueSquadOrder is the scripting tables' name (60).
// Sources: recon simGuiHudTimer.cpp / simGuiHudChat.cpp (the same HUD meter patterns), vehicle_m2d.cpp (the line-of-sight query of 0x471390), simAction.cpp
// (SimActionMap/SimActionHandler), Tribes simAction.h (SimActionMap::Node, SimActionEvent); not in Tribes: HudMtrCommand itself.
#include "grdBlock.h"          // for their literals only (C38): retail _DATA after the statics: ".dtb" ".dtf" ".sae"
#include "grdFile.h"
#include "simAction.h"
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>
#include <stdio.h>
#include "console.h"
#include "vehicle_p.h"
#include "simGuiHudCommand.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include <m_mul.h>

namespace SimGui
{

// the navigation marker the vehicle names (Vehicle::sub_4690b8 0x4690b8): only the position is read (+0xbc, 0x527c7c)
struct HudNavMarker { char pad00[0xbc]; Point3F pos; };

// @@DEFS-BEGIN
static int cmdPage = 0;                 // 0x6df3a8 (the page of nine commands shown)
static bool cmdDirty = false;           // 0x6df3ac (addCommand/removeCommand set it: onPreRender re-lays the window out)
static bool cmdAll = true;              // 0x6df3ad (1: the menu of orders for the whole squad, 0: orders for the selected squadmates)
static bool cmdOpen = false;            // 0x6df3ae (the menu is open)
static bool cmdSel[3] = { false, false, false };   // 0x6df3af (squadmate 1..3 is selected)
static int cmdSquadIdx[3] = { 1, 2, 3 };           // 0x6df3b4 (index into gSquadSlots)
static int cmdKeys[11] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 1 };   // 0x6df3c0 (DIK codes of the keys 1..9, 0 and ESC)
// @@DEFS-END
// @@BSS-BEGIN
static Vector<HudCmdEntry> cmdListAll;  // 0x72b788 (the commands of the whole-squad menu)
static Vector<HudCmdEntry> cmdListSel;  // 0x72b798 (the commands of the selected-squadmates menu)
// @@BSS-END

// the number of live squadmate slots (inline in retail: the same three tests in onPreRender twice and in hudSlot76)
static inline int liveSquads()
{
   int n = 0;
   if (gSquadSlots[1] && gSquadSlots[1]->active)
      n++;
   if (gSquadSlots[2] && gSquadSlots[2]->active)
      n++;
   if (gSquadSlots[3] && gSquadSlots[3]->active)
      n++;
   return n;
}

// the squad slot of a menu entry (0 for an index outside 1..3): the same test is in slot 65, slot 76 and onRender
static inline HudSquadSlot *squadSlot(int idx)
{
   if (idx < 1 || idx > 3)
      return 0;
   return gSquadSlots[idx];
}

// 0x526e00
HudMtrCommand::HudMtrCommand()
{
   setIds.clear();
   setIds.push_back(8);
   setIds.push_back(7);
   resourceSets[0].size.set(0x78, 0x3c);
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[0].tag1 = 0x27134;
   cc[0].pad.set(3, 3);
   cc[0].minWidth = 0x78;
   cc[0].maxWidth = 0xa0;
   cc[0].v4 = 2;
   cc[0].v5 = 3;
   resourceSets[1].size.set(0xa0, 0x3c);
   resourceSets[1].tag0 = 0x24a47;
   resourceSets[1].tag1 = 0x27134;
   cc[1].pad.set(5, 4);
   cc[1].minWidth = 0xa0;
   cc[1].maxWidth = 0x118;
   cc[1].v4 = 3;
   cc[1].v5 = 5;
   cmdAll = true;
   cmdOpen = false;
   cmdSel[0] = false;
   cmdSel[1] = false;
   cmdSel[2] = false;
   lastCount = -1;
}

// 0x526f94 (slot 13)
bool HudMtrCommand::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   return true;
}

// 0x526fac (slot 14)
void HudMtrCommand::onRemove()
{
   cmdOpen = false;
   unmapKeys();
   HudMtrCtrl::onRemove();
}

// 0x526fc8 (slot 65): sizes the window to the widest command text of the current menu
void HudMtrCommand::hudSlot65(int p)
{
   int i;
   HudMtrCtrl::hudSlot65(p);
   if ((bool) resourceSets[hudMode].res0)
   {
      Vector<HudCmdEntry> *list = cmdAll ? &cmdListAll : &cmdListSel;
      extent.x = cc[hudMode].minWidth;
      for (i = 0; i < list->size(); i++)
      {
         int w = resourceSets[hudMode].res0->getStrWidth((*list)[i].name) + cc[hudMode].pad.x * 2;
         if (extent.x < w)
            extent.x = w;
      }
      if (!cmdAll)
      {
         for (i = 0; i < 3; i++)
         {
            if (cmdSel[i])
            {
               HudSquadSlot *s = squadSlot(cmdSquadIdx[i]);
               if (s && s->name)
               {
                  int w = resourceSets[hudMode].res0->getStrWidth(s->name) + cc[hudMode].pad.x * 3 + resourceSets[hudMode].res1->width;
                  if (extent.x < w)
                     extent.x = w;
               }
            }
         }
      }
      if (cc[hudMode].maxWidth < extent.x)
         extent.x = cc[hudMode].maxWidth;
      int n = list->size();
      if (n > 10)
         n = 10;
      extent.y = resourceSets[hudMode].res0->getHeight() + cc[hudMode].pad.y +
                 (resourceSets[hudMode].res0->getHeight() + cc[hudMode].pad.y) * (n + 1) + 3;
      if (!cmdAll)
      {
         int sel = 0;
         for (i = 0; i < 3; i++)
            if (cmdSel[i])
               sel++;
         extent.y += (resourceSets[hudMode].res0->getHeight() + cc[hudMode].pad.y) * sel + cc[hudMode].pad.y;
      }
   }
}

// 0x527250 (slot 30)
void HudMtrCommand::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   HudMtrCtrl::onRender(sfc, offset, updateRect);
   if (mtrFlag1e8 && (cmdOpen || hudFlag1c8))
   {
      RectI r(offset.x + 1, offset.y + 1, offset.x + extent.x - 2, offset.y + extent.y - 2);
      sfc->setHazeSource(GFX_HAZE_NONE);
      sfc->setShadeSource(GFX_SHADE_NONE);
      sfc->setFillMode(GFX_FILL_CONSTANT);
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
      if (mtrState & 2)
         sfc->drawRect2d_f(&r, 0xf7);
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      GFXFont *font = resourceSets[hudMode].res0;
      sfc->drawRect2d(&r, 0xf6);
      Point2I l1(r.upperL.x, font->getHeight() + offset.y + 4);
      Point2I l2(r.lowerR.x, l1.y);
      sfc->drawLine2d(&l1, &l2, 0xf6);
      const char *title = SimTagDictionary::getString(manager, cmdAll ? 0x1fdbe : 0x1fdc1);
      Point2I at((extent.x - font->getStrWidth(title) >> 1) + offset.x, offset.y + 1);
      sfc->drawText_p(font, &at, title);
      if (cmdOpen)
      {
         at.x = cc[hudMode].pad.x + offset.x;
         at.y = cc[hudMode].pad.y + l1.y - 3;
         int i;
         if (!cmdAll)
         {
            for (i = 0; i < 3; i++)
            {
               if (cmdSel[i])
               {
                  HudSquadSlot *s = squadSlot(cmdSquadIdx[i]);
                  Point2I bp(at.x, cc[hudMode].v5 + at.y);
                  sfc->drawBitmap2d(resourceSets[hudMode].res1, &bp, GFX_FLIP_NONE);
                  if (s->name)
                  {
                     Point2I tp(resourceSets[hudMode].res1->width + at.x + cc[hudMode].pad.x, at.y);
                     sfc->drawText_p(font, &tp, s->name);
                  }
                  at.y += font->getHeight() + cc[hudMode].pad.y;
               }
            }
            l1.y = at.y;
            l2.y = at.y;
            sfc->drawLine2d(&l1, &l2, 0xf6);
            at.y += cc[hudMode].pad.y;
         }
         Vector<HudCmdEntry> *list = cmdAll ? &cmdListAll : &cmdListSel;
         if (pageCount(cmdAll) <= cmdPage)
            cmdPage = 0;
         i = cmdPage * 9;
         int end = i + 9;
         if (list->size() < end)
            end = list->size();
         if (list->size() == 10)
            end = 10;
         int num = 1;
         char buf[256];
         for (; i < end; i++)
         {
            sprintf(buf, "%d %s", num, (*list)[i].name);
            sfc->drawText_p(font, &at, buf);
            at.y += font->getHeight() + cc[hudMode].pad.y;
            num++;
            if (num >= 10)
               num = 0;
         }
         if (list->size() > 10)
         {
            sprintf(buf, "0 %s", SimTagDictionary::getString(manager, 0x1fedf));
            sfc->drawText_p(font, &at, buf);
            at.y += font->getHeight() + cc[hudMode].pad.y;
         }
         sprintf(buf, "ESC %s", SimTagDictionary::getString(manager, 0x1fbdd));
         sfc->drawText_p(font, &at, buf);
      }
   }
}

// 0x527748 (slot 71)
void HudMtrCommand::hudSlot71(int a)
{
   switch (a)
   {
      case 8:
         mtrState = 1;
         hudSlot70();
         break;
      case 7:
         mtrState = 2;
         hudSlot70();
         break;
      default:
         HudMtrCtrl::hudSlot71(a);
   }
}

// 0x527780 (slot 73)
int HudMtrCommand::hudSlot73()
{
   int r = 7;
   if (mtrState != 2)
      r++;
   return r;
}

// 0x527794 (slot 43)
void HudMtrCommand::onPreRender()
{
   if (cmdDirty)
   {
      hudSlot65(hudMode);
      hudSlot63(hudScale);
      cmdDirty = false;
   }
   if (cmdOpen && !cmdAll)
   {
      int n = liveSquads();
      if (n != lastCount)
      {
         int page = cmdPage;
         hudSlot76();
         lastCount = liveSquads();
         cmdPage = page;
      }
   }
}

// 0x527894 (slot 76)
void HudMtrCommand::hudSlot76()
{
   cmdPage = 0;
   if (!cmdAll)
   {
      int n = liveSquads();
      if (n == 0)
      {
         cmdOpen = false;
         cmdSel[0] = false;
         cmdSel[1] = false;
         cmdSel[2] = false;
      }
      for (int i = 0; i < 3; i++)
      {
         if (cmdSel[i])
         {
            HudSquadSlot *s = squadSlot(cmdSquadIdx[i]);
            cmdSel[i] = s && s->active;
         }
      }
      if (!cmdSel[0] && !cmdSel[1] && !cmdSel[2])
         cmdOpen = false;
   }
   if (cmdOpen)
   {
      Console->setBoolVariable("$Client::InCommandMenu", true);
      mapKeys();
   }
   else
   {
      Console->setBoolVariable("$Client::InCommandMenu", false);
      unmapKeys();
   }
   hudSlot65(hudMode);
   hudSlot63(hudScale);
}

// 0x5279e8 (GUESS 0.3): maps the keys 1..9, 0, ESC to the action 0x7a193 and puts the map on the action handler
void HudMtrCommand::mapKeys()
{
   if (keyMap.map.size() == 0)
   {
      keyMap.clear();
      SimInputEvent ev;
      ev.deviceInst = 0;
      ev.fValue = 0;
      ev.deviceType = 3;
      ev.objType = 10;
      ev.action = 1;
      ev.modifier = 0;
      SimActionEvent act;
      act.action = 0x7a193;
      act.fValue = -1.0f;
      for (int i = 0; i < 11; i++)
      {
         ev.objInst = cmdKeys[i];
         act.fValue = (float) i;
         keyMap.mapEvent(&ev, &act, 2);
      }
   }
   SimActionHandler::find(manager)->push(this, &keyMap);
}

// 0x527aec (GUESS 0.3)
void HudMtrCommand::unmapKeys()
{
   SimActionHandler::find(manager)->pop(this, &keyMap);
}

// 0x527b10 (slot 8)
bool HudMtrCommand::processEvent(const SimEvent *ev)
{
   switch (ev->type)
   {
      case 0x40b:
         return onActionEvent(static_cast<const SimActionEvent *>(ev));
   }
   return HudMtrCtrl::processEvent(ev);
}

// 0x527b28 (GUESS 0.3): a menu key was pressed
bool HudMtrCommand::onActionEvent(const SimActionEvent *ev)
{
   if (ev->action != 0x7a193)
      return false;
   if (hudFlag1c8)
      return false;
   Vector<HudCmdEntry> *list = cmdAll ? &cmdListAll : &cmdListSel;
   int key = (int) ev->fValue;
   if (list->size() > 10 && key == 9)
   {
      cmdPage++;
      if (pageCount(cmdAll) <= cmdPage)
         cmdPage = 0;
      return true;
   }
   else
   {
      if (list->size() <= 10)
         cmdPage = 0;
      if (key != 10)
      {
         int idx = cmdPage * 9 + key;
         if (list->size() <= idx)
            return false;
         issueOrder(&(*list)[idx]);
      }
      Console->setBoolVariable("$Client::InCommandMenu", false);
      cmdSel[0] = false;
      cmdSel[1] = false;
      cmdSel[2] = false;
      cmdOpen = false;
      unmapKeys();
      hudSlot65(hudMode);
      hudSlot63(hudScale);
      return true;
   }
}

// 0x527c48 (GUESS 0.3): the number of pages of nine
int HudMtrCommand::pageCount(bool all)
{
   Vector<HudCmdEntry> *list = all ? &cmdListAll : &cmdListSel;
   int n = list->size() / 9;
   if (list->size() % 9 != 0)
      n++;
   return n;
}

// 0x527c7c: sets the $Order:: variables (the target the vehicle looks at, the point it looks at, the navigation marker) and runs the command for the
// squad (or each selected squadmate)
void HudMtrCommand::issueOrder(const HudCmdEntry *entry)
{
   SimObject *t604 = reinterpret_cast<SimObject *>(vehicle()->unk604);
   SimNetObject *tobj = dynamic_cast<SimNetObject *>(t604);
   Console->setIntVariable("$Order::Target", tobj ? tobj->getNetIndex() : -1);
   SimContainer *root = dynamic_cast<SimContainer *>(manager->findObject(7));
   SimContainerQuery query;
   query.id = vehicle()->getId();
   query.type = -1;
   query.mask = 0x12002;
   TMat3F eye;
   vehicle()->getEyeTransform(&eye);
   query.box.fMin = eye.p;
   m_mul(Point3F(0, 2000.0f, 0), eye, &query.box.fMax);
   SimCollisionInfo info;
   Point3F pos;
   if (root->findLOS(query, &info, SimCollisionImageQuery::Normal))
      m_mul(info.surfaces[0].position, info.surfaces.tWorld, &pos);
   else
      m_mul(Point3F(0, Console->getFloatVariable("$Order::LosDefaultLen", 1500.0f), 0), eye, &pos);
   Console->setFloatVariable("$Order::PosX", pos.x);
   Console->setFloatVariable("$Order::PosY", pos.y);
   HudNavMarker *nav = reinterpret_cast<HudNavMarker *>(vehicle()->sub_4690b8());
   if (nav)
   {
      Console->setBoolVariable("$Order::NavPosSet", true);
      Point3F np = nav->pos;
      Console->setFloatVariable("$Order::NavPosX", np.x);
      Console->setFloatVariable("$Order::NavPosY", np.y);
   }
   else
      Console->setBoolVariable("$Order::NavPosSet", false);
   Console->evaluate("focusServer();", true, 0, 0);
   if (cmdAll)
      Console->evaluate(entry->command, true, 0, 0);
   else
   {
      for (int i = 0; i < 3; i++)
      {
         if (cmdSel[i])
         {
            Console->evaluatef("$Order::Recipient = \"PlayerSquad\\\\squadmate%d\";", i + 1);
            Console->evaluate(entry->command, true, 0, 0);
         }
      }
   }
   Console->evaluate("focusClient();", true, 0, 0);
}

// 0x527f58 (GUESS 0.2): adds a command to the whole-squad (all) or selected-squadmates list; an existing one of that name is replaced
void HudMtrCommand::addCommand(const char *name, const char *command, bool all)
{
   removeCommand(name, all);
   HudCmdEntry e;
   e.name = stringTable.insert(name);
   e.command = stringTable.insert(command);
   if (all)
      cmdListAll.push_back(e);
   else
      cmdListSel.push_back(e);
   cmdDirty = true;
}

// 0x52802c (GUESS 0.2)
void HudMtrCommand::removeCommand(const char *name, bool all)
{
   StringTableEntry n = stringTable.insert(name);
   Vector<HudCmdEntry> *list = all ? &cmdListAll : &cmdListSel;
   for (int i = 0; i < list->size(); i++)
   {
      if (n == (*list)[i].name)
      {
         list->erase(i);
         cmdPage = 0;
         cmdDirty = true;
         return;
      }
   }
}

};
