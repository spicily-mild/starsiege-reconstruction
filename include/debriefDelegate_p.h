// Reconstruction (retail 1.000), Starsiege-only: SimGui::DebriefDelegate, the delegate of the debriefing screen shown after a mission
// ($ missionObjStatus(), ALL_COMPLETED, the campaign record, the pilots' skills). Private header of recon/program/code/debriefDelegate*.cpp
// (nothing else includes it). The RTTI name is verified (retail RTTI 0x52dd34, 27220 B = 0x6a54, base SimGui::Delegate@0, vtable 0x6e660c, 33 slots,
// Responder vtable 0x6e6698 at +0x4c). Every method and member name is a GUESS (0.3-0.5, from the strings, the 1999 scripts and the Tribes
// SimGui headers); the screen's big function 0x543478 (slot 29, 14.7 KB) and the 1.8 KB 0x542738 belong to another agent of this run.
//
// Sources read (scripts/sources.py DebriefDelegate, GuiTextFormat, BulletSimpleText, TextWrap): recon/include/persistent_p.h declares this class with
// head[12] + five SaveGame::Inventory (that file is shared and unchanged; its layout agrees with the constructor 0x5424e4: Inventory ctor 0x5548cc at
// +0x64, +0x1594, +0x2ac4, +0x3ff4, +0x5524, then a byte at +0x5c and a dword at +0x60). The first 12 bytes after Delegate (0x58) are
// +0x58 Canvas *canvas (onAdd: findObject("simCanvas") - 0x150), +0x5c bool completed (stricmp(missionObjStatus(), "ALL_COMPLETED") == 0),
// +0x60 SFX_HANDLE sound (the mission's success wav played by onAdd, stopped by onRemove / preRender when done).
// The helper set 0x5430ac-0x5433d0 (five small functions) creates one gui control each (TextWrap / SimpleText / Control / TextFormat /
// BulletSimpleText), configures it and adds it to a parent: members of this class here (they read this->manager at +0x44). Borland __fastcall pushes the
// stack arguments left to right, so Ghidra's p4.. are the LAST declared parameters first: (font, text, parent, pos, ext[, vdelta]).
#ifndef _DEBRIEFDELEGATE_P_H_
#define _DEBRIEFDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextWrap.h"
#include "simGuiTextFormat.h"
#include "simTagDictionary.h"
#include "stringTable.h"
#include "soundFX.h"
#include "SaveGame.h"
#include "missionBriefInfo_p.h"
#include <string.h>
#include <stdlib.h>

int __cdecl stricmp(const char *, const char *);   // retail 0x671af8 (program/code/stdlib.asm in Tribes)

// other files' functions (retail addresses; names GUESSES 0.2-0.4)
void missionBriefFlush();                               // 0x552b34 (missionBrief_p1.cpp)
void missionBriefSetVolumes(SimManager *manager);       // 0x5528b8
void missionBriefReload();                              // 0x552bc8
extern Vector<MissionBriefObjective *> primaryObjectives;    // 0x74c11c
extern Vector<MissionBriefObjective *> secondaryObjectives;  // 0x74c12c
extern void startShellMusic();                          // 0x55ac00 (GUESS name, as optionsDelegate_p.h)
extern void leaveSaveLoad(SimManager *manager, SimGui::Canvas *canvas);  // 0x53fb3c (GUESS 0.2, as saveLoadDelegate_p.h)

// the first dword after allowSalvage (+0x4c) of the mission-brief info block is a byte flag the debriefing sets (+0x4d); missionBriefInfo_p.h
// ends the struct with a pad there (WORKAROUND, request to headers: `bool debriefed;  // +0x4d` after allowSalvage)
struct BriefInfoView { char pad[0x4c]; bool allowSalvage; bool debriefed; };

namespace SimGui
{
// the controls of other 1999 files that this screen creates. fearGuiTextFormat_p.h (GuiTextWrap / GuiTextFormat) cannot be included: its GuiTextWrap
// declares no constructor (retail 0x4ff88c is called out of line), and a second declaration of the class would clash. As guiMisBriefController_p.h:
class GuiTextWrap : public TextWrap                  // RTTI 0x4c94a8, 540 B (0x21c); its constructor 0x4ff88c is another file's
{
public:
   char pad210[0x21c - 0x210];
   GuiTextWrap();                                    // 0x4ff88c
   virtual ~GuiTextWrap();                           // declared only
};
class GuiTextFormat : public TextFormat              // RTTI 0x4c2c48, 764 B; the constructor is inline in the 1999 file (TextFormat::TextFormat, then the vptr stores)
{
public:
   virtual ~GuiTextFormat();                         // declared only
   // no pad: the Tribes TextFormat is already 0x2fc B (the retail GuiTextFormat adds nothing; the retail `new` asks for 0x2fc)
};
// RTTI 0x4be7b4 (740 B = 0x2e4), base SimpleText@0 (0x2e0): one dword more, cleared by the constructor 0x4be558 (out of line, another file). Tribes'
// simGuiBulletSimpleText.h has three members (0x2ec B): retail 1.000 differs, so the class is declared here (sources.py BulletSimpleText).
class BulletSimpleText : public SimpleText
{
public:
   Int32 bulletSize;                                 // +0x2e0 (GUESS 0.3: the first of Tribes' iBulletSize/iBulletSpacing/iBulletType; set to 0 by the constructor)
   BulletSimpleText();                               // 0x4be558
   virtual ~BulletSimpleText();                      // declared only
};

class DebriefDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58
   bool completed;                         // +0x5c
   SFX_HANDLE sound;                       // +0x60
   SaveGame::Inventory inv0;               // +0x64
   SaveGame::Inventory inv1;               // +0x1594
   SaveGame::Inventory inv2;               // +0x2ac4
   SaveGame::Inventory inv3;               // +0x3ff4
   SaveGame::Inventory inv4;               // +0x5524 (ends 0x6a54 = the RTTI size)

   DebriefDelegate();                      // 0x5424e4
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce90 (other file)
   virtual ~DebriefDelegate();             // slot 7, 0x52e294 (other file)
   virtual bool onAdd();                   // slot 13, 0x542e3c
   virtual void onRemove();                // slot 14, 0x5425b8
   virtual void preRender();               // slot 23, 0x542554
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x543478 (another agent)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x542600

   void buildScreen();                     // 0x542738 (another agent; GUESS name 0.2: fills the five panels' controls)
   void addTextWrap(long fontTag, const char *text, Control *parent, const Point2I &pos, Point2I &ext);                  // 0x5430ac
   void addSimpleText(long fontTag, const char *text, Control *parent, const Point2I &pos, const Point2I &ext, SimpleText::AlignmentType align);   // 0x5431d4
   void addPanel(const Point2I &pos, const Point2I &ext, Control *parent);                                              // 0x543288
   void addTextFormat(long fontTag, const char *text, Control *parent, const Point2I &pos, Point2I &ext);                // 0x5432f4
   void addBulletText(long fontTag, const char *text, Control *parent, const Point2I &pos, const Point2I &ext);          // 0x5433d0
};
};

#endif
