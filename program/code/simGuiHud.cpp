// Reconstruction (retail 1.000, Starsiege-only; the work draft for the first half of the HUD meter file, 0x51fab4-0x5244c8). NOT swapped as a
// whole: the exact contiguous runs are swapped as simGuiHud_p2/p3/p4/p6/p8/p9.cpp (cut from this file by a script, see their first lines).
// Names are GUESSES (confidence 0.2-0.3), see simGuiHud.h.
// Bounds (evidence): the nearest swapped file ends at 0x51f84c; 0x51f84c-0x51fab4 (a 292 B function, nine 8 B this-adjusting thunks, a 252 B
// block) is the end of the HudMtrAimReticle class code, so the first function of this range is the HudMtrWeapDisplay constructor 0x51fab4.
// Each meter class ends with the compiler's nine 8 B Responder thunks and a 252 B block (0x520d04, 0x5232cc.., 0x5238f4.., 0x5244cc..), so
// the classes are likely separate 1999 files: WeapDisplay 0x51fab4-0x520e40, Damage 0x520e40-0x523438, Target 0x523438-0x523a30,
// IntDamage 0x523a30-0x5246b8 (its tail 0x5244cc-0x524588 is outside this scope).
// Not exact (stop rule): WeapDisplay onAdd 0x51fc10 (a fourth register var, ebp, is not allocated), onPreRender 0x51fd94 (retail spills six
// locals), Damage onRender 0x522b68 (argument temps), onRender 0x524008
// (point copies), updateLines 0x524284 (retail materialises a bool as int). Not written: 0x51fea8, 0x520ffc, 0x521764, 0x521794, 0x523758,
// 0x523884. The constructors cannot be partial files: the compiler emits the class vtable (and the thunks) with the constructor.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"
#include "esDamage.h"
class Vehicle { public: void announce(int msg, const char *text); };   // vehicle_p.h:971 (H-020; vehicle_p.h clashes with esDamage.h)

namespace SimGui
{

// 0x51fab4
HudMtrWeapDisplay::HudMtrWeapDisplay()
{
   setIds.push_back(9);
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[0].tag1 = 0x27134;
   resourceSets[0].tag2 = 0x27135;
   disp[0].v[0] = 4; disp[0].v[1] = 2; disp[0].v[2] = -1; disp[0].v[3] = 10;
   disp[0].v[4] = 45; disp[0].v[5] = 30; disp[0].v[6] = 7; disp[0].v[7] = 2;
   resourceSets[1].tag0 = 0x24a47;
   resourceSets[1].tag1 = 0x27134;
   resourceSets[1].tag2 = 0x27135;
   disp[1].v[0] = 4; disp[1].v[1] = 5; disp[1].v[2] = -3; disp[1].v[3] = 15;
   disp[1].v[4] = 60; disp[1].v[5] = 60; disp[1].v[6] = 8; disp[1].v[7] = 4;
   freeCount = 0;
   firstFree = 0;
   hudInt2f0 = 0;
}

// 0x51fc10 (slot 13)
bool HudMtrWeapDisplay::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   disp[0].bmpA = SimResource::loadByTag(manager, 0x24a4a, true);
   disp[1].bmpA = SimResource::loadByTag(manager, 0x24a4b, true);
   disp[0].bmpB = SimResource::loadByTag(manager, 0x24a48, true);
   disp[1].bmpB = SimResource::loadByTag(manager, 0x24a49, true);
   int n = target->weapons->mountCount;
   bool found = false;
   for (int i = 0; i < n; i++)
   {
      HudMountSlot *m = target->getMount(i);
      if (!m->isUsed())
      {
         if (!found)
         {
            firstFree = i;
            found++;
         }
         freeCount++;
      }
      else if (found)
         break;
   }
   return true;
}

// 0x51fd50 (slot 71)
void HudMtrWeapDisplay::hudSlot71(int a)
{
   switch (a)
   {
      case 9:
         mtrState = 2;
         hudSlot70();
         return;
      default:
         mtrState = 0;
         HudMtrCtrl::hudSlot71(a);
   }
}

// 0x51fd78 (slot 73)
int HudMtrWeapDisplay::hudSlot73()
{
   return mtrState == 2 ? 9 : HudMtrCtrl::hudSlot73();
}

// 0x51fd94 (slot 43)
void HudMtrWeapDisplay::onPreRender()
{
   if (mtrInt204 == 0 && mtrFlag1e8 && target && target->systems)
   {
      DispConsts &d = disp[hudMode];
      int a = d.v[0];
      int b = d.v[1];
      int c = d.v[3];
      int e = d.v[4];
      int f = d.v[5];
      int g = d.v[6];
      extent.set(c + a * 4 + e + f + c * 3, (g + b) * (target->systems->weaponCount + 1) + b);
      hudInt2f0 = extent.y;
      if (freeCount > 0)
         extent.y += b + (g + b) * freeCount;
      hudSlot63(hudScale);
   }
}


// ---- SimGui::HudMtrDamage ----

// 0x520e40
HudMtrDamage::HudMtrDamage()
{
   damageSfc = 0;
   dmgFlag2da = false;
   damageSfcMem = 0;   // was damageInt29c
   damageCam = 0;   // was damageInt2a0
   dmgFlag2d0 = true;
   dmgFlag2d8 = true;
   dmgDirty = true;
   dmgAngle = 0;
   dmgTag = 0x1fc06;
   dmgName = 0;
   dmgPending = false;
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[0].tag1 = 0x27116;
   resourceSets[0].size.set(100, 100);
   dc[0].a.set(5, 0); dc[0].b.set(2, 0xf); dc[0].c = 6;
   resourceSets[1].tag0 = 0x24a47;
   resourceSets[1].tag1 = 0x27111;
   resourceSets[1].size.set(100, 100);
   dc[1].a.set(10, 1); dc[1].b.set(2, 0x1e); dc[1].c = 0x19;
   setIds.push_back(2);
   setIds.push_back(3);
   setIds.push_back(4);
}

// 0x522b1c (slot 76)
void HudMtrDamage::hudSlot76()
{
   dmgPending = true;
}

// 0x522b24 (slot 43)
void HudMtrDamage::onPreRender()
{
   if (dmgPending)
   {
      renderShape(target, true);
      dmgPending = false;
   }
}

// 0x522b48 (slot 82)
void HudMtrDamage::hudSlot82()
{
   HudVehicle *v = target;
   bool flag = v->damageChanged;
   v->damageChanged = false;
   if (flag)
      dmgDirty = true;
}

// 0x522b68 (slot 30)
void HudMtrDamage::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   Point2I p(dc[hudMode].b.x + offset.x, dc[hudMode].b.y + offset.y);
   if (hudSlot77())
   {
      if (mtrInt204 == 1)
         drawFlashIn(sfc, p);
      else
         drawFlashOut(sfc, p);
   }
   else
   {
      HudMtrCtrl::onRender(sfc, offset, updateRect);
      if (mtrFlag1e8 && target)
      {
         hudSlot82();
         if (hudSlot75() && (dmgFlag2d8 || dmgFlag2d0 || dmgDirty))
         {
            dmgPending = true;
            onPreRender();
            sfc->setTextureMap(damageSfc);
            sfc->flushTexture(damageSfc, true);
            sfc->setTextureMap(damageSfc);
         }
         sfc->setFillMode(GFX_FILL_CONSTANT);
         sfc->setHazeSource(GFX_HAZE_NONE);
         sfc->setShadeSource(GFX_SHADE_NONE);
         sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
         sfc->setConstantAlpha(0.7f);
         sfc->drawBitmap2d(resourceSets[hudMode].res1, &p);
         sfc->setAlphaSource(GFX_ALPHA_NONE);
         if (dmgName)
         {
            Control *content = root->getContentControl();
            int w = content->extent.x;
            int h = content->extent.y;
            RectI clip(0, 0, w - 1, h - 1);
            sfc->setClipRect(&clip);
            p.x = (extent.x >> 1) + offset.x;
            p.y = (offset.y + extent.y - resourceSets[hudMode].res0->getHeight()) - 2;
            int tw = resourceSets[hudMode].res0->getStrWidth(dmgName);
            p.x = p.x - (tw >> 1);
            if (p.x < 0)
               p.x = 0;
            if (w < p.x + tw)
               p.x = w - tw;
            sfc->drawText_p(resourceSets[hudMode].res0, &p, dmgName);
         }
         if (dmgFlag2da)
         {
            int m = hudMode;
            p.x = dc[m].a.x + offset.x;
            p.y = dc[m].a.y + offset.y;
            if (m == 1)
               sfc->drawBitmap2d(damageSfc, &p);
            else
            {
               Point2I stretch(0x20, 0x20);
               sfc->drawBitmap2d(damageSfc, &p, &stretch);
            }
         }
      }
   }
}

// 0x522eac
void HudMtrDamage::drawFlashIn(GFXSurface *sfc, Point2I p)
{
   switch (mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I q((resourceSets[hudMode].res1->width >> 1) + p.x, (resourceSets[hudMode].res1->height >> 1) + p.y);
         sfc->drawPoint2d(&q, 0xf5);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(p.x + 0x14, (resourceSets[hudMode].res1->height >> 1) + p.y);
         Point2I b(resourceSets[hudMode].res1->width + p.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I at(p.x + 10, p.y + 0x14);
         Point2I size(resourceSets[hudMode].res1->width - 0x14, resourceSets[hudMode].res1->height - 0x28);
         sfc->drawBitmap2d(resourceSets[hudMode].res1, &at, &size);
      }
      case 6:
         if (mtrInt208 == 5)
            mtrInt204 = 0;
         break;
   }
}

// 0x523010
void HudMtrDamage::drawFlashOut(GFXSurface *sfc, Point2I p)
{
   switch (mtrInt208)
   {
      case 0:
      case 1:
      {
         Point2I at(p.x + 10, p.y + 0x14);
         Point2I size(resourceSets[hudMode].res1->width - 0x14, resourceSets[hudMode].res1->height - 0x28);
         sfc->drawBitmap2d(resourceSets[hudMode].res1, &at, &size);
         break;
      }
      case 2:
      case 3:
      {
         Point2I a(p.x + 0x14, (resourceSets[hudMode].res1->height >> 1) + p.y);
         Point2I b(resourceSets[hudMode].res1->width + p.x - 0x14, a.y);
         sfc->drawLine2d(&a, &b, 0xf5);
         break;
      }
      case 4:
      case 5:
      {
         Point2I q((resourceSets[hudMode].res1->width >> 1) + p.x, (resourceSets[hudMode].res1->height >> 1) + p.y);
         sfc->drawPoint2d(&q, 0xf5);
         break;
      }
      case 6:
         mtrInt204 = 0;
         setVisible(false);
         break;
   }
}

// 0x523178 (slot 69)
void HudMtrDamage::hudSlot69()
{
   HudMtrCtrl::hudSlot69();
   if (mtrState & 1)
      dmgFlag2d0 = true;
   else
      dmgFlag2d0 = false;
   dmgAngle = mtrAngle230;
   if (mtrState & 2)
      dmgFlag2d8 = true;
   else
      dmgFlag2d8 = false;
}

// 0x5231c4 (slot 70)
void HudMtrDamage::hudSlot70()
{
   memset(&mtrState, 0, 0x14);
   if (dmgFlag2d0)
      mtrState |= 1;
   mtrAngle230 = dmgAngle;
   if (dmgFlag2d8)
      mtrState |= 2;
   HudMtrCtrl::hudSlot70();
}

// 0x523214 (slot 71)
void HudMtrDamage::hudSlot71(int a)
{
   switch (a)
   {
      case 2:
         dmgFlag2d0 = true;
         dmgFlag2d8 = false;
         break;
      case 3:
         dmgFlag2d0 = false;
         dmgFlag2d8 = true;
         break;
      case 4:
         dmgFlag2d0 = true;
         dmgFlag2d8 = true;
         break;
      default:
         dmgFlag2d0 = false;
         dmgFlag2d8 = false;
         HudMtrCtrl::hudSlot71(a);
   }
   hudSlot70();
}

// 0x523278 (slot 73)
int HudMtrDamage::hudSlot73()
{
   if (hudSlot68())
   {
      if (dmgFlag2d0 && dmgFlag2d8)
         return 4;
      if (dmgFlag2d0)
         return 2;
      if (dmgFlag2d8)
         return 3;
      return 0;
   }
   return 1;
}

// 0x5232cc (slot 11)
void HudMtrDamage::inspectRead(Inspect *insp)
{
   HudMtrCtrl::inspectRead(insp);
}

// 0x5232d4 (slot 12)
void HudMtrDamage::inspectWrite(Inspect *insp)
{
   HudMtrCtrl::inspectWrite(insp);
}

// ---- SimGui::HudMtrTarget ----   (60th session: every function of this class is now in simGuiHudTarget.cpp, the whole-file draft; swapped as simGuiHudTarget_p1/_p2 and simGuiHud_p6; this copy is superseded)

// 0x523438
HudMtrTarget::HudMtrTarget()
{
   dmgTag = 0x1fc07;
   tgtFlag310 = false;
   tgtObject = 0;
   resourceSets[0].tag1 = 0x27117;
   dc[0].b.set(-1, 0xf);
   resourceSets[1].tag1 = 0x27112;
   dc[1].b.set(-2, 0x1e);
   setIds.push_back(5);
   setIds.push_back(6);
}

// 0x5234fc (slot 13)
bool HudMtrTarget::onAdd()
{
   if (!HudMtrDamage::onAdd())
      return false;
   tgtName30c = dmgName;
   return true;
}

// 0x523520 (slot 76)
void HudMtrTarget::hudSlot76()
{
   dmgPending = true;
}

// 0x523528 (slot 43)
void HudMtrTarget::onPreRender()
{
   if (dmgPending)
   {
      if (target)
         renderShape(target->targetShape, false);
      dmgPending = false;
   }
}

// 0x523558 (slot 82)
void HudMtrTarget::hudSlot82()
{
   HudVehicle *t = target->targetShape;
   if (t == 0)
      dmgFlag2da = false;
   else
   {
      int id = 0x496;
      if (t->hasProperty(&id) || t != tgtObject)
         dmgDirty = true;
   }
   tgtObject = t;
   if (!(dmgName = target->targetInt))
      dmgName = tgtName30c;
}

// 0x5235c8 (slot 69)
void HudMtrTarget::hudSlot69()
{
   HudMtrDamage::hudSlot69();
   dmgFlag2d0 = (mtrState & 1) != 0;
   dmgAngle = mtrAngle230;
   dmgFlag2d8 = (mtrState & 2) != 0;
   tgtFlag310 = (mtrState & 4) != 0;
   if (tgtFlag310)
      dmgFlag2d0 = false;
}

// 0x523624 (slot 70)
void HudMtrTarget::hudSlot70()
{
   memset(&mtrState, 0, 0x14);
   if (dmgFlag2d0)
      mtrState |= 1;
   mtrAngle230 = dmgAngle;
   if (dmgFlag2d8)
      mtrState |= 2;
   if (tgtFlag310)
      mtrState |= 4;
   HudMtrCtrl::hudSlot70();
}

// 0x523684 (slot 71)
void HudMtrTarget::hudSlot71(int a)
{
   tgtFlag310 = false;
   switch (a)
   {
      case 5:
         tgtFlag310 = true;
         dmgFlag2d0 = false;
         dmgFlag2d8 = false;
         break;
      case 6:
         tgtFlag310 = true;
         dmgFlag2d0 = false;
         dmgFlag2d8 = true;
         break;
      default:
         HudMtrDamage::hudSlot71(a);
   }
   hudSlot70();
}

// 0x5236dc (slot 73)
int HudMtrTarget::hudSlot73()
{
   if (hudSlot68())
   {
      if (tgtFlag310 && dmgFlag2d8)
         return 6;
      if (tgtFlag310)
         return 5;
      if (dmgFlag2d0 && dmgFlag2d8)
         return 4;
      if (dmgFlag2d0)
         return 2;
      if (dmgFlag2d8)
         return 3;
      return 0;
   }
   return 1;
}

// ---- SimGui::HudMtrIntDamage ----

// 0x523a30
HudMtrIntDamage::HudMtrIntDamage()
{
   setIds.clear();
   setIds.push_back(8);
   setIds.push_back(7);
   listCtrl = 0;
   ic[0].fontTag = 0x24a48;
   ic[0].extra = 0;
   ic[0].size.set(0xa0, 0);
   ic[1].fontTag = 0x24a49;
   ic[1].extra = 0;
   ic[1].size.set(0xd2, 0);
}

// 0x523b24 (slot 13). EXACT and in the relink since 2026-12-05 (184th) as hudMtrCtrl_p1.cpp: there with a named `Vector<Int32> *ids` for the
// second argument, and the stand-in copyStatusIds called as what it is, Damage::collectMainIds 0x4622f8 (workarounds.csv W-073). This copy is the older draft.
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
   copyStatusIds(&target->statusList, &sysIds);
   idsDirty = true;
   for (int i = 0; i < sysIds.size(); i++)
   {
      int id = sysIds[i];
      if (id == 0x43 || id == 0x40)
      {
         sysIds.erase(i);
         i--;
      }
   }
   return true;
}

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

// 0x524008 (slot 30)
void HudMtrIntDamage::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   HudMtrCtrl::onRender(sfc, offset, updateRect);
   if (mtrFlag1e8)
   {
      RectI r(offset.x + 1, offset.y + 1, offset.x + extent.x - 2, offset.y + extent.y - 2);
      sfc->setHazeSource(GFX_HAZE_NONE);
      sfc->setShadeSource(GFX_SHADE_NONE);
      sfc->setFillMode(GFX_FILL_CONSTANT);
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
      if (mtrState & 2)
         sfc->drawRect2d_f(&r, 0xf7);
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      Point2I p1(r.upperL.x, r.upperL.y);
      Point2I p2(r.upperL.x, r.lowerR.y);
      Point2I p3(r.lowerR.x, r.lowerR.y);
      Point2I p4(r.lowerR.x, r.upperL.y);
      sfc->drawLine2d(&p1, &p2, 0xf6);
      sfc->drawLine2d(&p2, &p3, 0xf6);
      sfc->drawLine2d(&p3, &p4, 0xf6);
      sfc->drawLine2d(&p4, &p1, 0xf6);
      int dy = static_cast<Control *>(*listCtrl->begin())->extent.y + 3;
      p1.y += dy;
      p4.y += dy;
      sfc->drawLine2d(&p1, &p4, 0xf6);
      renderChildControls(sfc, offset, updateRect);
   }
}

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

// 0x524284
void HudMtrIntDamage::updateLines(HudStatusList *list)
{
   int y = 0;
   listCtrl->extent.y = 0;
   Control::iterator it = listCtrl->begin();
   TextWrap *tw = nextLine(&it, y);
   y += tw->extent.y + 4;
   bool any = false;
   for (int i = 0; i < sysIds.size(); i++)
   {
      Damage::Component *e = reinterpret_cast<Damage *>(list)->getPart(sysIds[i]);   // was findSystemEntry (H-020)
      if (e->health < 0.9999f * e->maxHealth)
      {
         if (!target->wasAnnounced())
         {
            target->statusFlags |= 0x400;
            reinterpret_cast<Vehicle *>(target)->announce(0x72c17, 0);
         }
         any = true;
         tw = nextLine(&it, y);
         const char *name;
         if (e->field8)
            name = reinterpret_cast<const char *>(e->field8);
         else if (e->tag != -1)
            name = SimTagDictionary::getString(manager, e->tag);
         else
            name = SimTagDictionary::getString(manager, 0x1fc77);
         char buf[128];
         sprintf(buf, "%s: %i%", name, (int)(e->health / e->maxHealth * 100.0f));
         tw->setText(buf);
         tw->extent.y = tw->getMinYExtent();
         y += tw->extent.y;
      }
   }
   while (listCtrl->end() != it)
   {
      SimObject *o = *it;
      listCtrl->removeObject(o);
      manager->deleteObject(o);
   }
   listCtrl->extent.y = y;
   if (!any)
      listCtrl->extent.y += tw->extent.y;
   extent.y = listCtrl->extent.y + 6;
}

// 0x52427c (slot 76)
void HudMtrIntDamage::hudSlot76()
{
   idsDirty = true;
}

};
