// Reconstruction (partial file p1 of the HUD chat window, HudMtrChatRecieve). Retail 1.000 0x524834-0x524c48 (onAdd .. hudSlot73, 8 functions).
// Cut from recon/program/code/simGuiHudChat.cpp (the work draft with the evidence and the not-yet-exact functions).
// Names are GUESSES, see simGuiHud.h / simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>
#include <stdio.h>
#include "simEv.h"
#include "PlayerManager.h"
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

extern void setFontSet(TextFormat *t, Int32 tag);   // 0x4c4624 (GUESS 0.3: picks the font set holding tag, loads its 7 fonts)

// 0x524834 (slot 13)
bool HudMtrChatRecieve::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   frameCtrl = new Control;
   manager->addObject(frameCtrl);
   addObject(frameCtrl);
   listCtrl = new Control;
   manager->addObject(listCtrl);
   frameCtrl->addObject(listCtrl);
   listCtrl->setStable(true);
   manager->assignId(this, 0x27a);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   SimManager *mgr = manager;
   SimObjectList &msgs = static_cast<HudMsgSet *>(mgr->findObject(0x287))->items();
   for (int i = msgs.size() - 1; i >= 0; i--)
      addLine(reinterpret_cast<HudChatMsg *>(msgs[i]), false);
   return true;
}

// 0x524948 (slot 14)
void HudMtrChatRecieve::onRemove()
{
   HudMtrCtrl::onRemove();
}

// 0x524950 (slot 70)
void HudMtrChatRecieve::hudSlot70()
{
   mtrInt228 = chatSize;
   HudMtrCtrl::hudSlot70();
}

// 0x524964 (slot 69)
void HudMtrChatRecieve::hudSlot69()
{
   HudMtrCtrl::hudSlot69();
   int v = mtrInt228;
   chatSize = v;
   if (v < 0)
      chatSize = 0;
   if (chatSize >= 2)
      chatSize = 2;
}

// 0x5249a0 (slot 65)
void HudMtrChatRecieve::hudSlot65(int p)
{
   HudBaseCtrl::hudSlot65(p);
   extent = cc[hudMode].size[chatSize];
   scrollOffset = 0;
   if (frameCtrl)
   {
      frameCtrl->position.set(3, 3);
      frameCtrl->extent.set(extent.x - 6, extent.y - 6);
   }
   if (listCtrl)
   {
      listCtrl->extent.x = frameCtrl->extent.x;
      for (Control::iterator it = listCtrl->begin(); it < listCtrl->end(); it++)
      {
         GuiTextFormat *t = dynamic_cast<GuiTextFormat *>(*it);
         t->extent.x = listCtrl->extent.x;
         setFontSet(t, hudMode == 0 ? 0x24a46 : 0x24a47);
         t->formatControlString(0, t->extent.x, true, true);
      }
   }
   layoutLines();
}

// 0x524ad0
void HudMtrChatRecieve::layoutLines()
{
   if (listCtrl)
   {
      int y = 0;
      for (Control::iterator it = listCtrl->begin(); it < listCtrl->end(); it++)
      {
         GuiTextFormat *t = dynamic_cast<GuiTextFormat *>(*it);
         t->position.set(0, y);
         t->extent.y = t->getHeight();
         y += t->extent.y - 4;
      }
      if (listCtrl->size() == 0)
         listCtrl->extent.y = 10;
      else
         listCtrl->extent.y = y + 2;
      listCtrl->position.set(0, -2);
      if (frameCtrl->extent.y < listCtrl->extent.y - 2)
         listCtrl->position.y = frameCtrl->extent.y - listCtrl->extent.y + scrollOffset;
      else
         scrollOffset = 0;
      listCtrl->position.y += cc[hudMode].extra;
   }
}

// 0x524bfc (slot 71)
void HudMtrChatRecieve::hudSlot71(int a)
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

// 0x524c34 (slot 73)
int HudMtrChatRecieve::hudSlot73()
{
   int r = 7;
   if (mtrState != 2)
      r++;
   return r;
}

};
