// Part 2 of guiTabCtrl.cpp (agent wa_tablist): retail 0x4f3b48-0x4f4564.
#include "guiTabCtrl_p.h"
#include "inspect.h"
#include "r_clip.h"

#define IDITG_TEXT_TAG     1100020   // 0x10c8f4
#define IDITG_PBA_TAG      1100027   // 0x10c8fb
#define IDITG_TAB_STYLE    402010    // 0x6225a (GUESS: the style list; its entries are 402011 = 0, 402013 = 1)
#define IDITG_TAB_STYLE_0  402011    // 0x6225b
#define IDITG_TAB_STYLE_1  402013    // 0x6225d
#define TAB_SELECT_MSG     0x22665   // the message the tabs send each other (messageSiblings), GUESS

namespace SimGui
{

// 0x4f3b48
void GuiTabCtrl::loadIconBitmaps(Int32 tag)
{
   if (manager)
   {
      ResourceManager *res = SimResource::get(manager);
      if (res)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         iconBma = res->load(name, true);
         if (bool(iconBma))
         {
            for (int i = 0; i < iconBma->getCount(); i++)
               iconBma->getBitmap(i)->attribute |= 1;
         }
      }
   }
}

// 0x4f3c30 (slot 13)
bool GuiTabCtrl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   setStyle(style);
   loadIconBitmaps(iconTag);
   setSubText(0);
   return true;
}

// 0x4f3c6c (slot 1)
Persistent::Base::Error GuiTabCtrl::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(subTag);
   sio.write(style);
   sio.write(zero);
   sio.write(iconTag);
   return Parent::write(sio, version, user);
}

// 0x4f3d8c (slot 0)
Persistent::Base::Error GuiTabCtrl::read( StreamIO &sio, int version, int user )
{
   Int32 dummy, s;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&subTag);
   sio.read(&s);
   style = s;
   sio.read(&dummy);
   sio.read(&iconTag);
   return Parent::read(sio, version, user);
}

// 0x4f3e7c (slot 11)
void GuiTabCtrl::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Int32 s;
   insp->readSimTagPairList(IDITG_TAB_STYLE, s);
   insp->read(IDITG_PBA_TAG, NULL, NULL, iconTag);
   insp->read(IDITG_TEXT_TAG, NULL, NULL, NULL, subTag);
   setStyle(s);
   loadIconBitmaps(iconTag);
   setSubText(0);
}

// 0x4f3f78 (slot 12)
void GuiTabCtrl::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->writeSimTagPairList(IDITG_TAB_STYLE, style, 2, IDITG_TAB_STYLE_0, 0, IDITG_TAB_STYLE_1, 1);
   insp->write(IDITG_PBA_TAG, true, "IDPBA_TAB*", iconTag);
   insp->write(IDITG_TEXT_TAG, false, 130000, 139999, subTag);
}

// 0x4f4038 (slot 36)
Control *GuiTabList::findHitControl(const Point2I &pt)
{
   Point2I p = pt;
   GuiTabCtrl *tab;
   iterator i;
   for (i = begin(); i != end(); i++)
   {
      tab = dynamic_cast<GuiTabCtrl *>(*i);
      if (tab->selected && tab->flags.test(Visible) && tab->pointInControl(p))
      {
         p.x -= tab->position.x;
         p.y -= tab->position.y;
         return tab->findHitControl(p);
      }
   }
   for (i = end();;)
   {
      if (i == begin())
         break;
      i--;
      tab = dynamic_cast<GuiTabCtrl *>(*i);
      if (!tab->selected && tab->active && tab->flags.test(Visible) && tab->pointInControl(p))
      {
         p.x -= tab->position.x;
         p.y -= tab->position.y;
         return tab->findHitControl(p);
      }
   }
   for (i = end();;)
   {
      if (i == begin())
         break;
      i--;
      tab = dynamic_cast<GuiTabCtrl *>(*i);
      if (!tab->selected && !tab->active && tab->flags.test(Visible) && tab->pointInControl(p))
      {
         p.x -= tab->position.x;
         p.y -= tab->position.y;
         return tab->findHitControl(p);
      }
   }
   return this;
}

// 0x4f4218 (slot 30)
void GuiTabList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   iterator i;
   for (i = begin(); i != end(); i++)
   {
      GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(*i);
      if (!tab->selected && !tab->active)
         renderTab(tab, sfc, offset, updateRect);
   }
   for (i = begin(); i != end(); i++)
   {
      GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(*i);
      if (!tab->selected && tab->active)
         renderTab(tab, sfc, offset, updateRect);
   }
   for (i = begin(); i != end(); i++)
   {
      GuiTabCtrl *tab = dynamic_cast<GuiTabCtrl *>(*i);
      if (tab->selected)
         renderTab(tab, sfc, offset, updateRect);
   }
}

// 0x4f437c
void GuiTabList::renderTab(Control *ctrl, GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   RectI clipRect(updateRect.fMin, updateRect.fMax);
   clipRect.lowerR -= 1;
   if (ctrl->flags.test(Visible))
   {
      Point2I newOffset = offset;
      Point2I xt = ctrl->extent;
      newOffset += ctrl->position;
      xt += newOffset;
      Box2I bbox(newOffset, xt);
      RectI childClip(bbox.fMin.x, bbox.fMin.y, bbox.fMax.x - 1, bbox.fMax.y - 1);
      if (rectClip(&childClip, &clipRect))
      {
         sfc->setClipRect(&childClip);
         bbox.intersect(updateRect);
         ctrl->onRender(sfc, newOffset, bbox);
      }
   }
}

// 0x4f44fc (slot 66)
DWORD GuiTabList::onMessage(SimObject *sender, DWORD msg)
{
   if (msg == TAB_SELECT_MSG)
   {
      setUpdate();
      return msg;
   }
   return Responder::onMessage(sender, msg);
}

};
