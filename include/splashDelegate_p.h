// Private header of splashDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it): SimGui::SplashDelegate,
// the delegate of the start-up splash screen. Same layout as the class in simGui_p.h (92 B = 0x5c, base SimGui::Delegate, one member at +0x58),
// plus the helper 0x537fe4 (GUESS name restoreSoundSystem, 0.3). Names other than the RTTI class are GUESSES.
#ifndef _SPLASHDELEGATE_P_H_
#define _SPLASHDELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simTagDictionary.h"
#include "soundFX.h"
#include <windows.h>

namespace Sfx
{
class Manager;
}
inline SimObject *lookupObject(SimManager *mgr, int id)   // as in optionsDelegate_p.h: findObject by id
{
   return mgr->findObject(id);
}

namespace SimGui
{
class SplashDelegate : public Delegate
{
private:
   typedef Delegate Parent;
public:
   Canvas *canvas;   // +0x58
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (out of line elsewhere)
   virtual bool onAdd();                                  // slot 13, 0x5383d8
   virtual void onNewContentControl(Control *oldGui, Control *newGui);   // slot 29, 0x5380cc
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 32, 0x537f68
   virtual void onKeyDown(const Event &event);            // slot 33, 0x5380ac
   bool loadDefaultPrefs(float *speed, int flag, int *hz, bool *compat);   // 0x537ea8 (GUESS 0.3)
   void proceed();                                        // 0x537fb4 (GUESS 0.2)
   void restoreSoundSystem();                             // 0x537fe4 (GUESS 0.3)
};
}
#endif
