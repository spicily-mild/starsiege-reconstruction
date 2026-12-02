// Reconstruction (retail 1.000), Starsiege-only: SimGui::SplashDelegate, the FIRST part of the splash file: retail 0x537ea8-0x5380ac
// (loadDefaultPrefs, onMessage, proceed, restoreSoundSystem). The rest of the file is simGui.cpp (0x5380ac-0x538444, swapped).
// Bounds (evidence): joinDelegate.cpp ends at 0x537ea8 with the Responder thunk 0x537ea0; 0x537ea8 is the first function of the splash file;
// the data 0x6e3a7c-0x6e3b76 (the function-local statics of restoreSoundSystem, the header literals ".sae" ".dtb" ".dtf", the literals of
// these four functions) ends where simGui.cpp's data starts (0x6e3b76). Names other than the RTTI class are GUESSES (see splashDelegate_p.h).
// 0x460cc4 is the CPU-speed timing loop (esCSDelegate.cpp's measureCpuSpeed, GUESS 0.2): here (speed, flag, hz, ticks-out).
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "volstrm.h"
#include <string.h>
#include "splashDelegate_p.h"

extern void flushSearchPath(const char *path);   // 0x460e10 (csDelegate_p2.cpp)
extern void measureCpuSpeed(float *speed, int flag, int *hz, bool *compat);   // 0x460cc4 (GUESS 0.2)

namespace SimGui
{

// 0x537ea8: runs the CPU-speed measure unless defaultPrefs.cs exists; then execs the matching IRCDefaults/prefs script (GUESS)
bool SplashDelegate::loadDefaultPrefs(float *speed, int flag, int *hz, bool *compat)
{
   FileRStream file;
   if (file.open("defaultPrefs.cs"))
      return false;
   measureCpuSpeed(speed, flag, hz, compat);
   if (hz)
   {
      Console->evaluatef("exec(\"IRCDefaults.cs\");");
      Console->evaluatef("exec(prefs%i);", *hz);
      Console->evaluate("saveDefaultPrefs();", false);
      flushSearchPath(0);
   }
   return true;
}

// 0x537f68 (slot 32, the Responder::onMessage override)
DWORD SplashDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x186ad:
      Console->setIntVariable("$Gui::MainMenuTab", 0x22ab1);
      if (canvas->getTopDialog())
         return 1;
      proceed();
      return 1;
   }
   return Parent::onMessage(sender, msg);
}

// 0x537fb4: leave the splash screen for the main menu
void SplashDelegate::proceed()
{
   restoreSoundSystem();
   Console->setBoolVariable("$Gui::RecorderMain", true);
   canvas->onMessage(0, 0x186b7);
}

// 0x537fe4: reopen the sound manager with the sound system saved in $pref::SoundSystem
void SplashDelegate::restoreSoundSystem()
{
   static int nameTags[4] = { 0x1fd8d, 0x1fd8e, 0x1fd8f, 0x1fd90 };
   static const char *prefs[4] = { "$pref::useDSound", "$pref::useDSound3D", "$pref::useAureal3D", "$pref::useLive3D" };
   const char *system = Console->getVariable("$pref::SoundSystem");
   if (system && *system)
   {
      Sfx::Manager *sound = (Sfx::Manager *) lookupObject(manager, 0x15);
      if (sound)
      {
         sound->close();
         int i;
         for (i = 0; i < 4; i++)
            Console->setBoolVariable(prefs[i], false);
         for (i = 0; i < 4; i++)
         {
            if (!stricmp(system, SimTagDictionary::getString(manager, nameTags[i])))
            {
               Console->setBoolVariable(prefs[i], true);
               sound->open();
               break;
            }
         }
      }
   }
}

};
