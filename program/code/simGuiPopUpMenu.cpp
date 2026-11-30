// Reconstruction (retail 1.000), Starsiege form of Tribes FearGui::FGPopUpMenu (tribes/program/code/fearGuiPopUpMenu.cpp): SimGui::GuiPopUpMenu.
// File name is a GUESS (0.4). Layout and evidence: recon/include/simGuiPopUpMenu.h.
// BOUNDS (evidence 2026-11-30, run popupmenu): code 0x4d5770-0x4d63d4. 0x4d54fc-0x4d576c are the 8-byte Responder thunks of the previous file;
// 0x4d5770 is the constructor (first vtable user of 0x6d5ca8); 0x4d6288-0x4d6314 are the file's own helpers (PopUpMenuEntry ctor 0x4d6288 and dtor 0x4d6298,
// Vector<PopUpMenuEntry *> dtor/ctor/resize 0x4d62c8/0x4d62f8/0x4d6314), 0x4d63ac-0x4d63d3 the five Responder thunks (add eax,-0x6c; jmp);
// 0x4d63d4 is GuiProfilePack (simGuiProfilePack_p0.cpp). Tribes differences (retail 1.000): onMouseUp pops the dialog with popDialogControl and sends the tag
// to onMessage (no makeFirstResponder / handleDLGClose); no root->handleDLGClose; check bitmap drawn at offset.y + 7 (Tribes + 5).
// The ctor/dtor lay out a Control subclass with no DECLARE_PERSISTENT here: getClass (slot 5) is in another file.
#include "simGuiPopUpMenu.h"
#include "simTagDictionary.h"
#include <string.h>

namespace SimGui
{

// 0x4d5770
GuiPopUpMenu::GuiPopUpMenu()
{
   pos.set(0, 0);
   ext.set(0, 0);
}

// 0x4d57fc
GuiPopUpMenu::~GuiPopUpMenu()
{
   for (int i = 0; i < menuItems.size(); i++)
   {
      delete menuItems[i];
   }
   menuItems.clear();
}

// 0x4d5918
void GuiPopUpMenu::appendMenu(int flags, int id, const char *text)
{
   PopUpMenuEntry *menuEntry = new PopUpMenuEntry;

   if ((flags & MENU_STRING) && text)
   {
      menuEntry->lpszText = strnew(text);
      menuEntry->extent.x = rsFont->getStrWidth(text) + 15;
      menuEntry->extent.y = rsFont->fi.baseline + 4;
      menuEntry->offset.x = pos.x + 20;
      menuEntry->offset.y = pos.y + ext.y;
   }
   else if (flags & MENU_SEPARATOR)
   {
      menuEntry->extent.x = ext.x - 7;
      menuEntry->extent.y = rsFont->fi.baseline + 4;
      menuEntry->offset.x = pos.x + 5;
      menuEntry->offset.y = pos.y + ext.y;
   }

   menuEntry->fTargeted = false;
   menuEntry->dwTag = id;
   menuEntry->dwFlags = flags;

   ext.x = max(ext.x, max(menuEntry->extent.x + 20, 150L));
   ext.y += menuEntry->extent.y - 2;

   menuItems.push_back(menuEntry);
}

// 0x4d5ab4
void GuiPopUpMenu::setPos(const Point2I &p)
{
   pos = p;
   setUpdate();
}

// 0x4d5acc
void GuiPopUpMenu::onWake()
{
   rsCheck = SimResource::loadByTag(manager, 0x271d2, true);
   rsCheckHL = SimResource::loadByTag(manager, 0x271d4, true);
   rsCheckDS = SimResource::loadByTag(manager, 0x271d3, true);
   rsFont = SimResource::loadByTag(manager, 0x251df, true);
   rsFontHL = SimResource::loadByTag(manager, 0x251de, true);
   rsFontDS = SimResource::loadByTag(manager, 0x251e2, true);
}

// 0x4d5bd8
bool GuiPopUpMenu::inHitArea(const Point2I &point)
{
   return (point.x >= pos.x && point.y >= pos.y &&
           point.x <= pos.x + ext.x && point.y <= pos.y + ext.y);
}

// 0x4d5c20 (slot 55)
void GuiPopUpMenu::onRightMouseUp(const Event &event)
{
   onMouseUp(event);
}

// 0x4d5c2c (slot 54)
void GuiPopUpMenu::onMouseUp(const Event &event)
{
   if (this == root->getTopDialog())
   {
      if (inHitArea(event.ptMouse))
      {
         for (int i = 0; i < menuItems.size(); i++)
         {
            if (menuItems[i]->fTargeted)
            {
               root->popDialogControl();
               onMessage(this, menuItems[i]->dwTag);
               break;
            }
         }
      }
      else
      {
         root->popDialogControl();
      }
   }
}

// 0x4d5ca4 (slot 53)
void GuiPopUpMenu::onRightMouseDragged(const Event &event)
{
   onMouseMove(event);
}

// 0x4d5cb0 (slot 52)
void GuiPopUpMenu::onMouseDragged(const Event &event)
{
   onMouseMove(event);
}

// 0x4d5cbc (slot 51)
void GuiPopUpMenu::onMouseMove(const Event &event)
{
   if (this == root->getTopDialog())
   {
      for (int i = 0; i < menuItems.size(); i++)
      {
         menuItems[i]->fTargeted = false;
      }

      if (inHitArea(event.ptMouse))
      {
         for (int i = 0; i < menuItems.size(); i++)
         {
            Point2I &cpos = menuItems[i]->offset;
            Point2I &cext = menuItems[i]->extent;

            if (event.ptMouse.x >= pos.x && event.ptMouse.y >= cpos.y &&
                event.ptMouse.x <= pos.x + ext.x && event.ptMouse.y <= cpos.y + cext.y)
            {
               if (!(menuItems[i]->dwFlags & MENU_SEPARATOR) &&
                   !(menuItems[i]->dwFlags & MENU_DISABLED))
               {
                  menuItems[i]->fTargeted = true;
               }
               break;
            }
         }
      }
   }
}

// 0x4d5d8c (slot 30)
void GuiPopUpMenu::onRender(GFXSurface *sfc, Point2I, const Box2I &)
{
   Point2I diff(0, 0);
   Resource<GFXFont> rsUseFont;
   Resource<GFXBitmap> rsBmp;

   if ((pos.x + ext.x) >= (extent.x - 1))
   {
      diff.x = pos.x + ext.x - extent.x + 1;
   }
   if ((pos.y + ext.y + 6) >= (extent.y - 1))
   {
      diff.y = pos.y + ext.y + 6 - extent.y + 1;
   }

   pos -= diff;

   sfc->drawRect2d_f(&RectI(pos.x, pos.y, pos.x + ext.x, pos.y + ext.y + 6), 0xf7);
   sfc->drawRect2d(&RectI(pos.x, pos.y, pos.x + ext.x, pos.y + ext.y + 6), 0xfb);

   for (int i = 0; i < menuItems.size(); i++)
   {
      rsBmp = rsCheck;
      rsUseFont = rsFont;

      menuItems[i]->offset -= diff;

      if (menuItems[i]->dwFlags & MENU_DISABLED)
      {
         rsBmp = rsCheckDS;
         rsUseFont = rsFontDS;
      }
      else if (menuItems[i]->fTargeted)
      {
         Point2I cpos = menuItems[i]->offset;
         Point2I cext = menuItems[i]->extent;

         sfc->drawRect2d_f(&RectI(pos.x + 2, cpos.y + 4, pos.x + ext.x - 3, cpos.y + cext.y), 0xee);

         rsBmp = rsCheckHL;
         rsUseFont = rsFontHL;
      }

      if (menuItems[i]->dwFlags & MENU_STRING)
      {
         if (menuItems[i]->dwFlags & MENU_CHECKED)
         {
            sfc->drawBitmap2d(rsBmp, &Point2I(pos.x + 6, menuItems[i]->offset.y + 7));
         }
         sfc->drawText_p(rsUseFont, &menuItems[i]->offset, menuItems[i]->lpszText);
      }
      else if (menuItems[i]->dwFlags & MENU_SEPARATOR)
      {
         sfc->drawLine2d(
            &Point2I(pos.x + 5, menuItems[i]->offset.y + 4 + menuItems[i]->extent.y / 2),
            &Point2I(pos.x + 5 + ext.x - 11, menuItems[i]->offset.y + 4 + menuItems[i]->extent.y / 2),
            0xfb);
      }
   }
}

// 0x4d6288
PopUpMenuEntry::PopUpMenuEntry()
{
   dwFlags = 0;
   fTargeted = false;
   lpszText = NULL;
}

// 0x4d6298 (out of line: ~GuiPopUpMenu calls it with delete flags 3)
PopUpMenuEntry::~PopUpMenuEntry()
{
   if (lpszText)
   {
      delete [] lpszText;
      lpszText = NULL;
   }
}

};
