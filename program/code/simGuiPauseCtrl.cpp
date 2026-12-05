// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPauseCtrl, retail 0x506e34-0x506f34 (onWake, onRemove, onPreRender).
// Bounds (run pausectrl, 2026-12-05): the file starts at 0x506e34 (the helper set of the previous unit ends at 0x506e34, helperSet_506d40.cpp) and
// ends with the helper set at 0x506f38 (helperSet_506f38.cpp, "the unit SimGui::GuiPauseCtrl"); the 4 zero bytes 0x506f34 are the float 0 that
// onPreRender compares with (fcomp dword ptr [0x506f34], seen in retail code). The class has no constructor of its own (inline in create()).
// Names: all GUESSES; onRemove is in function_names_recon.csv, onWake / onPreRender are the Control slots 44 / 43 (Tribes simGuiCtrl.h).
// Globals: 0x74d85c gSaveGame.flag16f0 (SaveGame.h), 0x6b4810 stepLimit, a double (netStats_p.h), 0x75796c GWMain::foreground (cdAudio.cpp).
#include "guiPauseCtrl_p.h"
#include "SaveGame.h"
#include "simGuiCanvas.h"
#include "actionCoordinator.h"
#include "simGame.h"
#include "console.h"
#include "gwMain.h"

extern double stepLimit;   // 0x6b4810 (netStats_p.h name; the swapped netStats_p3 defines it: one name per address)

namespace SimGui
{

// 0x506e34
void GuiPauseCtrl::onWake()
{
   bool on = gSaveGame.flag16f0;
   if (on)
   {
      ActionCoordinator::find(manager)->fade.mode = 0;
      paused = 0;
   }
}

// 0x506e58
void GuiPauseCtrl::onRemove()
{
   Control::onRemove();
   if (gSaveGame.flag16f0)
   {
      root->captureAllInputs(false);
      if (Console->getBoolVariable("$Gui::DoNotLosePause", false))
      {
         Console->setBoolVariable("$Gui::DoNotLosePause", false);
         return;
      }
      stepLimit = 0.1;
   }
}

// 0x506eb8
void GuiPauseCtrl::onPreRender()
{
   if (gSaveGame.flag16f0)
   {
      if (paused == 0)
      {
         paused = 1;
         root->captureAllInputs(true);
         stepLimit = 0;
      }
      if (root->isActive()
 && GWMain::foreground)
      {
         if (stepLimit == 0.0f)
            SimGame::get()->getInputManager()->capture();
      }
   }
}

}
