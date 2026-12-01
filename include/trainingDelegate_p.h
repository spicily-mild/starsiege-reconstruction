// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/trainingDelegate.cpp (nothing else includes it).
// SimGui::TrainingDelegate, the training-mission selection screen (RTTI 108 B = 0x6c, base SimGui::Delegate@0 (0x58), vtable 0x6e6d60 with 33 slots,
// Responder vtable 0x6e6dec at +0x4c). The class is declared the same way in persistent_p.h:298 (members p58 / missions, getClass and onAdd; its
// getClass / destructor are out of line in persistent.cpp). Evidence of this header (sources.py TrainingDelegate, TrainingMission; retail
// 0x54a408-0x54aa48): constructor 0x54a408 stores 0 at +0x58 and builds a Vector at +0x5c (size 0x5c, count 0x60, array +0x68 as in
// Vector<T>: the ctor 0x54a98c is Vector<TrainingMission *>::Vector(5)); +0x58 Canvas * (onAdd 0x54a4b0: findObject("simCanvas") - 0x150, as
// the other delegates). Names of members and functions are GUESSES (0.3-0.5). Tags: 0x1fbe0 the play button, 0x223bc the mission list,
// 0x223bd the mission picture. TrainingMission = the registered script class of that name (script_fields.py: +0xc name, +0x10 desc, +0x14 bmp,
// +0x18 playerVeh, +0x1c/+0x20/+0x24 squadMate1..3, +0x28/+0x2c/+0x30 squadMateVeh1..3; 0x34 B: Type7Obj of datRegistry_p.h, ctor 0x54a3bc).
#ifndef _TRAININGDELEGATE_P_H_
#define _TRAININGDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiBitmapCtrl.h"
#include "simTagDictionary.h"
#include "SaveGame.h"
#include "guiTextEdit_p.h"
#include "guiButton_p.h"
#include <string.h>
#include <windows.h>

// other files' functions (retail addresses; names as the headers that declare them elsewhere)
void missionBriefLoad();                                // 0x5529fc
void missionBriefFlush();                               // 0x552b34
extern void flushSearchPath(const char *path);          // 0x460e10 (csDelegate_p2.cpp)
int __cdecl stricmp(const char *, const char *);        // retail 0x671af8
void startShellMusic();                                 // 0x55ac00 (cdAudio_p.h)
namespace SimGui { void startSingleGame(); }            // 0x53f520 (spMainDelegate_p2.cpp)

// the data block of one training mission (script class TrainingMission, 0x34 B)
class TrainingMission
{
public:
   char head[0xc];                      // the SaveObject header {byte 0, int -1, int 0}
   StringTableEntry name;               // +0x0c
   StringTableEntry desc;               // +0x10
   StringTableEntry bmp;                // +0x14
   StringTableEntry playerVeh;          // +0x18
   StringTableEntry squadMate[3];       // +0x1c
   StringTableEntry squadMateVeh[3];    // +0x28
};

namespace SimGui
{

// RTTI 0x4be44c: only setBitmap(name) is called here (0x4be240, 136 B), as guiMisBriefController_p.h (its own header cannot be included)
class GuiBitmapCtrl : public BitmapCtrl
{
public:
   void setBitmap(const char *name);                    // 0x4be240
};

class TrainingDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                      // +0x58
   Vector<TrainingMission *> missions;  // +0x5c
   TrainingDelegate();                  // 0x54a408
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (persistent.cpp)
   virtual bool onAdd();                // slot 13, 0x54a4b0
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x54a44c
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x54a744 (Responder thunk 0x54aa40)
   void updatePlayButton();             // 0x54a4ec
   void showPicture();                  // 0x54a58c
   void startMission();                 // 0x54a628
   void fillList();                     // 0x54a7bc
   // no declared destructor (slot 7 is the implicit one, persistent.cpp)
};

};

#endif
