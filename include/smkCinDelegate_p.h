// Private header of smkCinDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it): SimGui::SmkCinDelegate, the
// delegate of the cinematic screen (plays a Smacker movie in a SmackerCtrl). Same layout as IntroDelegate (introDelegate_p.h; persistent_p.h
// declares it with p58/flag for the inline create() 0x52ec7c): Canvas *canvas @+0x58, bool tabPending @+0x5c. Slots: 5 getClass, 13 onAdd
// 0x547080, 23 preRender 0x547060, 29 onNewContentControl 0x5470bc, 32 onMessage 0x546f20, 33 onKeyDown 0x547040. Names GUESSES 0.2-0.3.
#ifndef _SMKCINDELEGATE_P_H_
#define _SMKCINDELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "smackerCtrl.h"
#include "SaveGame.h"
#include <windows.h>

namespace SimGui
{
class SmkCinDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Canvas *canvas;        // +0x58
   bool tabPending;       // +0x5c
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (persistent.cpp)
   virtual bool onAdd();                                  // slot 13
   virtual void preRender();                              // slot 23
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32
   virtual void onKeyDown(const Event &event);            // slot 33
   void skipCinematic();                                  // 0x546f58 (GUESS 0.2)
   void playMovie();                                      // 0x546fd0 (GUESS 0.2)
};
}
#endif
