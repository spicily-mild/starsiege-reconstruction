// Reconstruction (retail 1.000), Starsiege-only: SimGui::DebriefDelegate, part 1b of debriefDelegate.cpp: retail 0x542554-0x542600: preRender (slot 23),
// onRemove (slot 14). Cut out of the whole-file draft debriefDelegate.cpp (bounds, layout, names there and in debriefDelegate_p.h); both SAME-SHAPE
// 2026-11-30 (125th) with the Sfx::Manager inlines of soundFX.h (onRemove was at its stop rule, 89.7%). The constructor 0x5424e4 stays out (C30).
#include "debriefDelegate_p.h"

namespace SimGui
{

// 0x542554 (slot 23): show the cursor; stop watching the success wav once it is done
void DebriefDelegate::preRender()
{
   if (!canvas->isCursorON())
      Console->evaluate("clientCursorOn();", true, 0, 0);
   if (sound != 0)
   {
      Sfx::Manager *sfx = Sfx::Manager::find(manager);   // the soundFX.h inline (the draft has a local findSfx GUESS)
      if (sfx != 0)
      {
         sfx->selectHandle(sound);
         if (sfx->isDone())
         {
            sound = 0;
            startShellMusic();
         }
      }
   }
}

// 0x5425b8 (slot 14)
void DebriefDelegate::onRemove()
{
   if (sound != 0)
   {
      Sfx::Manager::Stop(manager, sound);   // the soundFX.h inline (was: findObject(0x15), selectHandle, stop by hand, 89.7%)
      sound = 0;
      startShellMusic();
   }
   Parent::onRemove();
}

}   // namespace SimGui
