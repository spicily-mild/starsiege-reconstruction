// Reconstruction (retail 1.000, Starsiege-only; partial file of the HudMtrIntDamage file 0x523a30-0x5246b8, mtrctrl run 2026-12-01).
// Bounds: free stretch 0x523a30-0x523cec = ctor 0x523a30 (244 B, cannot be a part: C30) + onAdd 0x523b24 (456 B); the rest of the file lies in
// simGuiHud_p8.cpp (0x523cec) and later parts. Names are GUESSES (0.2-0.3), see simGuiHud.h. Draft source: simGuiHud.cpp (previous stop-rule DIFF).
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x523b24 (slot 13)
bool HudMtrIntDamage::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   listCtrl = new Control;
   manager->addObject(listCtrl);
   addObject(listCtrl);
   listCtrl->setStable(true);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   Control::iterator it = listCtrl->begin();
   TextWrap *tw = nextLine(&it, 0);
   tw->setText("Internals Status:");
   tw->alignment = TextWrap::CenterJustify;
   tw->extent.y = tw->getMinYExtent();
   listCtrl->extent.y += 4;
   Vector<Int32> *ids = &sysIds;   // a named pointer for the second argument sets the argument evaluation order (matched, 2026-12-05 hud round)
   copyStatusIds(&target->statusList, ids);
   idsDirty = true;
   for (int i = 0; i < sysIds.size(); i++)
   {
      if (sysIds[i] == 0x43 || sysIds[i] == 0x40)
      {
         sysIds.erase(i);
         i--;
      }
   }
   return true;
}

}
