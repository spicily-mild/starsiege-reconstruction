// Reconstruction (partial file p9 of the HUD meter file, WORK_PACKAGES F1/S1). Retail 1.000 0x5241a8-0x524284 (HudMtrIntDamage nextLine, slot 76). Contiguous exact functions cut from
// recon/program/code/simGuiHud.cpp (the whole-file work draft, which holds the evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x5241a8
TextWrap *HudMtrIntDamage::nextLine(Control::iterator *cursor, int y)
{
   TextWrap *tw;
   if (*cursor < listCtrl->end())
   {
      tw = static_cast<TextWrap *>(**cursor);
      (*cursor)++;
   }
   else
   {
      tw = new TextWrap;
      manager->addObject(tw);
      tw->setFont(ic[hudMode].fontTag);
      tw->setLineSpacing(0);
      tw->extent.x = listCtrl->extent.x;
      tw->position.set(0, y);
      listCtrl->addObject(tw);
      listCtrl->extent.y += tw->extent.y;
      *cursor = listCtrl->end();
   }
   return tw;
}

// 0x52427c (slot 76)
void HudMtrIntDamage::hudSlot76()
{
   idsDirty = true;
}

};
