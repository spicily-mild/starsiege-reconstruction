// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 0x5139a0-0x513b74). Cut from recon/program/code/simGuiHudMtrCtrl.cpp (the work draft with the evidence).
#include "simAction.h"         // for their literals only: retail _DATA starts with ".sae .dtb .dtf" (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include "hudManager_p.h"
#include "simTagDictionary.h"
#include "inspect.h"
#include "editor.strings.h"
#include "darkstar.strings.h"
#include "simResource.h"
#include <string.h>

namespace SimGui
{

struct MtrBlock { Int32 w[5]; };      // the 20 bytes kind..boxB of a layout entry / mtrState..0x238 (copied by rep movsd)

// 0x5139a0 (slot 64)
void HudMtrCtrl::hudSlot64(bool b)
{
   HudBaseCtrl::hudSlot64(b);
   if (mtrFlag1e8)
   {
      mtrFlag1e9 = target ? target->computerOn : true;
      setVisible(true);
      if (!hudFlag1c8 && !mtrFlag1e9)
         setVisible(false);
   }
}

// 0x513a04 (slot 66)
void HudMtrCtrl::hudSlot66()
{
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (layout)
      layout->entry[hudMeterTable[hudInt1e4].type].visible = true;
   mtrFlag1e8 = true;
   mtrFlag1e9 = target ? target->computerOn : true;
   setVisible(mtrFlag1e9 || hudFlag1c8);
   hudSlot76();
}

// 0x513a90 (slot 67)
void HudMtrCtrl::hudSlot67()
{
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (layout)
      layout->entry[hudMeterTable[hudInt1e4].type].visible = false;
   mtrFlag1e8 = false;
   mtrFlag1e9 = false;
   setVisible(false);
   hudFlag1d0 = false;
   if (root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

// 0x513afc (GUESS 0.2 name, a free function as hudManager_p.h declares it)
void hudMeterShow(HudMtrCtrl *m, bool state)
{
   if (!m->hudFlag1c8 && m->mtrFlag1e8)
   {
      if (state)
         m->setVisible(true);
      if (state != m->mtrFlag1e9)
         m->mtrInt204 = state ? 1 : 2;
      m->mtrFlag1e9 = state;
      m->mtrTime20c = m->getManager()->getCurrentTime();
      m->mtrInt208 = 0;
      m->mtrInt210 = 0;
   }
}

}; // namespace SimGui
