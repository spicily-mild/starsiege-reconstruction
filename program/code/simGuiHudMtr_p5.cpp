// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 0x51433c-0x514480). Cut from recon/program/code/simGuiHudMtrCtrl.cpp (the work draft with the evidence).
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

// 0x51433c (slot 14)
void HudMtrCtrl::onRemove()
{
   for (int i = 0; i < 2; i++)
   {
      hudSlot81(i);
      hudSlot79(i);
   }
   HudBaseCtrl::onRemove();
}

// 0x51436c (slot 11)
void HudMtrCtrl::inspectRead(Inspect *insp)
{
   HudBaseCtrl::inspectRead(insp);
   for (int i = 0; i < 2; i++)
   {
      insp->readDivider();
      int des = 400019;
      if (i)
         des++;
      insp->read(des);
      insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, resourceSets[i].tag0);
      insp->read(IDITG_BMP_TAG, NULL, NULL, resourceSets[i].tag1);
      insp->read(IDITG_BMP_TAG, NULL, NULL, resourceSets[i].tag2);
      hudSlot78(i, resourceSets[i].tag0);
      hudSlot80(i);
   }
}

}; // namespace SimGui
