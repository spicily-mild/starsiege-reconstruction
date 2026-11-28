// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiEncyList, the scrolling list of encyclopedia entries (timeline text per
// entry). Private header of recon/program/code/simGuiEncyList*.cpp (nothing else includes it). Class name from the retail RTTI
// (verified); every member and function name is a GUESS (0.3), copied from the sibling GuiScanXList (guiScanXList.h), whose code this
// class repeats nearly function for function: the list is the global Vector<EncyclopediaEntry *> at 0x74c0fc (datRegistry_p.h).
//
// RTTI (verified): SimGui::GuiEncyList 460 B (0x1cc), base SimGui::ActiveCtrl (0x1bc), vtable 0x6dc130 (62 slots), Responder vtable
// 0x6dc230 at +0x6c. Layout evidence (constructor 0x507f20, loadResources 0x507f84, onRender 0x508104):
//   +0x1bc  Resource<GFXFont> font     (tag 0x251df)
//   +0x1c0  Resource<GFXBitmap> frame  (tag 0x2713a; four corner bitmaps around the selected row)
//   +0x1c4  Int32 numShown, +0x1c8 Int32 selected   (constructor zeroes all four)
#ifndef _GUIENCYLIST_P_H_
#define _GUIENCYLIST_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiActiveCtrl.h"
#include "simGuiCanvas.h"
#include "simResource.h"
#include "tVector.h"
#include "SaveGame.h"

#include "encyclopediaEntry_p.h"         // EncyclopediaEntry, encyclopedia (was a same-layout stand-in here until 2026-11-28, W-043)

extern void makeFileName(int id, char *out);  // 0x553650 (SaveGame_p1.cpp)

namespace SimGui
{

class GuiEncyList : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   Resource<GFXFont> font;             // +0x1bc
   Resource<GFXBitmap> frame;          // +0x1c0
   Int32 numShown;                     // +0x1c4
   Int32 selected;                     // +0x1c8

   GuiEncyList();                                                      // 0x507f20
   bool onAdd();                                                       // 0x507f60 (slot 13)
   void loadResources();                                               // 0x507f84
   const char *selectedText();                                         // 0x507fe4
   void onWake();                                                      // 0x50800c (slot 44)
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x508104 (slot 30)
   void drawRowBox(GFXSurface *sfc, RectI r); // 0x5083ec
   void drawSelection(GFXSurface *sfc, RectI r);                      // 0x5084b8
   void onMouseDown(const Event &event);                               // 0x5086d0 (slot 54)
   void onMouseUp(const Event &event);                                 // 0x508780 (slot 55)
   void onKeyDown(const Event &event);                                 // 0x5087b4 (slot 59)
   void scrollToSelection();                                           // 0x508844

   DECLARE_PERSISTENT(GuiEncyList);
   Persistent::Base::Error write( StreamIO &sio, int, int );           // 0x508988 (slot 1)
   Persistent::Base::Error read( StreamIO &sio, int, int );            // 0x5088d8 (slot 0)
};

};

#endif //_GUIENCYLIST_P_H_
