// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiCompList, second pass (complistw8): the setSelected override (slot 66, 0x4e9b0c, 3,820 B),
// onRenderCell (slot 67, 0x4e9374), addCell 0x4e8c84. Retail range 0x4e87c8-0x4ea9f8.
// Bounds (evidence): the file is the 1999 guiCompList file (constructor 0x4e80bc ... Vector<Component *> instances 0x4ea9f8-0x4eab34; see guiCompList.cpp's first
// comment and recon/notes/reports/complistw7_2026-12-05.md); this pass covers the middle run only. The vtable 0x6d8900 slot 66 is 0x4e9b0c: the override of
// GuiCellList::setSelected 0x4e7198 (guiCellList_p.h; the brief's Ghidra name vfunc_68 counts from 0). Names are GUESSES (guiCompList_w8_p.h).
#include "guiCompList_w8_p.h"

WeaponData *findWeaponData(int id);   // 0x49839c

namespace SimGui
{

// 0x4e9374 (slot 67, GUESS 0.4): draws one cell: the bitmap (stretched in the skin list), the frame, the label and the stock count
void GuiCompList::onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset)
{
   Point2I pt(offset.x + 2, offset.y + 1);
   if (skinMode)
   {
      Point2I ext(cellSize.x - 3, cellSize.y - 3);
      if (components[index]->unavailable)
      {
         if ((bool) components[index]->smallDis)
            sfc->drawBitmap2d(components[index]->smallDis, &pt, &ext, GFX_FLIP_NONE);
      }
      else
      {
         if ((bool) components[index]->small)
            sfc->drawBitmap2d(components[index]->small, &pt, &ext, GFX_FLIP_NONE);
      }
   }
   else
   {
      if (components[index]->unavailable)
      {
         if ((bool) components[index]->smallDis)
            sfc->drawBitmap2d(components[index]->smallDis, &pt, GFX_FLIP_NONE);
      }
      else
      {
         if ((bool) components[index]->small)
            sfc->drawBitmap2d(components[index]->small, &pt, GFX_FLIP_NONE);
      }
   }
   bool unavail = components[index]->unavailable;
   RectI rect(offset.x + 1, offset.y, offset.x + cellSize.x - 3, offset.y + cellSize.y - 2);
   int color = index == selected ? 0xec : (unavail ? 0xf3 : 0xee);
   sfc->drawRect2d(&rect, color);
   Point2I st, en;
   st.x = offset.x;
   st.y = offset.y + 3;
   en.x = offset.x;
   en.y = offset.y + cellSize.y - 3;
   sfc->drawLine2d(&st, &en, color);
   en.x = offset.x + cellSize.x - 2;
   st.x = en.x;
   sfc->drawLine2d(&st, &en, color);
   GFXBitmap *corner;
   if (index == selected)
      corner = frame->getBitmap(2);
   else
      corner = frame->getBitmap(!unavail);
   sfc->drawBitmap2d(corner, &offset, GFX_FLIP_NONE);
   Point2I cp(offset.x + cellSize.x - 1 - corner->width, offset.y);
   sfc->drawBitmap2d(corner, &cp, GFX_FLIP_X);
   cp.x = offset.x;
   cp.y = offset.y + cellSize.y - 1 - corner->height;
   sfc->drawBitmap2d(corner, &cp, GFX_FLIP_Y);
   cp.x = offset.x + cellSize.x - 1 - corner->width;
   sfc->drawBitmap2d(corner, &cp, GFX_FLIP_XY);
   const char *label = components[index]->label;
   Resource<GFXFont> &fontRes = unavail ? hFontDisabled : hFont;
   GFXFont *font = fontRes;
   if (label != 0 && *label != 0 && font != 0)
   {
      int w = font->getStrWidth(label);
      Point2I tp((cellSize.x - w >> 1) + offset.x, offset.y + cellSize.y - font->getHeight() - textVPosDelta);
      sfc->drawText_p(font, &tp, label);
   }
   if (inventory != 0 && index > 0)
   {
      int id = components[index]->id;
      int stock = -1;
      unsigned k = kind;
      if (k < 8)
         stock = getComponentStock(findComponent(id));
      else if (k - 8 < 6)
         stock = getVehicleStock(findWeaponData(id));
      if (stock > 0)
      {
         char buf[12];
         sprintf(buf, "%d", stock);
         int w = font->getStrWidth(buf);
         Point2I tp(offset.x + cellSize.x - 6 - w, offset.y);
         sfc->drawText_p(font, &tp, buf);
      }
   }
}


// 0x4e9b0c (setSelected override, GUESS 0.4): selects a cell, shows its data in the vehicle lab panel (tags 0x22561..0x225a2), and mounts the part on the vehicle
void GuiCompList::setSelected(Int32 index)
{
   Parent::setSelected(index);
   bool isComp = false;
   CompRec *comp = 0;
   WeaponData *wdat = 0;
   if (selected < 0)
   {
      unsigned k = kind;
      if (k < 8)
      {
         isComp = true;
         comp = findComponent(vehMountAt(vehicle, kind)->b);
      }
      else if (k - 8 < 6)
      {
         isComp = false;
         WeaponArray *wa = vehicle->weapons;
         int i = kind - 8;
         Weapon *w = i < wa->mounts.size() ? wa->mounts[i].weapon : 0;
         wdat = w->data;
      }
      else if (k == 14)
         Parent::setSelected(0);
   }
   bool unavail = false;
   if (selected != -1)
      unavail = components[selected]->unavailable;
   Control *content = root->getContentControl();
   BitmapCtrl *pic = dynamic_cast<BitmapCtrl *>(content->findControlWithTag(0x22563));
   if (pic)
   {
      if (selected != -1)
      {
         if (unavail)
         {
            if ((bool) components[selected]->largeDis)
               pic->setBitmap(components[selected]->largeDis);
         }
         else
         {
            if ((bool) components[selected]->large)
            {
               pic->setBitmap(components[selected]->large);
               pic->setTransparent(kind != 14);
            }
         }
      }
      else
      {
         if (!isComp)
         {
            if (&wdat->largeBmp != 0 && wdat->largeBmp[0] != 0)
               pic->setBitmap(SimResource::loadByName(manager, wdat->largeBmp, true));
         }
         else if (&comp->largeBmp != 0 && comp->largeBmp[0] != 0)
            pic->setBitmap(SimResource::loadByName(manager, comp->largeBmp, true));
         pic->setTransparent(true);
      }
   }
   ActiveCtrl *frameBtn = dynamic_cast<ActiveCtrl *>(content->findControlWithTag(0x22561));
   if (pic)
      frameBtn->active = !unavail;
   TextWrap *title = dynamic_cast<TextWrap *>(content->findControlWithTag(0x22565));
   if (selected == -1)
   {
      if (!isComp)
         title->setText(SimTagDictionary::getString(manager, wdat->longNameTag));
      else
         title->setText(SimTagDictionary::getString(manager, comp->longNameTag));
      title->enable(true);
   }
   else
   {
      const char *str = components[selected]->name;
      if (title)
      {
         if (str == 0)
            str = SimTagDictionary::getString(manager, 0x1fcbf);
         title->setText(str);
         title->enable(!unavail);
      }
   }

   bool shown = !(kind == 14 || (selected != -1 && components[selected]->id == 0));
   GuiStatusDisp *d = dynamic_cast<GuiStatusDisp *>(content->findControlWithTag(0x22567));
   if (d)
   {
      if (selected == -1)
      {
         if (!isComp)
            d->setIntValue(0, wdat->techLevel);
         else
            d->setIntValue(0, comp->techLevel);
      }
      else
         d->setIntValue(0, components[selected]->techLevel);
      d->normal = !unavail;
      d->setUpdate();
      d->shown = shown;
      d->setUpdate();
   }
   d = dynamic_cast<GuiStatusDisp *>(content->findControlWithTag(0x22566));
   if (d)
   {
      if (selected == -1)
      {
         if (!isComp)
            d->setValue(0, wdat->mass);
         else
            d->setValue(0, comp->mass);
      }
      else
         d->setValue(0, components[selected]->mass);
      d->normal = !unavail;
      d->setUpdate();
      d->shown = shown;
      d->setUpdate();
   }
   d = dynamic_cast<GuiStatusDisp *>(content->findControlWithTag(0x22569));
   if (d)
   {
      if (selected == -1)
      {
         if (!isComp)
            d->setValue(0, wdat->combatValue);
         else
            d->setValue(0, comp->combatValue);
      }
      else
         d->setIntValue(0, (int) components[selected]->combatValue);
      d->normal = !unavail;
      d->setUpdate();
      d->shown = shown;
      d->setUpdate();
   }
   SimpleText *st = dynamic_cast<SimpleText *>(content->findControlWithTag(0x2259e));
   if (st)
   {
      st->setVisible(shown);
      if (shown)
      {
         int tb;
         if (selected == -1)
            tb = isComp ? comp->techBase : wdat->techBase;
         else
            tb = components[selected]->flags;
         st->setFont(unavail ? 0x251d8 : 0x251d6);
         if (tb == 1)
            st->setText(SimTagDictionary::getString(0x1fddc));
         else if (tb == 2)
            st->setText(SimTagDictionary::getString(0x1fddd));
         else if (tb == 4)
            st->setText(SimTagDictionary::getString(0x1fddb));
         else if (tb == 7)
            st->setText(SimTagDictionary::getString(0x1fdde));
      }
   }
   st = dynamic_cast<SimpleText *>(content->findControlWithTag(0x2259f));
   if (st)
   {
      st->setFont(unavail ? 0x251d8 : 0x251d6);
      st->setVisible(shown);
   }
   st = dynamic_cast<SimpleText *>(content->findControlWithTag(0x225a0));
   if (st)
   {
      st->setVisible(shown);
      if (shown)
      {
         int sz;
         if (selected == -1)
            sz = isComp ? comp->mountSize : wdat->size;
         else
            sz = components[selected]->size;
         st->setFont(unavail ? 0x251d8 : 0x251d6);
         if (sz == 0)
            st->setText(SimTagDictionary::getString(0x1fde0));
         else if (sz == 1)
            st->setText(SimTagDictionary::getString(0x1fde1));
         else if (sz == 2)
            st->setText(SimTagDictionary::getString(0x1fde2));
         else if (sz == 3)
            st->setText(SimTagDictionary::getString(0x1fde3));
      }
   }
   st = dynamic_cast<SimpleText *>(content->findControlWithTag(0x225a1));
   if (st)
   {
      st->setFont(unavail ? 0x251d8 : 0x251d6);
      st->setVisible(shown);
   }
   TextFormat *fmt = dynamic_cast<TextFormat *>(content->findControlWithTag(0x225a2));
   if (fmt)
   {
      fmt->setVisible(shown);
      if (shown)
      {
         const char *desc;
         if (selected == -1)
            desc = SimTagDictionary::getString(isComp ? comp->specTag : wdat->descriptionTag);
         else
            desc = SimTagDictionary::getString(components[selected]->spec);
         fmt->setVisible(desc != 0);
         if (desc != 0)
         {
            fmt->setFont(0, unavail ? 0x251d8 : 0x251d6);
            fmt->formatControlString(desc, fmt->extent.x, true, false);
         }
      }
   }
   if (selected != -1)
   {
      unsigned k = kind;
      if (k < 8)
      {
         if (vehicle)
         {
            int id = getSelectedId();
            if (unavail)
               id = 0;
            if (inventory == 0 || !lockedStock)
               vehicle->mountComponent(kind, id);
            else
            {
               vehicle->mountComponent(kind, id);
               if (swapComponentStock(id, mountedId))
               {
                  int saved = mountedId;
                  buildComponentList(techLevel, kind, id, mount);
                  mountedId = saved;
               }
            }
         }
      }
      else if (k - 8 < 6)
      {
         WeaponSetQuery q;
         q.type = 0x492;
         q.mount = kind - 8;
         int id = getSelectedId();
         if (unavail)
            id = 0;
         if (vehicle)
         {
            q.weapon = id ? new Weapon(id) : 0;
            q.old = 0;
            if (q.weapon)
               manager->addObject(q.weapon);
            vehicle->processQuery(&q);
            if (q.old)
               manager->deleteObject(q.old);
            if (inventory && lockedStock && swapWeaponStock(id, mountedId))
            {
               int saved = mountedId;
               buildComponentList(techLevel, kind, id, mount);
               mountedId = saved;
            }
         }
      }
      else if (k == 14)
      {
         SkinShapeQuery q;
         if (vehicle)
            vehicle->processQuery(&q);
         if (components[selected]->name == 0)
         {
            q.shape->loadSkin(0, *getResourceManager(manager));
            q.shape->useCurrentMats();
            delete [] (char *) vehicle->name59c;
            vehicle->name59c = 0;
         }
         else
         {
            char buf[256];
            sprintf(buf, "skins\\%s", (const char *) components[selected]->name);
            q.shape->loadSkin(buf, *getResourceManager(manager));
         }
      }
      TextWrap *t = dynamic_cast<TextWrap *>(content->findControlWithTag(0x2256a));
      if (t)
      {
         if (!unavail)
            t->setText("");
         else
         {
            int tag = 0x1fcc5;
            if (techLevel == 0 || components[selected]->techLevel <= techLevel)
               tag = 0x1fcc7;
            t->setText(SimTagDictionary::getString(manager, tag));
         }
      }
      GuiVehCustController *lab = dynamic_cast<GuiVehCustController *>(content->findControlWithTag(0x2259c));
      if (lab)
         lab->calculateVehicleStats();
   }
}

};
