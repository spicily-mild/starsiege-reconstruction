// Reconstruction (partial file p5b of the HUD manager file B, Starsiege-only; retail 1.000 0x509dfc-0x509f6c: onRender). Names are GUESSES (see hudManager_p.h).
// See hudManager.cpp for the file bounds and the evidence. SAME-SHAPE 2026-11-30 (125th) with the Sfx::Manager::Play inline (soundFX.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "simGuiCanvas.h"
#include "hudManager_p.h"
#include "vehicle_p.h"           // Vehicle (+0x514 computerOn, sub_46f0ac); was a stub in hudManager_p.h (W-046)
#include "simTagDictionary.h"
#include "simGame.h"

namespace SimGui
{

// 0x509dfc (slot 30): follows the vehicle's computer-on flag (at most every 2 seconds) and tells the meters and the player
void HudManager::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (player && player->computerOn != computerOn && (!computerOn || computerTime + 2.0f <= manager->getCurrentTime()))
   {
      computerOn = player->computerOn;
      if (computerOn)
      {
         computerTime = manager->getCurrentTime();
         player->sub_46f0ac();
      }
      for (int i = 0; i < meters.size(); i++)
      {
         HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[meters[i]].tag));
         if (m && m->mtrFlag1ea)
            hudMeterShow(m, computerOn);
      }
      if (!Console->getBoolVariable("$muteComputer"))
      {
         Sfx::Manager::Play(manager, computerOn ? 0x706df : 0x706e0);   // the soundFX.h inline (was: findObject(0x15), hudPlaySound
                                                                        // stand-in, int sound + sound++: 97.4%); SAME-SHAPE 2026-11-30
      }
      else
         Console->setBoolVariable("$mutComputer", true);
   }
   Parent::onRender(sfc, offset, updateRect);
}

}   // namespace SimGui
