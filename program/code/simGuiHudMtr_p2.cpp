// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 0x513c14-0x513db0). Cut from recon/program/code/simGuiHudMtrCtrl.cpp (the work draft with the evidence).
#include "simAction.h"         // for their literals only: retail _DATA starts with ".sae .dtb .dtf" (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include <g_surfac.h>
#include <g_font.h>
#include "code/simGuiHudM.h"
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

// 0x513c14 (slot 71)
void HudMtrCtrl::hudSlot71(int a)
{
   switch (a)
   {
      case 0:
         hudSlot66();
         break;
      case 1:
         hudSlot67();
         break;
   }
   hudSlot70();
}

// 0x513c44 (slot 72)
Vector<int> *HudMtrCtrl::hudSlot72()
{
   return &setIds;
}

// 0x513c4c (slot 73)
int HudMtrCtrl::hudSlot73()
{
   if (hudSlot68())
      return 0;
   return 1;
}

// 0x513c64 (slot 74)
void HudMtrCtrl::hudSlot74(int mode, int count, float interval)
{
   mtrMode = mode;
   if (mtrMode == 3)
   {
      mtrInterval = 0.25f;
      mtrCount = 2;
   }
   else
   {
      mtrInterval = interval;
      mtrCount = count;
   }
}

// 0x513ca0 (slot 76)
void HudMtrCtrl::hudSlot76()
{
}

// 0x513ca4 (slot 75)
bool HudMtrCtrl::hudSlot75()
{
   if (mtrMode == 1)
      return false;
   if (mtrMode == 0)
      return true;
   float elapsed = manager->getCurrentTime() - mtrLastTime;
   if (mtrInt200 >= mtrCount && elapsed >= mtrInterval)
   {
      mtrInt200 = 0;
      mtrLastTime = manager->getCurrentTime();
      return true;
   }
   mtrInt200++;
   return false;
}

// 0x513d14 (slot 77)
bool HudMtrCtrl::hudSlot77()
{
   if (mtrInt204 == 0)
      return false;
   float elapsed = manager->getCurrentTime() - mtrTime20c;
   int limit = mtrInt204 == 1 ? mtrInt218 : mtrInt220;
   float seconds = mtrInt204 == 1 ? mtrInt214 : mtrInt21c;
   if (mtrInt210 >= limit)
   {
      if (elapsed >= seconds)
      {
         mtrInt210 = 0;
         mtrTime20c = manager->getCurrentTime();
         mtrInt208++;
      }
   }
   mtrInt210++;
   return true;
}

}; // namespace SimGui
