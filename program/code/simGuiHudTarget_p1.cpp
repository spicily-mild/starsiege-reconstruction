// Reconstruction (partial file p1 of the HudMtrTarget file, retail 1.000 0x5234fc-0x523520: onAdd). Cut from simGuiHudTarget.cpp (the whole-file draft with the evidence; its constructor waits for the vtable, see the tgt1 report).
// Names are GUESSES, see include/simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include <math.h>
#include <m_trig.h>   // m_atan(x, y) = atan2(y, x) (vehicle_p1e.cpp tmatHeading 0x4793e0 is the same helper)
#include "simGuiHud.h"
#include "simGuiHudAimRet.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x5234fc (slot 13)
bool HudMtrTarget::onAdd()
{
   if (!HudMtrDamage::onAdd())
      return false;
   tgtName30c = dmgName;
   return true;
}

};
