// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 0x513f30-0x514480). Cut from recon/program/code/simGuiHudMtrCtrl.cpp (the work draft with the evidence).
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

// 0x513f30 (slot 79)
void HudMtrCtrl::hudSlot79(int set)
{
   resourceSets[set].tag0 = 0;
   if ((bool) resourceSets[set].res0)
      resourceSets[set].res0.unlock();
}

// 0x513f94 (slot 80)
void HudMtrCtrl::hudSlot80(int set)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         if (resourceSets[set].tag1)
         {
            const char *name1 = SimTagDictionary::getString(resourceSets[set].tag1);
            resourceSets[set].res1 = rm->load(name1, true);
            if ((bool) resourceSets[set].res1)
               resourceSets[set].res1->attribute |= 1;
         }
         if (resourceSets[set].tag2)
         {
            const char *name2 = SimTagDictionary::getString(resourceSets[set].tag2);
            resourceSets[set].res2 = rm->load(name2, true);
            if ((bool) resourceSets[set].res2)
               resourceSets[set].res2->attribute |= 1;
         }
         if (resourceSets[set].tag3)
         {
            const char *name3 = SimTagDictionary::getString(resourceSets[set].tag3);
            resourceSets[set].res3 = rm->load(name3, true);
            if ((bool) resourceSets[set].res3)
               resourceSets[set].res3->attribute |= 1;
         }
      }
   }
}

// 0x514170 (slot 81)
void HudMtrCtrl::hudSlot81(int set)
{
   resourceSets[set].tag1 = 0;
   if ((bool) resourceSets[set].res1)
      resourceSets[set].res1.unlock();
   resourceSets[set].tag2 = 0;
   if ((bool) resourceSets[set].res2)
      resourceSets[set].res2.unlock();
   resourceSets[set].tag3 = 0;
   if ((bool) resourceSets[set].res3)
      resourceSets[set].res3.unlock();
}

// 0x514290 (slot 13)
bool HudMtrCtrl::onAdd()
{
   if (!HudBaseCtrl::onAdd())
      return false;
   hudSlot74(hudMeterTable[hudInt1e4].kind, hudMeterTable[hudInt1e4].count, hudMeterTable[hudInt1e4].scale);
   hudSlot69();
   for (int i = 0; i < 2; i++)
   {
      if (resourceSets[i].tag1 || resourceSets[i].tag2 || resourceSets[i].tag3)
         hudSlot80(i);
      if (resourceSets[i].tag0)
         hudSlot78(i, resourceSets[i].tag0);
   }
   mtrLastTime = manager->getCurrentTime();
   return true;
}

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
