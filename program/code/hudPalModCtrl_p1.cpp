// Reconstruction (partial file p1 of hudPalModCtrl.cpp, retail 1.000 0x50be2c-0x50be7c: HudPalModCtrl::onAdd). See hudPalModCtrl.cpp for the bounds and evidence.
#include "hudMeterCheckBox_p.h"

namespace SimGui
{

// 0x50be2c (slot 13): takes the id 0x27e and the palette mode saved in the HUD layout (object 0x27b)
bool HudPalModCtrl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   manager->assignId(this, 0x27e);
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   int mode = layout ? layout->layoutFlags : 0;
   if (mode >= 8)
      mode = 0;
   palMode = mode;
   return true;
}

}
