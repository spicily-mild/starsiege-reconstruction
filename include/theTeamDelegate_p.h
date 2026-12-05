// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/theTeamDelegate.cpp (nothing else includes it).
// SimGui::TheTeamDelegate, a screen that cycles through the "teamPic*.bmp" pictures of the volumes (RTTI 112 B = 0x70, base SimGui::Delegate@0 (0x58),
// vtable 0x6e1f10, Responder vtable at +0x4c). persistent_p.h:328 declares it with p58 / Vector list / pad6c: the same layout, named here (GUESSES 0.3).
// Evidence (retail 0x54aa48-0x54abe4): +0x58 Canvas * (onAdd: findObject("simCanvas") - 0x150, as TrainingDelegate); +0x5c Vector<StringTableEntry>
// (size 0x5c, count 0x60, array 0x68: the push_back inlined in slot 29 calls setSize 0x42341c); +0x6c int current picture index.
// Tags 0x1ff1f / 0x1ff20 = next / previous picture buttons, 0x223c6 = the picture control.
#ifndef _THETEAMDELEGATE_P_H_
#define _THETEAMDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiBitmapCtrl.h"
#include "simResource.h"
#include "resManager.h"
#include "volstrm.h"
#include "stringTable.h"
#include <windows.h>

#ifndef RESHOLDER_DECLARED
#define RESHOLDER_DECLARED
struct ResHolder { char pad[0x60]; ResourceManager *rm; };   // what the manager returns for id 2: the resource manager at +0x60 (as SaveGame.h, GUESS)
#endif

inline ResourceManager *getResourceManager(SimManager *m)   // inline helper of the 1999 source (GUESS, as guiCellList_p.h's; retail copies the manager pointer)
{
   ResHolder *holder = (ResHolder *) m->findObject(2);
   return holder ? holder->rm : 0;
}

namespace SimGui
{

// RTTI 0x4be44c: only setBitmap(name) is called here (0x4be240), as trainingDelegate_p.h
class GuiBitmapCtrl : public BitmapCtrl
{
public:
   void setBitmap(const char *name);                    // 0x4be240
};

class TheTeamDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                      // +0x58
   Vector<const char *> pics;           // +0x5c
   int current;                         // +0x6c
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (persistent.cpp)
   virtual bool onAdd();                // slot 13, 0x54aaa4
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x54aae4
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x54aa48
   void showPicture();                  // 0x54ab8c
};

};

#endif
