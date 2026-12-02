// Private header of introDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it): SimGui::IntroDelegate, the
// delegate of the intro movie screen. All names other than the RTTI class are GUESSES (0.2-0.3).
// Sources (scripts/sources.py IntroDelegate, 2026-12-02): guiCanvas_p.h declares the class partly (members +0x58 Canvas*, +0x5c bool, onAdd,
// onNewContentControl) for guiCanvas.cpp, persistent_p.h declares it for the inline create(); neither has the other virtuals. Same layout here,
// repeated because those headers cannot be included beside each other (HEADER REQUEST: none needed for the layout; guiCanvas_p.h could include this).
// Layout: RTTI 96 B = Delegate (0x58) + Canvas *canvas @+0x58 + bool tabPending @+0x5c (+3 pad). Slots: 5 getClass (persistent.cpp), 13 onAdd
// 0x54091c, 23 preRender 0x5408fc, 29 onNewContentControl 0x540958, 32 onMessage 0x540824, 33 onKeyDown 0x5408dc (Responder thunks emitted
// with the vtable elsewhere: the inline constructor in persistent.cpp's create()).
#ifndef _INTRODELEGATE_P_H_
#define _INTRODELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "smackerCtrl.h"
#include <windows.h>

namespace SimGui
{
class IntroDelegate : public Delegate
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
   void skipIntro();                                      // 0x54085c (GUESS 0.2)
   void playMovie();                                      // 0x540874 (GUESS 0.2)
};
}
#endif
