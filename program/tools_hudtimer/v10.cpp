// Reconstruction (retail 1.000, Starsiege-only; hudtimer run 2026-11-26). The whole 1999 file of SimGui::HudMtrTimer, a countdown/count-up clock label of
// the HUD, retail text 0x525ab8-0x526c9c: the copy of the Axis/Timer helper set 0x525ab8-0x525bac (StopWatch-like inlines, Timer::reset/getElapsed callers,
// getters; NOT written, the delinker keeps it from retail, as in hudManager.cpp / esNavMarker.cpp), the HudMtrTimer functions 0x525bac-0x526710, then
// HudTimerEvent pack/unpack (0x5269b0/0x526a34) and the compiler end block 0x526b28-0x526c9c (static initialiser: the three-slot timer array
// at BSS 0x72b464 (element constructor 0x526ba4 = HudTimerSlot() { expired = true; }), HudTimerEvent::t (0x6df10c, tag 0x46a), the static destructor
// 0x526b90, create/dump/initFields 0x526c18-0x526c98). Data 0x6df10c-0x6df218: ".sae .dtb .dtf", "%s%d", "00:00" x2 (not merged), ":0%i" ":%i" "0%i:%i%i" "%i:%i%i", "%8d %s\n".
// Names are GUESSES (0.2-0.3), see simGuiHud2.h. HudTimerEvent is declared here (it was simGuiHudTimerEvent.h of the partial file simGuiHudTimerEvent.cpp, which
// this file replaces) with the inline constructor the retail create (0x526c18) shows: type 0x46a, slot 7, label[0] = 0.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include <string.h>
#include <stdio.h>
#include "simBase.h"
#include "bitstream.h"
#include "simTagDictionary.h"
#include "simAction.h"   // ".sae": retail 0x6df1ac, first literal of the file's _DATA (default argument)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

// HudTimerEvent (was simGuiHudTimerEvent.h). Retail RTTI: 300 B (0x12c), base SimEvent (0x20 B), vtable 0x6cca1c (10 slots), persistent tag 0x46a
// (TaggedClass<HudTimerEvent> 0x6df10c). Members from pack/unpack; names GUESSES (0.3). Constructor from the retail create 0x526c18.
class HudTimerEvent : public SimEvent
{
public:
   int slot;                  // +0x20 (0..2: which timer, 3 bits; the constructor stores 7)
   char label[0x100];         // +0x24 (the text shown next to the clock)
   float seconds;             // +0x124 (< 0: switch the timer off; sent in quarter seconds, 14 bits, only when > 0)
   int countUp;               // +0x128 (1: count up)

   HudTimerEvent() { type = 0x46a; slot = 7; label[0] = 0; }
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);

   DECLARE_PERSISTENT(HudTimerEvent);
};

namespace SimGui
{

// BSS 0x72b464. Retail has an element constructor 0x526ba4 (mov byte [eax], 1; ret) called through the vector initialiser 0x6b01ec by the static
// initialiser 0x526b28. It belongs in HudTimerSlot (simGuiHud2.h), but that header is edited by two agents at once (a first edit was lost), so the
// constructor sits in a local derived struct of the same size (hudtimer 2026-11-26; the lead may move it into the header: `HudTimerSlot() { expired = true; }`).
struct HudTimerSlotInit : HudTimerSlot
{
   HudTimerSlotInit() { expired = true; }
};
static HudTimerSlotInit timers[3];

// 0x525bac
HudMtrTimer::HudMtrTimer()
{
   mtrFlag1ea = true;
   setIds.clear();
   setIds.push_back(8);
   setIds.push_back(7);
   listCtrl = 0;
   tc[0].fontTag = 0x24a48;
   tc[0].extra = 0;
   tc[0].size.set(0xa0, 0);
   tc[1].fontTag = 0x24a49;
   tc[1].extra = 0;
   tc[1].size.set(0xd2, 0);
   timerState = 3;
   curTime = -1.0f;
   text = 0;
   textWidth = 0;
   dirty = false;
}

// 0x525ccc (slot 0)
HudMtrTimer::~HudMtrTimer()
{
   if (text)
      delete[] text;
}

// 0x525d5c (slot 13)
bool HudMtrTimer::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   int slot = hudInt1e4 - 0xd;
   int id = slot + 0x283;
   manager->assignId(this, id);
   sprintf(label, "%s%d", SimTagDictionary::getString(0x20056), slot + 1);
   listCtrl = new Control;
   manager->addObject(listCtrl);
   addObject(listCtrl);
   listCtrl->setStable(true);
   int y = 0;
   y = addLine(y);
   y += 4;
   int y2;
   Control *lc = listCtrl;
   y2 = addLine(y);
   lc->extent.y = y2;
   y2 += 6;
   extent.y = y2;
   clearDisplay();
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   hudSlot67();
   if (timers[slot].expired == false)
      startFromSlot();
   return true;
}

// 0x525e8c (GUESS 0.3)
void HudMtrTimer::clearDisplay()
{
   showText(label);
   lineAt(1)->setText("00:00");
   timerState = 3;
   curTime = -1.0f;
}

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

// 0x526310 (GUESS 0.3): copies the label, sizes the two lines to the wider of it and "00:00"
void HudMtrTimer::showText(const char *s)
{
   char *old = text;
   char *p = new char[strlen(s) + 1];
   text = p;
   strcpy(p, s);
   Control::iterator it = listCtrl->begin();
   TextWrap *l0 = static_cast<TextWrap *>(nextChild(&it));
   textWidth = font->getStrWidth(text);
   int w = font->getStrWidth("00:00");
   textWidth = max(textWidth, w);
   textWidth += 4;
   l0->extent.x = textWidth;
   l0->setText(text);
   TextWrap *l1 = static_cast<TextWrap *>(nextChild(&it));
   l1->extent.x = textWidth;
   listCtrl->extent.x = textWidth;
   extent.x = textWidth + 6;
   if (old)
      delete[] old;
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

// 0x526710 (GUESS 0.3): advances the clock and rewrites the second line when the shown second changes
void HudMtrTimer::updateClock()
{
   float prev = curTime;
   float dt = manager->getCurrentTime() - lastTime;
   lastTime = manager->getCurrentTime();
   switch (timerState)
   {
      case 2:
         curTime += dt;
         if (hudFlag1c8)
            return;
         if (curTime > 3.0f)
         {
            clearDisplay();
            hudSlot67();
            return;
         }
         setVisible(((int) (curTime * 2.0f) % 2) == 1);
         return;
      case 1:
         curTime += dt;
         if (curTime > duration)
         {
            curTime = duration;
            timerState = 2;
         }
         break;
      case 0:
         curTime -= dt;
         if (curTime < 1.0f)
         {
            curTime = 0;
            timerState = 2;
         }
         break;
      case 3:
         return;
   }
   int now = (int) curTime;
   curTime = (timerState == 2) ? 0.0f : curTime;
   if (now != (int) prev || dirty)
   {
      dirty = false;
      TextWrap *line = lineAt(1);
      char buf[64];
      if (duration < 60.0f)
      {
         if ((float) now < 10.0f)
            sprintf(buf, ":0%i", now);
         else
            sprintf(buf, ":%i", now);
      }
      else if (now < 600)
         sprintf(buf, "0%i:%i%i", now / 60, (now % 60) / 10, now % 10);
      else
         sprintf(buf, "%i:%i%i", now / 60, (now % 60) / 10, now % 10);
      line->setText(buf);
   }
}


};

Persistent::TaggedClass<HudTimerEvent> HudTimerEvent::t(0x46a);   // 0x6df10c

// 0x5269b0 (slot 6)
void HudTimerEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->writeInt(slot, 3);
   bs->writeString(label);
   if (bs->writeFlag(seconds > 0.0f))
      bs->writeInt((int) (seconds * 4.0f), 14);
   bs->writeFlag(countUp == 1);
}

// 0x526a34 (slot 7)
void HudTimerEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   slot = bs->readInt(3);
   bs->readString(label);
   if (bs->readFlag())
      seconds = (float) bs->readInt(14) * 0.25f;
   else
      seconds = -1.0f;
   countUp = bs->readFlag() ? 1 : 0;
   address.set(0x275, 0);
}
