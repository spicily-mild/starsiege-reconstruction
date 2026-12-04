// Reconstruction (retail 1.000), Starsiege-only form of Tribes FearGui::FGPopUpMenu (fearGuiPopUpMenu.cpp): SimGui::GuiPopUpMenu, the right-click
// menu of the IRC lists. Header file name is a GUESS (0.4). Names: Tribes FGPopUpMenu / fork header (AlexHuck): rsCheck.., pos, ext, menuItems,
// MenuEntry{offset, extent, lpszText, fTargeted, dwTag, dwFlags}; the retail member ORDER and OFFSETS are decided from retail:
// RTTI SimGui::GuiPopUpMenu 484 B (0x1e4), base SimGui::Control@0, vtable 0x6d5ca8 (56 slots), Responder vtable 0x6d5d90 at +0x6c.
// Layout evidence (ctor 0x4d5770, dtor 0x4d57fc, onWake 0x4d5acc, appendMenu 0x4d5918, onRender 0x4d5d8c):
//   +0x1ac rsCheck (tag 0x271d2)   +0x1b0 rsCheckHL (0x271d4)   +0x1b4 rsCheckDS (0x271d3)     [Resource<GFXBitmap>]
//   +0x1b8 rsFont (0x251df)        +0x1bc rsFontHL (0x251de)    +0x1c0 rsFontDS (0x251e2)      [Resource<GFXFont>]
//   +0x1c4 Point2I pos   +0x1cc Point2I ext   +0x1d4 Vector<MenuEntry *> menuItems (chunk 5; count +0x1d4, array +0x1e0) = 0x1e4.
// MenuEntry (0x20 B; ctor 0x4d6288 zeroes dwFlags, fTargeted, lpszText; dtor 0x4d6298 frees lpszText):
//   +0 dwFlags  +4 dwTag  +8 bool fTargeted  +0xc char *lpszText  +0x10 Point2I offset  +0x18 Point2I extent.
// Virtual slots 51..55 are new in this class (Responder overrides): 51 onMouseMove 0x4d5cbc, 52 onMouseDragged 0x4d5cb0 (-> 51),
// 53 onRightMouseDragged 0x4d5ca4 (-> 51), 54 onMouseUp 0x4d5c2c, 55 onRightMouseUp 0x4d5c20 (-> 54). Slot 44 onWake, 30 onRender, 7 dtor.
// Retail differs from Tribes: onMouseUp pops the dialog (popDialogControl) and sends the tag to the Responder chain's onMessage; no makeFirstResponder /
// handleDLGClose; onMouseMove has no deactivate-by-hit-area form of Tribes' loop.
#ifndef _SIMGUIPOPUPMENU_H_
#define _SIMGUIPOPUPMENU_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simResource.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "tVector.h"

namespace SimGui
{

// MENU_* values from the flags retail passes (MENU_STRING 1 | CHECKED 2 | DISABLED 4; 8 = a separator).
enum { MENU_STRING = 1, MENU_CHECKED = 2, MENU_DISABLED = 4, MENU_SEPARATOR = 8 };


class GuiPopUpMenu : public Control
{
private:
   typedef Control Parent;
public:
   struct MenuEntry   // retail RTTI: Vector<SimGui::GuiPopUpMenu::MenuEntry *> (descriptor 0x4cbd2c), nested as in the fork header (AlexHuck); was PopUpMenuEntry (166th)
   {
      DWORD dwFlags;          // +0
      DWORD dwTag;            // +4
      bool fTargeted;         // +8
      char *lpszText;         // +0xc
      Point2I offset;         // +0x10
      Point2I extent;         // +0x18

      MenuEntry();       // 0x4d6288 (out of line, defined in simGuiPopUpMenu.cpp)
      ~MenuEntry();      // 0x4d6298
   };
   Resource<GFXBitmap> rsCheck;               // +0x1ac
   Resource<GFXBitmap> rsCheckHL;             // +0x1b0
   Resource<GFXBitmap> rsCheckDS;             // +0x1b4
   Resource<GFXFont> rsFont;                  // +0x1b8
   Resource<GFXFont> rsFontHL;                // +0x1bc
   Resource<GFXFont> rsFontDS;                // +0x1c0
   Point2I pos;                               // +0x1c4
   Point2I ext;                               // +0x1cc
   Vector<MenuEntry *> menuItems;        // +0x1d4

   GuiPopUpMenu();                                                // 0x4d5770
   virtual ~GuiPopUpMenu();                                       // slot 7, 0x4d57fc
   virtual Persistent::AbstractTaggedClass *getClass();           // slot 5 (another file)
   void appendMenu(int flags, int id = 0, const char *text = NULL);   // 0x4d5918
   void setPos(const Point2I &pos);                               // 0x4d5ab4
   bool inHitArea(const Point2I &point);                          // 0x4d5bd8
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4d5d8c
   virtual void onWake();                                         // slot 44, 0x4d5acc
   virtual void onMouseMove(const Event &event);                  // slot 51, 0x4d5cbc
   virtual void onMouseDragged(const Event &event);               // slot 52, 0x4d5cb0
   virtual void onRightMouseDragged(const Event &event);          // slot 53, 0x4d5ca4
   virtual void onMouseUp(const Event &event);                    // slot 54, 0x4d5c2c
   virtual void onRightMouseUp(const Event &event);               // slot 55, 0x4d5c20
};

};

#endif
