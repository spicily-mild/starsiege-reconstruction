// Reconstruction (retail 1.000), Starsiege-only: SimGui::SaveLoadDelegate, the delegate of the save/load game screen ("savedGames\*" file
// list, a name edit for saving, an info panel with the pilot head bitmap/name/campaign/last inventory entry). Private header of
// recon/program/code/saveLoadDelegate*.cpp (nothing else includes it). Every method and member name is a GUESS (confidence 0.3-0.5, from
// the strings, the 1999 scripts' $Gui::LoadGame / $Gui::SaveLoadConfirmDelete / $Gui::SaveLoadDelayedSave and the tags); the RTTI
// name SimGui::SaveLoadDelegate is verified (retail RTTI 148 B = 0x94, base SimGui::Delegate@0, vtable 0x6e6428, 33 slots).
//
// File bounds (decided 2026-11-27): code 0x541950-0x5424e4 (the constructor to the thunk of slot 32 and the helper set after it; the next
// constructor, DebriefDelegate 0x5424e4, starts the next file), data: the literals 0x6e62c7-0x6e6428, the vtable 0x6e6428 (+Responder
// vtable 0x6e64b4); the previous file (OmniwebDelegate, ctor 0x54155c, vtable 0x6e61e8) has no literals and ends at 0x541950.
//
// Layout (constructor 0x541950, the member accesses of 0x541988-0x5423b4): +0x00 SimObject, +0x4c Responder (Delegate = 0x58 B),
// +0x58 Canvas *canvas (onAdd: findObject("simCanvas") - 0x150), +0x5c int page (0 = save, 1 = load), +0x60 char name[0x34] (the name
// typed into the edit control, filled by getText; RTTI size 0x94 - 0x60).
// Vtable (class_vtable): 13 onAdd 0x541a64, 23 preRender 0x5423b4, 28 onDialogPop 0x542330, 29 onNewContentControl 0x541988, 32 onMessage
// 0x54228c; slots 5 (getClass) and 7 (destructor) are out of line in the delegates' Persistent block (another file). The constructor
// emits the vtable, the Responder vtable and the thunk of slot 32.
#ifndef _SAVELOADDELEGATE_P_H_
#define _SAVELOADDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "simGuiBitmapCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextEdit.h"
#include "simTagDictionary.h"
#include "stringTable.h"
#include "SaveGame.h"
#include "guiButton_p.h"              // SimGui::GuiButton (RTTI 0x4c834c, 1052 B), used as it is (was an empty stand-in in saveLoadDelegate.cpp and _p3.cpp, 2026-11-28)
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

namespace SimGui { class GuiTextList; class GuiTextEdit; };

// the controls the screen casts to (RTTI names of retail; the classes' own code lives in other files; as in inputConfigDelegate_p.h)
namespace SimGui
{
class GuiTextList : public SimpleText              // RTTI 0x4c56fc, 768 B
{
public:
   void clear();                           // 0x4e3260
   int getNumEntries();                    // 0x4e3504
   void addEntry(const char *text);        // 0x4e36b0
   void setSelected(int index);            // 0x4e3838
   const char *getSelectedText();          // 0x4e388c
};
class GuiTextEdit : public TextEdit { };               // RTTI 0x4bdd44, 1116 B
};

// other files' functions (retail addresses; names GUESSES 0.2-0.4)
extern bool validateSaveName(const char *name, SimGui::Canvas *canvas);   // 0x4bf3a0
namespace SimGui { void playIntroCinematic(SimManager *manager, Canvas *canvas); }   // 0x53fb3c (spMainDelegate_p2.cpp, swapped 2026-11-30: plays the pre-debrief cinematic; was leaveSaveLoad  // 0x53fb3c (GUESS 0.2: closes the screen the player came from))

namespace SimGui
{
class SaveLoadDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58
   int page;                               // +0x5c
   char name[0x34];                        // +0x60

   SaveLoadDelegate();                     // 0x541950
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce80 (other file)
   virtual ~SaveLoadDelegate();            // slot 7, 0x52e364 (other file)
   virtual bool onAdd();                   // slot 13, 0x541a64
   virtual void preRender();               // slot 23, 0x5423b4
   virtual Int32 onDialogPop(Control *dialogGui, Int32 message);   // slot 28, 0x542330
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x541988
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x54228c

   void setPage(int p);                    // 0x541aa0
   void refreshFileList();                 // 0x541b90
   const char *getFileName();              // 0x541c34
   void showInfo(SaveGame *game);          // 0x541cd4
   void doSave();                          // 0x541e64
   void selectionChanged();                // 0x541eb8
   void onSave();                          // 0x5420bc
   void onLoad();                          // 0x542174
   void onDelete();                        // 0x5421e4
   void leave(bool toMain);                // 0x542238
   void onCancel();                        // 0x542260
};
};

#endif
