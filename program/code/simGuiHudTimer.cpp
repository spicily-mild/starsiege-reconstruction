// Reconstruction (retail 1.000, Starsiege-only; work draft). SimGui::HudMtrTimer, a countdown/count-up clock label of the HUD, retail
// 0x525bac-0x526708 (+ the three-slot timer array in BSS). File bounds guess: the same 1999 file as HudMtrChatRecieve and
// HudMtrSelectPopUp (one _DATA zone 0x6ded90-0x6df218, split_map_data.csv). NOT written: the constructor, the destructor (0x525ccc), onAdd
// (0x525d5c), 0x525e8c, 0x526310 and 0x526710 (literals "%s%d", "00:00", ":0%i", ... in the shared _DATA; they cannot be a partial file).
// Names are GUESSES (0.2-0.3), see simGuiHud2.h. The slot array (0x10c B each) is the file's static; written as a static array here.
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

// 0x526428 (slot 43)
void HudMtrTimer::onPreRender()
{
   if (timerState == 3)
   {
      if (hudFlag1c8)
         hudSlot66();
      else
         hudSlot67();
   }
   updateClock();
}

// 0x52645c (slot 30)
void HudMtrTimer::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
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
      Point2I p1;
      p1 = r.upperL;
      Point2I p2(p1.x, r.lowerR.y);
      Point2I p3;
      p3 = r.lowerR;
      Point2I p4(r.lowerR.x, p1.y);
      sfc->drawLine2d(&p1, &p2, 0xf6);
      sfc->drawLine2d(&p2, &p3, 0xf6);
      sfc->drawLine2d(&p3, &p4, 0xf6);
      sfc->drawLine2d(&p4, &p1, 0xf6);
      Control *first = static_cast<Control *>(*listCtrl->begin());
      p1.y += first->extent.y + 3;
      p4.y += first->extent.y + 3;
      sfc->drawLine2d(&p1, &p4, 0xf6);
      renderChildControls(sfc, offset, updateRect);
   }
}

// 0x5265fc
int HudMtrTimer::addLine(int y)
{
   TextWrap *tw = new TextWrap;
   manager->addObject(tw);
   tw->setFont(tc[hudMode].fontTag);
   tw->setLineSpacing(0);
   tw->alignment = TextWrap::CenterJustify;
   tw->extent.y = tw->getMinYExtent();
   tw->position.set(0, y);
   listCtrl->addObject(tw);
   y += tw->extent.y;
   return y;
}

// 0x5266ec
TextWrap *HudMtrTimer::lineAt(int n)
{
   Control::iterator it = listCtrl->begin();
   while (n-- != 0)
      it++;
   return static_cast<TextWrap *>(*it);
}

// 0x526708
SimObject *HudMtrTimer::nextChild(Control::iterator *it)
{
   return *(*it)++;
}

};
