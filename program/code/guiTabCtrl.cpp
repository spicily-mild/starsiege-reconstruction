// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTabCtrl (0x4f2f58-0x4f44fc plus the Responder thunks 0x4f451c-0x4f4564) and
// the three overrides of SimGui::GuiTabList (0x4f4038, 0x4f4218, 0x4f437c, 0x4f44fc). Layout and names: guiTabCtrl_p.h (all names
// GUESSES, confidence 0.3-0.4).
// Bounds (evidence): the file starts at 0x4f2f58, the GuiTabCtrl constructor (the only user of vtable 0x6d9604); the nine 8-byte
// Responder thunks 0x4f2f10-0x4f2f50 before it end the previous GUI file (GuiStatusDisp, starts 0x4f27cc). It ends with the ten 8-byte
// Responder thunks 0x4f451c-0x4f4564 of GuiTabCtrl's vtable (the GUI file-end marker); 0x4f456c is the GuiLoadDisplay constructor
// (another file). GuiTabList's constructor is not in this file (0x4d2284), so its vtable (0x6d5104) is not either.
// Data: the literals ".sae" (end of the previous file's data), "bad tag" 0x6d95e5, "IDPBA_TAB*" 0x6d95ed, then the vtable 0x6d9604.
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

// 0x4f2f58
GuiTabCtrl::GuiTabCtrl()
{
   onSelectedCursorTag = 0x224d6;
   lastActive = false;
   active = true;
   iconTag = 0;
   pad34c = 0;
   selected = false;
   style = 1;
   subTag = 0x222de;
   subText[0] = '\0';
   subLineGap = -4;
   ghost = false;
   blinking = false;
   blinkOn = false;
}

// 0x4f2ff0
void GuiTabCtrl::setTabState(bool state)
{
   blinking = state;
   blinkOn = true;
   blinkTime = manager->getCurrentTime();
   setUpdate();
}

// 0x4f3014
void GuiTabCtrl::setSubText(const char *txt)
{
   if (txt)
   {
      strncpy(subText, txt, 79);
      textTag = 0;
   }
   else if (subTag)
   {
      const char *s = SimTagDictionary::getString(manager, subTag);
      if (!s)
         strncpy(subText, "bad tag", 79);
      else
         strncpy(subText, s, 79);
   }
   subText[79] = '\0';
   setUpdate();
}

// 0x4f308c (slot 35)
bool GuiTabCtrl::pointInControl(Point2I &pt)
{
   if (root->inEditMode())
      return Parent::pointInControl(pt);
   if (!Parent::pointInControl(pt))
      return false;
   Int32 x = pt.x - position.x;
   Int32 y = pt.y - position.y;
   if (!bool(tabBma))
      return false;
   GFXBitmap *left = tabBma->getBitmap(selected ? 7 : 3);
   GFXBitmap *mid = tabBma->getBitmap(selected ? 15 : 11);
   BYTE pixel;
   if (x < left->getWidth())
      pixel = left->pBits[y * left->getStride() + x];
   else if (extent.x - left->getWidth() < x)
      pixel = left->pBits[y * left->getStride() + extent.x - x];
   else
      pixel = mid->pBits[mid->getStride() * y];
   if (pixel)
      return true;
   return false;
}

// 0x4f320c
void GuiTabCtrl::setStyle(Int32 s)
{
   style = s;
   switch (style)
   {
   case 0:
      loadTabBitmaps(0x29828);
      setFont(0x24e01);
      setFontHL(0x24e00);
      setFontDisabled(0x24e04);
      textVPosDelta = -2;
      return;
   case 1:
      loadTabBitmaps(0x29829);
      setFont(0x24e01);
      setFontHL(0x24e00);
      setFontDisabled(0x24e04);
      textVPosDelta = 2;
      return;
   }
}

// 0x4f32ac (slot 66; the Responder thunk is 0x4f452c)
DWORD GuiTabCtrl::onMessage(SimObject *sender, DWORD msg)
{
   if (msg == TAB_SELECT_MSG)
      selected = false;
   return msg;
}

// 0x4f32c0 (slot 43)
void GuiTabCtrl::onPreRender()
{
   if (blinking && 0.25f < manager->getCurrentTime() - blinkTime)
   {
      blinkOn = !blinkOn;
      blinkTime = manager->getCurrentTime();
      setUpdate();
   }
   if (active != lastActive)
   {
      lastActive = active;
      setUpdate();
   }
}

// 0x4f3334 (slot 52)
void GuiTabCtrl::onAction()
{
   messageSiblings(TAB_SELECT_MSG);
   static_cast<Responder *>(parent)->onMessage(this, TAB_SELECT_MSG);
   selected = true;
   Parent::onAction();
}

// 0x4f3368 (slot 30)
void GuiTabCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (bool(tabBma))
   {
      GFXBitmap *left;
      GFXBitmap *mid;
      if (!active || ghost)
         left = tabBma->getBitmap(selected ? 4 : 0);
      else if (static_cast<Responder *>(this) == root->getFirstResponder() || (blinking && blinkOn))
         left = tabBma->getBitmap(selected ? 6 : 2);
      else
         left = tabBma->getBitmap(selected ? 5 : 1);
      if (!active || ghost)
         mid = tabBma->getBitmap(selected ? 12 : 8);
      else if (static_cast<Responder *>(this) == root->getFirstResponder() || (blinking && blinkOn))
         mid = tabBma->getBitmap(selected ? 14 : 10);
      else
         mid = tabBma->getBitmap(selected ? 13 : 9);

      Int32 x = left->getWidth() + offset.x;
      Int32 end = offset.x + extent.x - left->getWidth();
      Point2I pt;
      for (; x < end; x += mid->getWidth())
      {
         pt.set(x, offset.y);
         sfc->drawBitmap2d(mid, &pt);
      }
      sfc->drawBitmap2d(left, &offset);
      pt.set(end, offset.y);
      sfc->drawBitmap2d(left, &pt, GFX_FLIP_X);

      if (!selected && style == 1)
      {
         RectI r(offset.x, offset.y, offset.x + extent.x, offset.y + extent.y - 8);
         RectI clip(&updateRect.fMin, &updateRect.fMax);
         if (!rectClip(&r, &clip))
            return;
         r.lowerR.x -= 1;
         r.lowerR.y -= 1;
         sfc->setClipRect(&r);
      }

      if (bool(iconBma))
      {
         GFXBitmap *icon;
         if (!active || ghost)
            icon = iconBma->getBitmap(0);
         else
         {
            icon = iconBma->getBitmap((stateDepressed || (blinking && blinkOn)) ? 2 : 1);
         }
         pt.x = (extent.x - icon->getWidth() >> 1) + offset.x;
         pt.y = (extent.y - icon->getHeight() >> 1) + offset.y + textVPosDelta;
         sfc->drawBitmap2d(icon, &pt);
      }
      else
      {
         GFXFont *font;
         if (!active)
            font = hFontDisabled;
         else
            font = selected ? hFontHL : hFont;
         if (font)
         {
            if (style == 0)
            {
               pt.x = (extent.x - font->getStrWidth(text) >> 1) + offset.x;
               pt.y = (extent.y - font->getHeight() >> 1) + offset.y + textVPosDelta;
               sfc->drawText_p(font, &pt, text);
            }
            else
            {
               pt.x = (extent.x - font->getStrWidth(text) >> 1) + offset.x;
               pt.y = offset.y + textVPosDelta;
               sfc->drawText_p(font, &pt, text);
               pt.x = (extent.x - font->getStrWidth(subText) >> 1) + offset.x;
               pt.y += font->getHeight() + subLineGap;
               sfc->drawText_p(font, &pt, subText);
            }
         }
      }
   }
}

// 0x4f3a20 (functional, NOT exact: register choice only, funcdiff -S identical after normalisation. The last statement's GFXBitmap
// temporary goes to ebp here, to edx in retail; 9 spellings, the permuter and two variant rounds did not move it: stop rule)
void GuiTabCtrl::loadTabBitmaps(Int32 tag)
{
   if (manager)
   {
      ResourceManager *res = SimResource::get(manager);
      if (res)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         tabBma = res->load(name, true);
         if (bool(tabBma))
         {
            for (int i = 0; i < tabBma->getCount(); i++)
               tabBma->getBitmap(i)->attribute |= 1;
            extent.y = tabBma->getBitmap(13)->height;   // 171st (c25_tab): the field, not the inline getHeight(): retail keeps the value in edx with no pooled temp (as SimGuiGuiBmaAnimate.cpp:119)
         }
      }
   }
}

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
