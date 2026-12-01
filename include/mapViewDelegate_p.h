// Reconstruction (retail 1.000), Starsiege-only: SimGui::MapViewDelegate, the delegate of the full-screen map view (the HUD map with the
// zoom / centre / back buttons; scripts set $Client::InMapView). Private header of recon/program/code/mapViewDelegate*.cpp (nothing else
// includes it). Member and function names are GUESSES (0.3-0.4); the RTTI name SimGui::MapViewDelegate is verified (retail RTTI 108 B =
// 0x6c, base SimGui::Delegate@0, vtable 0x6e680c, 35 slots; type descriptor 0x4bb864).
//
// Layout evidence (retail 1.000; constructor 0x5471dc, the member accesses of 0x547228-0x547b4b):
//   +0x00 SimObject, +0x4c Responder (Delegate = 0x58 B), +0x58 Canvas *canvas (onAdd 0x547324: findObject("simCanvas") - 0x150),
//   +0x5c int large (hudCanvasLarge 0x508aa0 of the layout function: 0 = small canvas, low-res buttons), +0x60 Point2I lastSize (the
//   content control's extent at the last layout, compared in preRender 0x5472d8), +0x68 GuiSPHelpCtrl *help (new in onAdd; the
//   constructor clears +0x58..+0x68 in order).
// Vtable: slots 5 (getClass 0x52cea0) and 7 (destructor 0x4bbb80) are out of line elsewhere: only declared. Slot 33 is Responder::onKeyRepeat
// (0x547428: forwards to slot 34 unless Escape), slot 34 Responder::onKeyDown. The constructor emits the vtable 0x6e680c, the Responder
// vtable 0x6e68a0 and the three thunks 0x547b4c (onMessage), 0x547b54 (onKeyDown), 0x547b5c (onKeyRepeat).
#ifndef _MAPVIEWDELEGATE_P_H_
#define _MAPVIEWDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiScrollCtrl.h"
#include "simGuiBitmapCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "simGuiTextFormat.h"
#include "SimGuiHelpCtrl.h"
#include "guiButton_p.h"
#include "actionCoordinator.h"
#include "simResource.h"
#include <string.h>

// the HUD functions this file calls (retail addresses; names GUESSES)
extern int hudCanvasLarge(SimManager *manager);   // 0x508aa0 (hudBase_p.h / hudManager_p.h)

namespace SimGui
{

// stand-ins for classes of other files (retail RTTI names; only the members called here)
class GuiScrollCtrl : public ScrollCtrl
{
public:
   // ScrollCtrl::scrollByRegion is protected in the Tribes header (HEADER REQUEST: public in retail, the delegate calls it); inline forwarder meanwhile
   void scrollByRegion(Region r) { ScrollCtrl::scrollByRegion(r); }
};     // RTTI 612 B, ctor 0x4deb00 (guiChatRecieve_p.h declares the same)
class GuiSPHelpCtrl : public HelpCtrl            // 0x1cc B (spMainDelegate_p.h declares the same stand-in)
{
public:
   char padsp[0x1cc - sizeof(HelpCtrl)];
   GuiSPHelpCtrl();                              // 0x4e250c
   void setRect(Control *ctrl);                  // 0x4e2664 (GUESS 0.2)
};
// the map control (tag 0x23493; hudBase_p.h has the full class); only the three calls made here
class HudMapView : public Control
{
public:
   void zoom(bool in);                           // 0x50e154 (GUESS 0.3: zoom level 0..7 +-1, sets the dirty flag and recomputes the centre)
   void clearSelection();                        // 0x50e410
   void resetView();                             // 0x512078
};
// the palette-mode object (0x27c B, constructor 0x50bdd0; playDelegate_p1.cpp has the same view, GUESS 0.2)
class HudPalModCtrl : public SimObject
{
public:
   char pad[0x278 - sizeof(SimObject)];
   int palMode;                                  // +0x278
   HudPalModCtrl();                              // 0x50bdd0
   void setPalMode(int mode);                    // 0x50be7c
};

class MapViewDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                 // +0x58
   int large;                      // +0x5c
   Point2I lastSize;               // +0x60 (a Point2I: retail's constructor initialises the pair through one pointer, 0x547217)
   GuiSPHelpCtrl *help;            // +0x68

   MapViewDelegate();                                           // 0x5471dc
   virtual Persistent::AbstractTaggedClass *getClass();         // slot 5, 0x52cea0 (other file)
   virtual ~MapViewDelegate();                                  // slot 7 (other file)
   virtual bool onAdd();                                        // slot 13, 0x547324
   virtual void preRender();                                    // slot 23, 0x5472d8
   virtual void onLoseDelegation();                             // slot 24, 0x5473a4
   virtual void onGainDelegation();                             // slot 25, 0x547390
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x5473b4
   virtual DWORD onMessage(SimObject *sender, DWORD msg);       // slot 32, 0x547228
   virtual void onKeyRepeat(const Event &event);                // slot 33, 0x547428
   virtual void onKeyDown(const Event &event);                  // slot 34, 0x547438

   void layout();                                               // 0x547698 (GUESS 0.4)
};

}

#endif
