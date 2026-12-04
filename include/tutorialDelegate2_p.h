// Private header of tutorialDelegate_x1.cpp (reconstruction, retail 1.000, Starsiege-only): SimGui::TutorialDelegate. Names GUESSES (0.2-0.3).
// Sources (scripts/sources.py TutorialDelegate): persistent_p.h has `char body[8]` at +0x58; no Tribes/fork relative. Layout from retail: Delegate
// (0x58) + Canvas *canvas @+0x58 (onAdd, as LoadingDelegate) + int step @+0x5c (0x54ac68 stores it; 0..5 smacker clips, -1 = none).
#ifndef _TUTORIALDELEGATE2_P_H_
#define _TUTORIALDELEGATE2_P_H_
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "smackerCtrl.h"

#include "guiButton_p.h"
#include <windows.h>
extern void stopShellMusic();   // 0x55ac80 (cdAudio_p.h; not included: clashes with guiButton_p.h)
namespace SimGui
{
class TutorialDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Canvas *canvas;   // +0x58
   int step;         // +0x5c
   virtual Persistent::AbstractTaggedClass *getClass();
   virtual bool onAdd();                                  // slot 13
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32
   void showStep(int n);                                  // 0x54ac68 (GUESS 0.3)
};
}
#endif
