// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/simGuiCombo*.cpp (SimGui::GuiComboTextList,
// SimGui::GuiComboPopUp and SimGui::GuiComboBox, the Starsiege drop-down list; retail 0x4dc020-0x4dd7c3). Nothing else includes it.
// Class names are the retail RTTI names (verified). Member and function names are GUESSES (0.4) taken from the Tribes classes of the same
// job (SimGui::ComboBox / ComboPopUp, tribes/darkstar/SimGui/code/simGuiComboBox.cpp, read first: sources.py GuiComboBox, ComboPopUp);
// where retail differs (bitmap frame, Starsiege fonts and colours, no AssertFatal, no console variable) the member is a guess from its use.
//
// RTTI (verified; brief work/briefs/SimGui_GuiComboTextList.md):
//   GuiComboTextList 772 B (0x304), base GuiTextList (0x300, guiTextEdit_p.h), vtable 0x6d6a5c, Responder vtable +0x6c 0x6d6b74.
//   GuiComboPopUp    472 B (0x1d8), base Control (0x1ac), vtable 0x6d6bc4, Responder vtable 0x6d6ca4.
//   GuiComboBox      776 B (0x308), base SimpleText (0x2e0), vtable 0x6d68f4, Responder vtable 0x6d6a0c.
// Layout evidence:
//   GuiComboTextList: +0x300 a Resource handle, set to 0 by the constructor that the new-expression of GuiComboPopUp::onAdd inlines
//     (0x4dc8fc: GuiTextList ctor 0x4e349c, vtables, [+0x300] = 0) and released first by the destructor 0x4dd624 (with the same Resource<GFXFont>
//     instance 0x4d9b10 that releases SimpleText's three fonts, so Resource<GFXFont>; not used by any function of this file: GUESS name).
//   GuiComboPopUp (ctor 0x4dc22c): +0x1ac pbaTag 0x29811 (stored into the scroll control's pbaTag 0x25c by onAdd), +0x1b0 bitmapTag 0x27132
//     (loaded into +0x1d0), +0x1b4 lineColor 0xef, +0x1b8 fillColor 0xf0 (the frame colours onRender 0x4dc488 draws with), +0x1bc parentCb
//     (the ctor argument), +0x1c0 sc, +0x1c4 ac, +0x1c8/+0x1cc dim (Point2I, set by setDim), +0x1d0 Resource<GFXBitmap> frameBmp (the frame
//     corner bitmap, bit 1 of its attribute word set by onAdd), +0x1d4 dropsDown (1 = opens below the box, 0 = above; set by openPopUpCtrl).
//   GuiComboBox (ctor 0x4dca3c): SimpleText fields fontNameTag 0x251df (+0x1bc), fontNameTagHL 0x251de (+0x1c0), onSelectedCursorTag 0x224d6
//     (+0x1b0), active (+0x1b4) = 1, then +0x2e0 frameTag 0x29817, +0x2e4 activeLineColor 0xec, +0x2e8 hotLineColor 0xee,
//     +0x2ec idleLineColor 0xf2, +0x2f0 activeFillColor 0xf0, +0x2f4 idleFillColor 0xf4 (the colours onRender 0x4dcb1c picks), +0x2f8 hFontEmpty
//     (Resource<GFXFont>, tag 0x251e2, the hint text of an empty box), +0x2fc frameBma (Resource<GFXBitmapArray>, 8 bitmaps loaded from
//     frameTag by 0x4dd3dc: 0 / 1..3 left edge idle / active / focused, 4 / 5..7 the arrow button), +0x300 popUpCtrl, +0x304 popUpActive.
//     Its destructor (slot 7) is 0x4cde78, a destructor in another file's run of destructors (0x4cdb9c-0x4ce30c): declared here, not defined.
#ifndef _GUICOMBO_P_H_
#define _GUICOMBO_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include <r_clip.h>
#include "simResource.h"
#include "simTagDictionary.h"
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "simGuiScrollCtrl.h"
#include "simGuiFancyList.h"
#include "gwCanvas.h"
#include "guiTextEdit_p.h"

namespace SimGui
{

class GuiComboBox;

// 0x304 B
class GuiComboTextList : public GuiTextList
{
private:
   typedef GuiTextList Parent;

public:
   Resource<GFXFont> hFontExtra;       // +0x300 (GUESS name)

   GuiComboTextList() {}               // inlined at its only user, GuiComboPopUp::onAdd (0x4dc8fc)

   virtual bool onAdd();                                                  // slot 13, 0x4dc020
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4dc090
   virtual void vfunc_68(Entry &entry);                                   // slot 66, 0x4dc040
   void setLastEntryData(void *data);                                     // 0x4dc048 (GUESS name)
   void *getSelectedData();                                               // 0x4dc074 (GUESS name)
};

// 472 B (0x1d8)
class GuiComboPopUp : public Control
{
private:
   typedef Control Parent;

public:
   Int32 pbaTag;                       // +0x1ac
   Int32 bitmapTag;                    // +0x1b0
   Int32 lineColor;                    // +0x1b4
   Int32 fillColor;                    // +0x1b8
   GuiComboBox *parentCb;              // +0x1bc
   GuiScrollCtrl *sc;                  // +0x1c0
   GuiComboTextList *ac;               // +0x1c4
   Point2I dim;                        // +0x1c8
   Resource<GFXBitmap> frameBmp;       // +0x1d0
   Int32 dropsDown;                    // +0x1d4

   GuiComboPopUp(GuiComboBox *_parentCb);                    // 0x4dc22c
   void setDim(Int32 w, Int32 hMin, Int32 hMax);             // 0x4dc2a0
   void getDim(Point2I &p);                                  // 0x4dc3dc
   void setPos(Int32 x, Int32 y);                            // 0x4dc3f0
   virtual void onPreRender();                               // slot 43, 0x4dc410
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4dc488
   virtual bool onAdd();                                     // slot 13, 0x4dc8fc
   virtual void onRemove();                                  // slot 14, 0x4dc8b0
   virtual void onDeleteNotify(SimObject *object);           // slot 18, 0x4dc8c0
   // The three Responder overrides get new main-vtable slots in declaration order (BORLAND_QUIRKS C88). Retail's vtable 0x6d6bc4 holds
   // 0x4dd4f4, 0x4dc884, 0x4dc898 in slots 51..53 (the same in HudComboPopUp's vtable 0x6dde44, +0xd8..+0xe0 of its block 0x6dde38), and
   // HudComboPopUp's thunk block 0x513698 gives the Responder slot of each (order onMessage, onKeyDown, onMouseDown as bcc emits it): so
   // the 1999 order was onKeyDown, onMouseDown, onMessage (2026-12-01, 146th; was declared onMouseDown, onMessage, onKeyDown).
   virtual void onKeyDown(const Event &event);               // slot 51, 0x4dd4f4 (Responder)
   virtual void onMouseDown(const Event &event);             // slot 52, 0x4dc884 (Responder)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);    // slot 53, 0x4dc898 (Responder)
};

// 776 B (0x308)
class GuiComboBox : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Int32 frameTag;                     // +0x2e0
   Int32 activeLineColor;              // +0x2e4
   Int32 hotLineColor;                 // +0x2e8
   Int32 idleLineColor;                // +0x2ec
   Int32 activeFillColor;              // +0x2f0
   Int32 idleFillColor;                // +0x2f4
   Resource<GFXFont> hFontEmpty;       // +0x2f8
   Resource<GFXBitmapArray> frameBma;  // +0x2fc
   GuiComboPopUp *popUpCtrl;           // +0x300
   bool popUpActive;                   // +0x304

   GuiComboBox();                                            // 0x4dca3c
   virtual ~GuiComboBox();                                   // slot 7, 0x4cde78 (another file)

   // slot 5, 0x4c59a4 (`mov eax, offset t / ret` in the GUI persist-tag file, not SimpleText's 0x5c2750): the class has its own persist tag,
   // as Tribes' ComboBox has (simGuiComboBox.h: DECLARE_PERSISTENT(ComboBox)). 2026-12-02 (146th): without it HudComboBox's vtable named
   // SimpleText::getClass in slot 5 and the relink differed there.
   DECLARE_PERSISTENT(GuiComboBox);

   virtual bool onAdd();                                     // slot 13, 0x4dd05c
   virtual void onRemove();                                  // slot 14, 0x4dd49c
   virtual void onDeleteNotify(SimObject *object);           // slot 18, 0x4dd4bc
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4dcb1c
   virtual void onAction();                                  // slot 52, 0x4dd4ec
   virtual void setFont(Int32 tag);                          // slot 62, 0x4dd180
   virtual void setFontHL(Int32 tag);                        // slot 63, 0x4dd1ac
   virtual GuiComboPopUp *createPopUp();                     // slot 66, 0x4dd540 (GUESS name)
   virtual void onMouseEnter(const Event &event);            // slot 67, 0x4dcae4 (Responder; the click sound)

   void openPopUpCtrl();                                     // 0x4dd1d8
   void closePopUpCtrl();                                    // 0x4dd34c
   GuiComboTextList *getArrayCtrl();                         // 0x4dd3a8
   void updateFromArrayCtrl();                               // 0x4dd3b8
   void loadBitmaps(Int32 tag);                              // 0x4dd3dc (GUESS name; same shape as GuiTextEdit::loadBitmaps)
};

};

#endif
