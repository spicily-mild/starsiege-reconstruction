// Reconstruction (partial file p1 of the HUD timer label, HudMtrTimer). Retail 1.000 0x525ec8-0x526310 (onRemove, slot 65, layoutLines, slots 71/73, hudSetTimer (+ the three-slot timer array in BSS), startFromSlot).
// Cut from recon/program/code/simGuiHudTimer.cpp (the work draft with the evidence and the unwritten functions). Names are GUESSES, see simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

static HudTimerSlot timers[3];                 // BSS 0x72b464

// 0x525ec8 (slot 14)
void HudMtrTimer::onRemove()
{
   HudMtrCtrl::onRemove();
}

// 0x525ed0 (slot 65)
void HudMtrTimer::hudSlot65(int p)
{
   HudBaseCtrl::hudSlot65(p);
   font = SimResource::loadByTag(manager, tc[hudMode].fontTag, true);
   if (listCtrl)
   {
      listCtrl->position.set(3, 3);
      for (Control::iterator it = listCtrl->begin(); it < listCtrl->end(); it++)
      {
         TextWrap *tw = static_cast<TextWrap *>(*it);
         tw->setFont(tc[hudMode].fontTag);
      }
      if (text)
         showText(text);
   }
   layoutLines();
}

// 0x525f88
void HudMtrTimer::layoutLines()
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
      listCtrl->position.y += tc[hudMode].extra;
      extent.y = listCtrl->extent.y + 6;
   }
}

// 0x526100 (slot 71)
void HudMtrTimer::hudSlot71(int a)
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

// 0x526138 (slot 73)
int HudMtrTimer::hudSlot73()
{
   int r = 7;
   if (mtrState != 2)
      r++;
   return r;
}

// 0x52614c: (re)arms timer slot `slot` for `seconds` (<= 0: switches it off) and tells the clock object with the matching id.
// Parameter order from the frame: Borland fastcall pushes the stack arguments left to right, retail reads the float at [ebp+0xc].
bool hudSetTimer(SimManager *m, int slot, const char *label, float seconds, int countUp)
{
   if (!timers[slot].expired && m->getCurrentTime() < timers[slot].endTime && seconds > 0.0f)
      return false;
   HudTimerSlot *s = &timers[slot];
   if (seconds < 0.0f)
   {
      s->expired = true;
      HudMtrTimer *t = static_cast<HudMtrTimer *>(m->findObject(slot + 0x283));
      if (t)
         t->clearDisplay();
      return true;
   }
   s->expired = false;
   s->endTime = seconds + m->getCurrentTime();
   strcpy(s->label, label);
   s->countUp = (countUp > 0) ? 1 : 0;
   HudMtrTimer *t = static_cast<HudMtrTimer *>(m->findObject(slot + 0x283));
   if (t)
      t->startFromSlot();
   return true;
}

// 0x526248
void HudMtrTimer::startFromSlot()
{
   HudTimerSlot *s = &timers[id - 0x283];
   duration = s->endTime - manager->getCurrentTime();
   if (duration < 0.0f)
   {
      s->expired = true;
      return;
   }
   timerState = s->countUp;
   if (s->countUp == 0)
      curTime = duration + 1.0f + 1e-6f;
   else
      curTime = -1e-6f;
   dirty = true;
   lastTime = manager->getCurrentTime();
   showText(s->label);
   hudSlot66();
   setVisible(true);
}

};
