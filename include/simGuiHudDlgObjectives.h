// Reconstruction (retail 1.000, Starsiege-only; class run `objectives1` 2026-11-30). Private header of simGuiHudDlgObjectives*.cpp:
// SimGui::HudDlgObjectives, the HUD dialog that lists the mission objectives (a title, a scroll pane, a header line and one line per
// primary / secondary objective), declared on top of the shared simGuiHud2.h (never edited here). Layout from the retail constructor 0x529684
// and onAdd 0x5297b4 / 0x52993c; every member name is a GUESS (0.2-0.3). Not in Tribes, forks or the June 1999 build (sources.py).
#ifndef _SIMGUIHUDDLGOBJECTIVES_H_
#define _SIMGUIHUDDLGOBJECTIVES_H_

#include "simGuiHud2.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "simGuiScrollCtrl.h"
#include "tVector.h"

namespace SimGui
{

// retail 1.000: GuiScrollCtrl (612 B, ctor 0x4deb00) is a Starsiege-only ScrollCtrl subclass with no members of its own (as guiChatRecieve_p.h)
class GuiScrollCtrl : public ScrollCtrl
{
   typedef ScrollCtrl Parent;
public:
   GuiScrollCtrl();                                    // 0x4deb00
};

class GuiTextWrap : public TextWrap                  // RTTI 0x4c94a8, 540 B (as guiMisBriefController_p.h); its constructor 0x4ff88c is the next file's
{
public:
   char pad210[0x21c - sizeof(TextWrap)];
   GuiTextWrap();                                    // 0x4ff88c
   virtual ~GuiTextWrap();                           // declared only
};

// One size mode of the dialog (0x24 B; two of them at 0x280, the vectors follow at 0x2c8): the scroll pane's frame and the row fonts. The constructor
// writes margin, frameTag, w, h; onAdd writes the three tags and the position. Names GUESSES (0.2). The implicit constructor is retail's empty
// 0x52a958 (a bare `ret`, given to the vector constructor 0x6b01ec by the dialog constructor).
struct HudObjSet
{
   Int32 margin;          // +0x00 (1 / 2; onAdd: the scroll pane's left and top offset)
   Int32 frameTag;        // +0x04 (0x2981d / 0x2981c: the scroll pane's bitmap array, ScrollCtrl::pbaTag)
   Int32 fontTag[3];      // +0x08 (onAdd: 0x24a4c, 0x24a52, 0x24a4a / 0x24a4d, 0x24a53, 0x24a4b: the title bar's three font tags; GUESS 0.2)
   Int32 width;           // +0x14 (100 / 0x96)
   Int32 height;          // +0x18 (0x8c / 300)
   Point2I pos;           // +0x1c (onAdd: margin, title height + margin)
};

// retail RTTI SimGui::HudDlgObjectives 764 B = 0x2fc, base HudTitleWin, vtable 0x6dfc88 (67 slots), Responder vtable 0x6dfd9c at +0x6c;
// file 0x529684-0x52ab74 (bounds: recon/program/code/simGuiHudDlgObjectives.cpp).
class HudDlgObjectives : public HudTitleWin
{
public:
   DECLARE_PERSISTENT(HudDlgObjectives);   // getClass: the TaggedClass stub 0x4c5d44 neighbourhood
   HudObjSet objSets[2];                  // 0x280
   Vector<SimpleText *> labels;           // 0x2c8 (growth 5: the header lines and the status labels; Vector instance 0x52a98c)
   Vector<GuiTextWrap *> rows;            // 0x2d8 (growth 5: the objective texts; Vector instance 0x52aa70)
   GuiScrollCtrl *scroll;                 // 0x2e8 (made by onAdd)
   ActiveCtrl *content;                   // 0x2ec (the pane the scroll control scrolls)
   Int32 primaryOpen;                     // 0x2f0 (GUESS 0.2: primary objectives whose status is not the "open" string 0x1fe30)
   Int32 secondaryOpen;                   // 0x2f4 (the same for the secondary list)
   Int32 rowCount;                        // 0x2f8 (objective lines made by fillList; onPreRender compares it with the registry)

   HudDlgObjectives();                    // 0x529684
   virtual bool onAdd();                  // slot 13, 0x5297b4
   virtual void onRemove();               // slot 14, 0x529d7c
   virtual void onPreRender();            // slot 43, 0x529dc4
   virtual void hudSlot65(int);           // 0x529eb8 (2724 B: not written yet; a stub of the next run)
   void fillList();                       // 0x52993c (GUESS 0.3)
   void rebuild();                        // 0x529ccc (GUESS 0.3: deletes the lines and fills them again)
};

};

#endif
