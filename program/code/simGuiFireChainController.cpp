// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiFireChainController (0x4fc40c-0x4fcda0). Layout and names (all GUESSES except
// the RTTI class name): guiFireChainController_p.h. The file name is a GUESS (0.3).
// Bounds (evidence): the file starts at the constructor 0x4fc40c (first user of vtable 0x6da6b0); the preceding file's helper block
// ends at 0x4fc40b (guiServerInfo.cpp). It ends with the Timer helper set 0x4fcda0-0x4fce94 (helperSet_4fcda0.cpp, already in the relink),
// which follows the thunks 0x4fcd88/0x4fcd90 (the inspect calls) and 0x4fcd98 (the Responder thunk the compiler emits with the vtable).
// 0x4fce94 is the GuiMisBriefController constructor, the next file. Data 0x6da678-0x6da6b0: ".sae" ".dtb" ".dtf" (C38), "$Gui::NoAutoCreate"
// (0x6da687; the "$" is part of the retail literal), the four one-digit literals of onRender ("3" "1" "2" "3"), the type descriptor pointer.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" first (C38)
#include "grdFile.h"
#include "simAction.h"
#include "guiFireChainController_p.h"
#include <string.h>

namespace SimGui
{

// 0x4fc40c
GuiFireChainController::GuiFireChainController()
{
   numCols = 3;
   polledSet = 0;
   title[0] = 0;
   textShift = -3;
}

// 0x4fc454 (slot 13)
bool GuiFireChainController::onAdd()
{
   gap.set(0x5e, 0x2b);
   cellSize.set(0x19, 0x15);
   if (!Parent::onAdd())
      return false;
   const char *s = SimTagDictionary::getString(manager, 0x1fd47);
   if (s)
      strcpy(title, s);
   font = SimResource::loadByTag(manager, 0x24e17, true);
   if (Console->getBoolVariable("$Gui::NoAutoCreate", false))
      return true;
   {
      int tag = 0x22b28;
      Point2I cell(0, 0);
      for (int i = 0; i < 0x12; i++)
      {
         GuiButton *button = new GuiButton;
         manager->addObject(button);
         addObject(button, cell);
         button->setVisible(false);
         button->setStyle(5);
         button->setTag(tag);
         button->message = tag;
         tag++;
         cell.x++;
         if (cell.x == 3)
         {
            cell.x = 0;
            cell.y++;
         }
      }
   }
   return true;
}

// 0x4fc5bc (slot 14)
void GuiFireChainController::onRemove()
{
   if (polledSet)
      clearNotify(polledSet);
   polledSet = 0;
   Parent::onRemove();
}

// 0x4fc5e4 (slot 18)
void GuiFireChainController::onDeleteNotify(SimObject *obj)
{
   if (obj == polledSet)
      polledSet = 0;
   Parent::onDeleteNotify(obj);
}

// 186th round: strict 75.6% -> 79.2% (same size 376 B; -s same shape; left: this in ebx not edi, loop regs rotated).
// 0x4fc5fc (GUESS name): show the check boxes of a vehicle's mounts, ticked from its fire groups
void GuiFireChainController::setVehicle(SimObject *obj)
{
   if (polledSet)
      clearNotify(polledSet);
   SimObject *o = obj;
   polledSet = o;
   if (o)
   {
      deleteNotify(o);
      WeaponArray *w = ((FireChainVehicle *) polledSet)->weapons;
      if (w)
      {
         int limit = w->mounts.size() * 3;
         int tag = 0x22b28;
         int group = 0;
         Weapon *cur = w->getWeapon(group);
         for (int i = 0; i < 0x12; i++)
         {
            GuiButton *button = dynamic_cast<GuiButton *>(findControlWithTag(tag));
            if (button)
            {
               button->setVisible(i < limit && cur != 0);
               if (button->isVisible())
               {
                  button->checked = w->getGroup(i % 3)->isMember(group);
                  button->setUpdate();
               }
            }
            if (i % 3 == 2)
            {
               group++;
               cur = w->getWeapon(group);
            }
            tag++;
         }
         root->rebuildTabList();
      }
   }
}

// 186th round: strict 87.5% -> 91.7% (button && button->isVisible() in one test; -S left: this/tag registers swapped).
// 0x4fc774 (GUESS name): store the check boxes back into the vehicle's fire groups
void GuiFireChainController::applyGroups()
{
   if (polledSet)
   {
      WeaponArray *w = ((FireChainVehicle *) polledSet)->weapons;
      if (w)
      {
         int tag = 0x22b28;
         int group = 0;
         for (int i = 0; i < 0x12; i++)
         {
            GuiButton *button = dynamic_cast<GuiButton *>(findControlWithTag(tag));
            if (button && button->isVisible())
               w->getGroup(i % 3)->setMember(group, button->checked);
            if (i % 3 == 2)
               group++;
            tag++;
         }
      }
   }
}

// 186th round: strict 43.0% unchanged (-S 84.7%: this lives on the stack in retail, locals differ); not worked further.
// 0x4fc83c (slot 30): the grid lines, the titles and one row of text per mount
void GuiFireChainController::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   int count = 0;
   if (polledSet)
   {
      WeaponArray *w = ((FireChainVehicle *) polledSet)->weapons;
      if (w)
         count = w->mounts.size();
   }
   Point2I a(0, 0x27);
   Point2I b(extent.x - 1, 0x27);
   a.x += offset.x;
   a.y += offset.y;
   b.x += offset.x;
   b.y += offset.y;
   sfc->drawLine2d(&a, &b, 0xf6);
   b.x -= 0x4c;
   for (int i = 1; i < count; i++)
   {
      a.y += 0x15;
      b.y += 0x15;
      sfc->drawLine2d(&a, &b, 0xf6);
   }
   b.x = extent.x + offset.x - 1;
   a.y += 0x15;
   b.y += 0x15;
   sfc->drawLine2d(&a, &b, 0xf6);
   a.x = b.x;
   a.y = offset.y;
   sfc->drawLine2d(&a, &b, 0xf6);
   a.y += 0x14;
   for (int i = 0; i < 2; i++)
   {
      a.x -= 0x19;
      b.x -= 0x19;
      sfc->drawLine2d(&a, &b, 0xf6);
   }
   a.y = offset.y;
   a.x -= 0x19;
   b.x -= 0x19;
   sfc->drawLine2d(&a, &b, 0xf6);
   if (font.operator bool())
   {
      int colW = 0x4b;
      Point2I p;
      p.x = ((colW - font->getStrWidth(title)) >> 1) + a.x;
      p.y = ((0x14 - font->getHeight()) >> 1) + textShift + offset.y;
      sfc->drawText_p(font, &p, title);
      p.y += 0x14;
      p.x = extent.x - 1 - colW + offset.x;
      p.x += (0x19 - font->getStrWidth("3")) >> 1;
      sfc->drawText_p(font, &p, "1");
      p.x += 0x19;
      sfc->drawText_p(font, &p, "2");
      p.x += 0x19;
      sfc->drawText_p(font, &p, "3");
      if (polledSet)
      {
         WeaponArray *w = ((FireChainVehicle *) polledSet)->weapons;
         if (w)
         {
            p.x = offset.x + 4;
            p.y = ((0x15 - font->getHeight()) >> 1) + textShift + offset.y + 0x28;
            for (int i = 0; i < w->mounts.size(); i++)
            {
               Weapon *wp = i < w->mounts.size() ? w->mounts[i].weapon : 0;
               if (wp)
               {
                  WeaponData *d = findWeaponData(wp->typeId);
                  if (d)
                     sfc->drawText_p(font, &p, SimTagDictionary::getString(manager, d->shortNameTag));
               }
               p.y += 0x15;
            }
         }
      }
   }
   Control::onRender(sfc, offset, updateRect);
}

// 0x4fcc24 (slot 1)
Persistent::Base::Error GuiFireChainController::write( StreamIO &sio, int version, int user )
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
   return Parent::write(sio, version, user);
}

// 0x4fcce4 (slot 0)
Persistent::Base::Error GuiFireChainController::read( StreamIO &sio, int version, int user )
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
   return Parent::read(sio, version, user);
}

// 0x4fcd88 (slot 12)
void GuiFireChainController::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
}

// 0x4fcd90 (slot 11)
void GuiFireChainController::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
}

};
