// Reconstruction (retail 1.000, Starsiege-only; partial file of the HudMtrIntDamage file 0x523a30-0x5246b8, mtrctrl run 2026-12-01).
// Bounds: free stretch 0x523a30-0x523cec = ctor 0x523a30 (244 B, cannot be a part: C30) + onAdd 0x523b24 (456 B); the rest of the file lies in
// simGuiHud_p8.cpp (0x523cec) and later parts. Names are GUESSES (0.2-0.3), see simGuiHud.h. Draft source: simGuiHud.cpp (previous stop-rule DIFF).
// Swapped 2026-12-05 (184th): text 0x523b24 (onAdd alone), _DATA 0x6debc4 (.sae .dtb .dtf "Internals Status:"; DATAEND=6debe4: simGui2 borrows that dword).
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"
#include "grdBlock.h"   // C38 (184th): its ".dtb" default-argument literal follows ".sae" in retail's pool (0x6debc4: .sae .dtb .dtf, then "Internals Status:")
#include "grdFile.h"    // C38: ".dtf"
#include "esDamage.h"   // Damage::collectMainIds 0x4622f8 (exact in esDamage_p1; was the stand-in copyStatusIds of simGuiHud.h)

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
   ((Damage *)&target->statusList)->collectMainIds((Vector<int> *)ids);   // was copyStatusIds(&target->statusList, ids) (stand-in, GUESS 0.2; 2026-12-05 184th): +0x234 of the vehicle is its Damage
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
