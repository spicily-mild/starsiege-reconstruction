// Reconstruction (retail 1.000), Starsiege-only: SimGui::SplashDelegate, the delegate of the start-up splash screen: the whole splash file,
// retail 0x537ea8-0x538444 (loadDefaultPrefs, onMessage, proceed, restoreSoundSystem, onKeyDown 0x5380ac (slot 33), onNewContentControl
// 0x5380cc (slot 29), onAdd 0x5383d8 (slot 13)). Layout: recon/include/splashDelegate_p.h. Names other than the RTTI class are GUESSES.
// History: worked as two parts, simGui.cpp (0x5380ac-0x538444, the class run label; swapped 2026-12-01) and splashDelegate.cpp
// (0x537ea8-0x5380ac, four functions exact but unproven: its data ended mid-dword at 0x6e3b76, where the other part's began); merged into
// this one file on 2026-12-02 (146th). File name splashDelegate.cpp is a GUESS (0.4), after the neighbours joinDelegate / optionsDelegate.
// Bounds (evidence): joinDelegate.cpp ends at 0x537ea8 with the Responder thunk 0x537ea0; 0x537ea8 is the first function of the splash file.
// 0x538444 is the OptionsDelegate constructor (first vtable user of the next file, optionsDelegate.cpp). Data 0x6e3a7c-0x6e3d0c: the
// function-local statics of restoreSoundSystem, the header literals ".sae" ".dtb" ".dtf", then the literals in function order
// ("defaultPrefs.cs" ... "tempAddrBook.cs"), dword-aligned at the end (the next file's data starts 0x6e3d10). The float constants 0.0f / 1.0f
// (0x5383d0 / 0x5383d4) trail the code of onNewContentControl.
// 0x460cc4 is the CPU-speed timing loop (esCSDelegate.cpp's measureCpuSpeed, GUESS 0.2): here (speed, flag, hz, ticks-out).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "volstrm.h"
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

// 0x5380ac (slot 33): the space bar leaves the splash screen
void SplashDelegate::onKeyDown(const Event &event)
{
   if (event.ascii == ' ')
      proceed();
   Responder::onKeyDown(event);
}

// 0x5380cc (slot 29): the splash screen became the content control: publish the default-prefs result, apply the saved video / sound prefs
void SplashDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (newGui && newGui->getTag() == 0x27101)
   {
      float speed;
      int hz;
      bool compat;
      if (loadDefaultPrefs(&speed, 0, &hz, &compat))
      {
         Console->setBoolVariable("$Gui::DefaultPrefsInit", true);
         Console->setIntVariable("$Gui::DefaultPrefsSpeed", (int) speed);
         Console->setIntVariable("$Gui::DefaultPrefsHz", hz);
         Console->setBoolVariable("$Gui::DefaultPrefsCompat", compat);
      }
      Console->evaluate("exec(\"DefaultPrefs.cs\");", true);
      apply3DCard(Console->getVariable("$pref::3DCardType"));
      bool fullScreen = Console->getBoolVariable("$pref::GWC::SIM_IS_FULLSCREEN", true);
      Sfx::Manager::sm_2dVolumeAtten = Console->getFloatVariable("$pref::2DAudioVolume", 1.0f);
      if (Sfx::Manager::sm_2dVolumeAtten < 0.0f)
         Sfx::Manager::sm_2dVolumeAtten = 0.0f;
      if (Sfx::Manager::sm_2dVolumeAtten > 1.0f)
         Sfx::Manager::sm_2dVolumeAtten = 1.0f;
      Sfx::Manager::sm_3dVolumeAtten = Console->getFloatVariable("$pref::3DAudioVolume", 1.0f);
      if (Sfx::Manager::sm_3dVolumeAtten < 0.0f)
         Sfx::Manager::sm_3dVolumeAtten = 0.0f;
      if (Sfx::Manager::sm_3dVolumeAtten > 1.0f)
         Sfx::Manager::sm_3dVolumeAtten = 1.0f;
      HDC dc = GetDC(((SplashCanvasView_g *) canvas)->hWnd);
      if (dc)
      {
         if (GetDeviceCaps(dc, BITSPIXEL) < 8)
         {
            MessageBox(0, SimTagDictionary::getString(0x1ff3b), "Alert", MB_ICONHAND);
            exit(1);
         }
         if (GetDeviceCaps(dc, BITSPIXEL) == 8)
            MessageBox(0, SimTagDictionary::getString(0x1fd91), "Alert", MB_ICONHAND);
      }
      const char *device = Console->getVariable("$pref::GWC::SIM_FS_DEVICE");
      if (!device || !*device)
         device = "Glide";
      Console->evaluatef("setFullscreenDevice(simCanvas, \"%s\");", device);
      device = Console->getVariable("$pref::GWC::SIM_WINDOWED_DEVICE");
      if (device && *device)
         Console->evaluatef("setWindowedDevice(simCanvas, \"%s\");", device);
      GWCanvas *simCanvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
      if (simCanvas && fullScreen)
         simCanvas->setFullScreen(true);
      newGui->setMouseCursorTag(0x224df);
      ActiveCtrl *active = dynamic_cast<ActiveCtrl *>(newGui);
      if (active)
         active->setSelectedCursorTag(0x224df);
      for (Control::iterator it = newGui->begin(); it < newGui->end(); it++)
      {
         Control *ctrl = (Control *) *it;
         ctrl->setMouseCursorTag(0x224df);
         ActiveCtrl *child = dynamic_cast<ActiveCtrl *>(ctrl);
         if (child)
            child->setSelectedCursorTag(0x224df);
      }
   }
}

// 0x5383d8 (slot 13)
bool SplashDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   Console->printf("SPLASH: %08x", ((SplashCanvasView_g *) canvas)->hWnd);
   canvas->captureAllInputs(true);
   DeleteFile("tempAddrBook.cs");
   return true;
}

};
