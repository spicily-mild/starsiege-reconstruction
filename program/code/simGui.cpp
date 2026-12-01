// Reconstruction (retail 1.000), Starsiege-only: SimGui::SplashDelegate (the delegate of the start-up splash screen), the functions 0x5380ac-0x538444:
// onKeyDown 0x5380ac (slot 33), onNewContentControl 0x5380cc (slot 29), onAdd 0x5383d8 (slot 13). Layout: recon/include/simGui_p.h.
// Bounds (evidence): the splash file starts at 0x537ea8 (joinDelegate.cpp: the JoinDelegate file ends there with its Responder thunk 0x537ea0);
// 0x537ea8 (default-prefs reader) and 0x537f68 / 0x537fb4 (slot 32 and the helper that sets $Gui::RecorderMain) are earlier functions of the
// same file (not in this part). 0x538444 is the OptionsDelegate constructor (first vtable user of the next file, optionsDelegate.cpp), so this part
// ends there. Data: the literals 0x6e3b76-0x6e3d0c ("$Gui::DefaultPrefsInit" ... "tempAddrBook.cs"), dword-aligned at the end (next file's data starts
// 0x6e3d10). The float constants 0.0f / 1.0f (0x5383d0 / 0x5383d4) trail the code of onNewContentControl.
// File name simGui.cpp is the lead's (the class run label); GUESS names: loadDefaultPrefs, proceed.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "simGui_p.h"

namespace SimGui
{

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
      if (loadDefaultPrefs(&speed, false, &hz, &compat))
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
