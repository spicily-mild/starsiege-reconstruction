// Reconstruction (retail 1.000), Starsiege-only: part 5 of simGuiChatRecieve.cpp, retail 0x4f51d0-0x4f5583: SimGui::GuiChatRecieve::onAdd, onWake, onRender (the
// code of the twin recon/twins/int/code/ComboPopUp_4f52f4.cpp at 0x4f52f4: the lead drops that twin line when this part is swapped), onRemove, resize, onPreRender
// and layout (7 functions, no _DATA, no vtable: the constructor is in simGuiChatRecieve_p1.cpp with the data). Bounds, layout and names:
// simGuiChatRecieve.cpp, guiChatRecieve_p.h.
#include "guiChatRecieve_p.h"

namespace SimGui
{

// 0x4f51d0 (slot 13)
bool GuiChatRecieve::onAdd()
{
   if (!SimpleText::onAdd())
      return false;
   scroll = new GuiScrollCtrl;
   scroll->forceHScrollBar = 1;
   scroll->forceVScrollBar = 0;
   scroll->pbaTag = 0x29811;
   manager->addObject(scroll);
   addObject(scroll);
   list = new Control;
   manager->addObject(list);
   scroll->addObject(list);
   list->setStable(true);
   manager->assignId(this, 0x27f);
   resize(position, extent);
   return true;
}

// 0x4f52b4 (slot 44): show the lines already received (object 0x287 holds the chat messages, newest first)
void GuiChatRecieve::onWake()
{
   SimManager *mgr = manager;
   SimObjectList &msgs = static_cast<HudMsgSet *>(mgr->findObject(0x287))->items();
   for (int i = msgs.size() - 1; i >= 0; i--)
      addMessage(reinterpret_cast<HudChatMsg *>(msgs[i]), false);
}

// 0x4f52f4 (slot 30; the same function as the twin ComboPopUp::onRender)
void GuiChatRecieve::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   renderChildControls(sfc, offset, updateRect);
}

// 0x4f5318 (slot 14)
void GuiChatRecieve::onRemove()
{
   Control::onRemove();
}

// 0x4f5320 (slot 32)
void GuiChatRecieve::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   position = newPosition;
   extent = newExtent;
   scroll->position.set(0, 0);
   scroll->extent = extent;
   list->extent.x = 0x203;
   layout();
   setUpdate();
}

// 0x4f539c (slot 43): follow the newest line while its bottom is inside the view
void GuiChatRecieve::onPreRender()
{
   if (list->size() != 0)
   {
      SimObject **e = list->end();
      e--;
      followBottom = static_cast<Control *>(*e)->position.y + list->position.y < scroll->extent.y;
   }
}

// 0x4f53ec: stack the lines, size the list and keep the view at the newest line (or where it was)
void GuiChatRecieve::layout()
{
   Point2I oldPos = list->position;
   int y = 0;
   Point2I oldExt = list->extent;
   TextFormat *t = 0;
   for (Control::iterator it = list->begin(); it < list->end(); it++)
   {
      t = static_cast<TextFormat *>(*it);
      t->position.set(0, y);
      t->extent.y = t->getHeight();
      y += t->extent.y - 4;
   }
   if (list->size() == 0)
      list->extent.y = 10;
   else
      list->extent.y = y + 6;
   list->position.set(0, 0);
   if (list->extent.y > scroll->extent.y)
   {
      if (followBottom)
         list->position.y = scroll->extent.y - list->extent.y;
      else
      {
         list->position.y = oldPos.y - (list->extent.y - oldExt.y) + t->extent.y;
         if (list->position.y > 0)
            list->position.y = 0;
         if (scroll->extent.y - list->extent.y > list->position.y)
            list->position.y = scroll->extent.y - list->extent.y;
      }
   }
   list->resize(list->position, list->extent);
}

};
