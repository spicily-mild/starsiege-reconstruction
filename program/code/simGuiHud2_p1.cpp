// Reconstruction (partial file p1 of the second half of the HUD meter file). Retail 1.000 0x52554c-0x525718 (HudMtrSelectPopUp setItems, slot 67). Contiguous exact functions cut from
// recon/program/code/simGuiHud2.cpp (work draft with evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x52554c
void HudMtrSelectPopUp::setItems(Vector<Hud::MeterType> items)
{
   if (listCtrl == 0 || titleCtrl == 0)
      return;
   for (int i = 0; i < items.size(); i++)
   {
      HudPopItem *it = new HudPopItem;
      it->sizeA = dims[0];
      it->sizeB = dims[1];
      it->setItemTag(items[i]);
      manager->addObject(it);
      addObject(it);
   }
   resourceSets[0].size.y = (dims[0].y + padY[0]) * (items.size() + 2) + padY[0] * 2;
   resourceSets[1].size.y = (dims[1].y + padY[1]) * (items.size() + 2) + padY[1] * 2;
   mtrFlag1e8 = true;
   hudFlag1c8 = true;
   setVisible(true);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
}

// 0x525694 (slot 67)
void HudMtrSelectPopUp::hudSlot67()
{
   if (size() != 0)
   {
      for (iterator it = end() - 1; it >= begin(); it--)
      {
         SimObject *o = *it;
         if (o != titleCtrl && o != listCtrl)
         {
            removeObject(o);
            manager->deleteObject(*it);
         }
      }
   }
   mtrFlag1e8 = false;
   hudFlag1c8 = false;
   setVisible(false);
   if (root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

};
