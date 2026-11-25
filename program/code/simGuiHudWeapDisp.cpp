// Reconstruction (retail 1.000, Starsiege-only; the HudMtrWeapDisplay file, 0x51fab4-0x520e40; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHud.h. Class run `weapdisp` of 2026-11-25.
// Bounds (lead): starts with the constructor 0x51fab4 (vtable 0x6de6d0, RTTI 756 B), ends with the eight Responder thunks 0x520d04-0x520d3c and the
// 252 B block 0x520d44; HudMtrDamage (0x520e40) is the next file.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"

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
      if (0 == m->isUsed())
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
   HudSystemInfo *s;
   if (mtrInt204 == 0 && mtrFlag1e8 && target && (s = target->systems) != 0)
   {
      int a = disp[hudMode].v[0];
      int b = disp[hudMode].v[1];
      int c = disp[hudMode].v[3];
      int e = disp[hudMode].v[4];
      int f = disp[hudMode].v[5];
      int g = disp[hudMode].v[6];
      int w = s->weaponCount;
      extent.set(c + a * 4 + e + f + c * 3, (g + b) * (w + 1) + b);
      hudInt2f0 = extent.y;
      if (freeCount > 0)
         extent.y += b + (g + b) * freeCount;
      hudSlot63(hudScale);
   }
}


};
