// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTabCtrl and SimGui::GuiTabList, a row of tab buttons (the host/options/vehicle
// depot screens: shell/host.gui, options.gui, vehdepot.gui, vehlab.gui). Private header of recon/program/code/guiTabCtrl*.cpp
// (nothing else includes it). Class names are from the retail RTTI (verified); every member and function name except the
// vtable overrides is a GUESS (confidence 0.3-0.4, from the code shapes; no string or 1999 script names them).
//
// RTTI (verified): SimGui::GuiTabCtrl 860 B (0x35c), base SimGui::SimpleText@0 (0x2e0), vtable 0x6d9604 (67 slots; slot 66 is new),
// Responder vtable 0x6d9718 at +0x6c (ten thunks "add eax,-0x6c" 0x4f451c-0x4f4564). SimGui::GuiTabList 736 B (0x2e0), base
// SimpleText, no members; its vtable 0x6d5104 (67 slots) and constructor lie in another file (0x4d2284), only the three overrides
// are here.
//
// GuiTabCtrl layout (constructor 0x4f2f58, setTabState 0x4f2ff0, setSubText 0x4f3014, onRender 0x4f3368, read/write 0x4f3d8c/0x4f3c6c):
//   +0x2e0 Int32 style            0 or 1 (setStyle 0x4f320c: the bitmap array tag 0x29828 / 0x29829 and a text offset -2 / 2)
//   +0x2e4 Resource<GFXBitmapArray> tabBma    the tab frame bitmaps: 0-3 left cap (selected variants 4-7), 8-15 repeated middle
//   +0x2e8 Resource<GFXBitmapArray> iconBma   optional icon (replaces the text); loaded from iconTag
//   +0x2ec Int32 subTag           tag of the second text line (ctor 0x222de = the default string tag 139998)
//   +0x2f0 char subText[80]       second text line (strncpy 79 + NUL at +0x33f)
//   +0x340 (4 B, never read)
//   +0x344 Int32 subLineGap       ctor -4: added to the y of the second line
//   +0x348 bool lastActive        the previous value of the inherited active flag (+0x1b4), onPreRender repaints on change
//   +0x34c Int32 (ctor 0; never read)
//   +0x350 Int32 iconTag          persisted; the tag of the icon bitmap array
//   +0x354 bool selected          this tab is the chosen one (onAction sets it, the message 0x22665 clears it; vehCustController_p.h
//                                 calls it vehTab: the lab lists .veh files while set)
//   +0x355 bool ghost             ctor 0; set -> drawn as inactive although active
//   +0x356 bool blinking          setTabState(bool)
//   +0x357 bool blinkOn           toggled by onPreRender every 0.x s (the float at 0x4f3330) while blinking
//   +0x358 float blinkTime        manager time of the last toggle
#ifndef _GUITABCTRL_P_H_
#define _GUITABCTRL_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include "resManager.h"
#include <string.h>

namespace SimGui
{

class GuiTabCtrl : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Int32 style;                          // +0x2e0
   Resource<GFXBitmapArray> tabBma;      // +0x2e4
   Resource<GFXBitmapArray> iconBma;     // +0x2e8
   Int32 subTag;                         // +0x2ec
   char subText[80];                     // +0x2f0
   Int32 pad340;                         // +0x340
   Int32 subLineGap;                     // +0x344
   bool lastActive;                      // +0x348
   char pad349[3];
   Int32 pad34c;                         // +0x34c
   Int32 iconTag;                        // +0x350
   bool selected;                        // +0x354
   bool ghost;                           // +0x355
   bool blinking;                        // +0x356
   bool blinkOn;                         // +0x357
   float blinkTime;                      // +0x358

   GuiTabCtrl();                         // 0x4f2f58
   virtual ~GuiTabCtrl();                // slot 7 (0x4cc944, another file)
   void setTabState(bool state);         // 0x4f2ff0 (GUESS name 0.2; the name is used by waitRoomDelegate_p.h)
   void setSubText(const char *txt = NULL);   // 0x4f3014 (GUESS 0.4)
   virtual bool pointInControl(Point2I &pt);  // slot 35, 0x4f308c
   void setStyle(Int32 s);               // 0x4f320c (GUESS 0.4)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 66, 0x4f32ac (Responder thunk 0x4f452c)
   virtual void onPreRender();           // slot 43, 0x4f32c0
   virtual void onAction();              // slot 52, 0x4f3334
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4f3368
   void loadTabBitmaps(Int32 tag);       // 0x4f3a20 (GUESS 0.4)
   void loadIconBitmaps(Int32 tag);      // 0x4f3b48 (GUESS 0.4)
   virtual bool onAdd();                 // slot 13, 0x4f3c30
   DECLARE_PERSISTENT(GuiTabCtrl);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4f3c6c
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4f3d8c
   void inspectRead(Inspect *insp);      // slot 11, 0x4f3e7c
   void inspectWrite(Inspect *insp);     // slot 12, 0x4f3f78
};

class GuiTabList : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   GuiTabList();                         // 0x4d2284 (another file)
   virtual ~GuiTabList();                // another file
   virtual Control *findHitControl(const Point2I &pt);   // slot 36, 0x4f4038
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4f4218
   void renderTab(Control *ctrl, GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x4f437c (GUESS 0.4)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 66, 0x4f44fc
   DECLARE_PERSISTENT(GuiTabList);
};

};

#endif //_GUITABCTRL_P_H_
