// Reconstruction (partial file p1 of the HUD chat window, HudMtrChatRecieve; run intdmg 2026-11-26). Retail 1.000 0x524c48-0x524d04 (onPreRender).
// File name until 2026-11-30: simGuiHudIntDamage_p1.cpp (after the run that cut it). Renamed: the name hid that this part holds
// HudChat's onPreRender and the file's data block 0x6ded90, and a swap of addLine ran into it (lookup by address: swap_preflight.py --at).
// Cut from recon/program/code/simGuiHudIntDamage.cpp (the work draft with the evidence and the not-yet-exact functions).
// Names are GUESSES, see simGuiHud.h / simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>
#include <stdio.h>
#include "simEv.h"
#include "PlayerManager.h"
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

static float lastScrollTime = 0;                      // 0x6ded90 (initialised: it sits in retail _DATA, first item of the file)

// 0x524c48 (slot 43): scrolls the line list up as time passes
void HudMtrChatRecieve::onPreRender()
{
   if (scrollOffset != 0 && listCtrl != 0 && frameCtrl != 0)
   {
      float dt = manager->getCurrentTime() - lastScrollTime;
      int n = (int) (dt * (1.0L / 0.017f));
      if (n)
         lastScrollTime = manager->getCurrentTime();
      for (; scrollOffset && n && listCtrl->extent.y > frameCtrl->extent.y; n--)
      {
         listCtrl->position.y--;
         scrollOffset--;
      }
   }
   else
      lastScrollTime = manager->getCurrentTime();
}

};
