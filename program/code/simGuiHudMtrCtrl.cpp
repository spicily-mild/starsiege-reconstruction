// Reconstruction (retail 1.000, Starsiege-only; the HudMtrCtrl base-class file, 0x5137a4-0x5148cc). Names are GUESSES (confidence 0.2-0.3), see include/simGuiHud.h.
// Bounds (evidence): the file starts with the HudMtrCtrl constructor 0x5137a4 (vtable 0x6ddf94) and ends with the Vector<int> instances (dtor 0x5146a4,
// ctor 0x5146d4, resize 0x5146f0), the inline virtual slot 68 (0x514788), the nine 8-byte Responder thunks and the 252-byte block (0x5147d0); the Radar
// class (ctor 0x5148cc, vtable 0x6de170) is the next file.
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

// 0x5137a4
HudMtrCtrl::HudMtrCtrl()
{
   target = 0;
   mtrFlag1ea = true;
   setVisible(false);
   mtrFlag1e8 = false;
   mtrFlag1e9 = false;
   for (int i = 0; i < 2; i++)
   {
      resourceSets[i].tag0 = 0;
      resourceSets[i].res0 = 0;
      resourceSets[i].tag1 = 0;
      resourceSets[i].res1 = 0;
      resourceSets[i].tag2 = 0;
      resourceSets[i].res2 = 0;
      resourceSets[i].tag3 = 0;
      resourceSets[i].res3 = 0;
      resourceSets[i].size.set(100, 100);
   }
   mtrInt204 = 0;
   mtrInt214 = 0;
   mtrInt218 = 1;
   mtrInt21c = 0;
   mtrInt220 = 1;
   mtrLastTime = 0;
   mtrInt200 = 100;
   memset(&mtrState, 0, 5 * 4);
   setIds.push_back(1);
   setIds.push_back(0);
}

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

// 0x513b74 (slot 69)
void HudMtrCtrl::hudSlot69()
{
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (layout && hudInt1e4)
   {
      MtrBlock *dst = reinterpret_cast<MtrBlock *>(&mtrState);
      *dst = *reinterpret_cast<MtrBlock *>(&layout->entry[hudMeterTable[hudInt1e4].type].kind);
   }
}

// 0x513bc4 (slot 70)
void HudMtrCtrl::hudSlot70()
{
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (layout && hudInt1e4)
   {
      MtrBlock *src = reinterpret_cast<MtrBlock *>(&mtrState);
      *reinterpret_cast<MtrBlock *>(&layout->entry[hudMeterTable[hudInt1e4].type].kind) = *src;
   }
}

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
Vector<HudSetId> *HudMtrCtrl::hudSlot72()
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

// 0x513db0 (GUESS 0.2 name)
void HudMtrCtrl::playSound(int id)
{
   Sfx::Manager::Play(manager, id);   // the soundFX.h inline (was: findObject(0x15) and play by hand, 91.7%)
}

// 0x513dd0 (slot 65)
void HudMtrCtrl::hudSlot65(int p)
{
   HudBaseCtrl::hudSlot65(p);
   int m = hudMode;
   extent.x = resourceSets[m].size.x;
   extent.y = resourceSets[m].size.y;
}

// 0x513e00 (slot 30)
void HudMtrCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (hudFlag1c8 && mtrFlag1e8)
   {
      RectI box(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
      sfc->drawRect2d(&box, hudFlag1d0 ? 0xf0 : 0xf1);
   }
}

// 0x513e70 (slot 78)
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 81.3%: only the choice of registers differs from retail.
void HudMtrCtrl::hudSlot78(int set, int fontTag)
{
   hudSlot79(set);
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(manager, fontTag);
         resourceSets[set].res0 = rm->load(name, true);
         if ((bool) resourceSets[set].res0)
            resourceSets[set].tag0 = fontTag;
      }
   }
}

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

// 0x514480 (slot 12)
void HudMtrCtrl::inspectWrite(Inspect *insp)
{
   HudBaseCtrl::inspectWrite(insp);
   for (int i = 0; i < 2; i++)
   {
      insp->writeDivider();
      int des = 400019;
      if (i)
         des++;
      insp->write(des);
      insp->write(IDITG_FONTNAME_TAG, true, 150000, 159999, resourceSets[i].tag0);
      insp->write(IDITG_BMP_TAG, true, "IDBMP_*", resourceSets[i].tag1);
      insp->write(IDITG_BMP_TAG, true, "IDBMP_*", resourceSets[i].tag2);
   }
}

// 0x5145a4 (slot 1)
Persistent::Base::Error HudMtrCtrl::write(StreamIO &sio, int a, int b)
{
   for (int i = 0; i < 2; i++)
   {
      Int32 tag0 = resourceSets[i].tag0;
      sio.write(4, &tag0);
      Int32 tag1 = resourceSets[i].tag1;
      sio.write(4, &tag1);
   }
   return HudBaseCtrl::write(sio, a, b);
}

// 0x514610 (slot 0)
Persistent::Base::Error HudMtrCtrl::read(StreamIO &sio, int a, int b)
{
   for (int i = 0; i < 2; i++)
   {
      Int32 *p0 = &resourceSets[i].tag0;
      sio.read(4, p0);
      Int32 *p1 = &resourceSets[i].tag1;
      sio.read(4, p1);
   }
   return HudBaseCtrl::read(sio, a, b);
}

}; // namespace SimGui
