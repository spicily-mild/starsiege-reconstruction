// Reconstruction (partial file p3 of the HUD manager file B, Starsiege-only; retail 1.000 0x50926c-0x5093fc: findHitControl, hudSetMode, hudSub5093b8). Names are GUESSES (see hudManager_p.h).
// See hudManager.cpp for the file bounds and the evidence.
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "simGuiCanvas.h"
#include "hudManager_p.h"
#include "simGame.h"

namespace SimGui
{

// 0x50926c (slot 36): the control under a point; the hit-test of a HUD meter whose flag +0x1c8 is clear is skipped
Control *HudManager::findHitControl(const Point2I &pt)
{
   Point2I ptemp = pt;
   iterator i;
   for (i = end();;)
   {
      if (i == begin())
         break;
      i--;
      Control *ctrl = dynamic_cast<Control *>(*i);
      if (ctrl->flags.test(Visible) && ctrl->pointInControl(ptemp))
      {
         HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(ctrl);
         if (m && !m->hudFlag1c8)
            continue;
         ptemp.x -= ctrl->position.x;
         ptemp.y -= ctrl->position.y;
         return ctrl->findHitControl(ptemp);
      }
   }
   return this;
}

// 0x509350 (GUESS name 0.3): remembers the two flags (hudChatShowAlways: the 16:10 letterbox layout) and lays the HUD out again
void hudSetMode(bool a, bool b)
{
   hudChatShowAlways = a;
   hudChatShowOverride = b;
   SimManager *manager = SimGame::get()->getManager(SimGame::CLIENT);
   HudManager *hud = dynamic_cast<HudManager *>(manager->findObject(0x28b));
   if (hud)
      hud->resize(hud->position, hud->extent);
}

// 0x5093b8 (GUESS name 0.2): looks the HUD manager up and returns it (the orbit camera calls setStatusVisible on the result; was void until W-049)
HudManager *hudSub5093b8()
{
   SimManager *manager = SimGame::get()->getManager(SimGame::CLIENT);
   return dynamic_cast<HudManager *>(manager->findObject(0x28b));
}

};
