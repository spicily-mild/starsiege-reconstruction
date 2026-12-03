// Reconstruction (retail 1.000), Starsiege-only: part x1 of simGuiHudButton.cpp (file name a GUESS, see simGuiHudButton_p1.cpp): the click-sound
// onMouseEnter 0x50a57c of HudButton (a SimpleText derivative; layout evidence: manager +0x44, active +0x1b4, Responder base at +0x6c, like
// GuiSlider::onMouseEnter 0x4dde30). Names are GUESSES (0.4). HudButton is written as a minimal non-virtual view over ActiveCtrl so this part emits no vtable
// (the constructor 0x50a548 emits it, C30).
#include "simGuiActiveCtrl.h"
#include "soundFX.h"

namespace SimGui
{
struct HudButton : public ActiveCtrl
{
   void onMouseEnter(const Event &event);   // 0x50a57c (virtual slot 66 in retail)
};

// 0x50a57c
void HudButton::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}
}
