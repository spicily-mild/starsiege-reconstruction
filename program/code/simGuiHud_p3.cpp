// Reconstruction (partial file p3 of the HUD meter file, WORK_PACKAGES F1/S1). Retail 1.000 0x522b1c-0x522b68 (HudMtrDamage slots 76, 43, 82). Contiguous exact functions cut from
// recon/program/code/simGuiHud.cpp (the whole-file work draft, which holds the evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x522b1c (slot 76)
void HudMtrDamage::hudSlot76()
{
   dmgPending = true;
}

// 0x522b24 (slot 43)
void HudMtrDamage::onPreRender()
{
   if (dmgPending)
   {
      renderShape(target, true);
      dmgPending = false;
   }
}

// 0x522b48 (slot 82)
void HudMtrDamage::hudSlot82()
{
   HudVehicle *v = target;
   bool flag = v->damageChanged;
   v->damageChanged = false;
   if (flag)
      dmgDirty = true;
}

};
