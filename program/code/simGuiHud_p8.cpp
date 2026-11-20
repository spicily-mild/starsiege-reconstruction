// Reconstruction (partial file p8 of the HUD meter file, WORK_PACKAGES F1/S1). Retail 1.000 0x523cec-0x524008 (HudMtrIntDamage). Contiguous exact functions cut from
// recon/program/code/simGuiHud.cpp (the whole-file work draft, which holds the evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

namespace SimGui
{

// 0x523cec (slot 14)
void HudMtrIntDamage::onRemove()
{
   HudMtrCtrl::onRemove();
}

// 0x523cf4 (slot 70)
void HudMtrIntDamage::hudSlot70()
{
   HudMtrCtrl::hudSlot70();
}

// 0x523cfc (slot 69)
void HudMtrIntDamage::hudSlot69()
{
   HudMtrCtrl::hudSlot69();
}

// 0x523d04 (slot 65)
void HudMtrIntDamage::hudSlot65(int p)
{
   HudBaseCtrl::hudSlot65(p);
   extent = ic[hudMode].size;
   if (listCtrl)
   {
      listCtrl->position.set(3, 3);
      listCtrl->extent.set(extent.x - 6, extent.y - 6);
      for (Control::iterator it = listCtrl->begin(); it < listCtrl->end(); it++)
      {
         TextWrap *tw = dynamic_cast<TextWrap *>(*it);
         tw->extent.x = listCtrl->extent.x;
         tw->setFont(ic[hudMode].fontTag);
      }
   }
   layoutLines();
}

// 0x523df0
void HudMtrIntDamage::layoutLines()
{
   if (listCtrl)
   {
      int y = 0;
      for (Control::iterator it = listCtrl->begin(); it < listCtrl->end(); it++)
      {
         TextWrap *tw = dynamic_cast<TextWrap *>(*it);
         tw->position.set(0, y);
         tw->extent.y = tw->getMinYExtent();
         if (y == 0)
            y += 4;
         y += tw->extent.y;
      }
      if (listCtrl->size() == 0)
         listCtrl->extent.y = 10;
      else
         listCtrl->extent.y = y;
      listCtrl->position.set(3, 3);
      listCtrl->position.y += ic[hudMode].extra;
   }
}

// 0x523f54 (slot 71)
void HudMtrIntDamage::hudSlot71(int a)
{
   switch (a)
   {
      case 8:
         mtrState = 1;
         hudSlot70();
         break;
      case 7:
         mtrState = 2;
         hudSlot70();
         break;
      default:
         HudMtrCtrl::hudSlot71(a);
   }
}

// 0x523f8c (slot 73)
int HudMtrIntDamage::hudSlot73()
{
   int r = 7;
   if (mtrState != 2)
      r++;
   return r;
}

// 0x523fa0 (slot 43)
void HudMtrIntDamage::onPreRender()
{
   if (idsDirty)
      updateLines(&target->statusList);
   idsDirty = false;
   setVisible(!(listCtrl->size() == 1 && !hudFlag1c8));
   if (mtrInt204 == 2)
      setVisible(false);
}

};
