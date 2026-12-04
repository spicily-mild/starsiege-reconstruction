// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTickerControl, 0x4dee88-0x4dfb6c (a scrolling message ticker: queued
// event messages with an icon, wrapped text, a bitmap frame). Layout and names: tickerCtrl_p.h (all member and helper names GUESSES).
// Bounds (evidence): the file starts at the GuiTickerControl constructor 0x4dee88 (the only user of vtable 0x6d70c4); before it the
// previous GUI file ends with its Responder thunks 0x4ded54-0x4ded8c and its inline virtuals/float literals up to 0x4dee48. It ends with
// the nine 8-byte Responder thunks 0x4dfb24-0x4dfb64 (the GUI file-end marker); 0x4dfb6c is the GuiTitleWin constructor (the next
// 1999 file, simGuiTicker_p1.cpp). Template instances Vector<TickerEntry*> (dtor 0x4dfa40, ctor 0x4dfa70, resize 0x4dfa8c) sit at the
// end of this file's code before the thunks. Data: the 16 icon tags 0x6d7068-0x6d70a7, then ".sae" ".dtb" ".dtf", then the vtable 0x6d70c4.
// The retail range 0x4deb1c-0x4e101c in the brief covers this file and the next one.
#include "tickerCtrl_p.h"
#include "SaveGame.h"
#include "guiScanXList.h"
#include "inspect.h"
#include <windows.h>

extern void makeFileName(int id, char *out);   // 0x553650 (SaveGame.cpp; here it formats the entry's id)

namespace SimGui
{

// 0x6d7068: the sixteen icon bitmap tags (the data of this file, in front of the default-argument literals)
static const Int32 tickerIconTags[16] =
{
   0x2713e, 0x27140, 0x2713c, 0x27196, 0x27198, 0x2719a, 0x2719c, 0x2719e,
   0x271a0, 0x271a2, 0x271aa, 0x271ac, 0x271ae, 0x271b0, 0x271b3, 0x271b5
};

// 0x4dee88
GuiTickerControl::GuiTickerControl()
{
   active = true;
   onSelectedCursorTag = 0x224d6;
}

// 0x4deef8 (slot 7)
GuiTickerControl::~GuiTickerControl()
{
}

// 0x4def94 (slot 13)
bool GuiTickerControl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadBitmaps();
   lastTick = GetTickCount();
   scrollY = 0;
   return true;
}

// 0x4defc4 (slot 14)
void GuiTickerControl::onRemove()
{
   for (int i = 0; i < entries.size(); i++)
   {
      delete entries[i];
   }
   entries.clear();
   Parent::onRemove();
}

// 0x4df7f4
void GuiTickerControl::loadBitmaps()
{
   for (int i = 1; i < 17; i++)
   {
      icons[i] = SimResource::loadByTag(manager, tickerIconTags[i - 1], true);
      icons[i]->attribute |= 1;
   }
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   font = SimResource::loadByTag(manager, 0x251e9, true);
}

// 0x4df01c (slot 44): queue the scan-log entries whose id lies in the campaign's current range (GuiScanXList::onWake's counterpart)
void GuiTickerControl::onWake()
{
   int idx = 0;
   int low = gSaveGame.campaign->intfe74;
   int high = gSaveGame.campaign->curDate;
   for (ScanXEntry **p = scanXEntries.begin(); idx < scanXEntries.size(); p++)
   {
      if ((*p)->date >= low)
         break;
      idx++;
   }
   while (idx < scanXEntries.size())
   {
      if (scanXEntries[idx]->date > high)
         break;
      TickerEntry *e = new TickerEntry;
      switch (scanXEntries[idx]->type)
      {
         case 0x1fe2b: e->icon = 1; break;
         case 0x1fe2c: e->icon = 2; break;
         case 0x1fe2d: e->icon = 3; break;
         case 0x1ffb8: e->icon = 4; break;
         case 0x1ffb9: e->icon = 5; break;
         case 0x1ffba: e->icon = 6; break;
         case 0x1ffbb: e->icon = 7; break;
         case 0x1ffbc: e->icon = 8; break;
         case 0x1ffbd: e->icon = 9; break;
         case 0x1ffbe: e->icon = 10; break;
         case 0x1fee3: e->icon = 11; break;
         case 0x1ffbf: e->icon = 12; break;
         case 0x1ffc0: e->icon = 13; break;
         case 0x1ffc1: e->icon = 14; break;
         case 0x1ff2d: e->icon = 15; break;
         case 0x1ff2e: e->icon = 16; break;
         default: e->icon = 0; break;
      }
      e->id = scanXEntries[idx]->date;
      e->text = scanXEntries[idx]->shortTxt;
      wrapText(font, e->text, extent.x - 0x23, e->starts, e->lens);
      e->height = (font->getHeight() * (e->starts.size() + 1)) + 8;
      if (e->icon != 0 && e->height < icons[e->icon]->getHeight() + 8)
         e->height = icons[e->icon]->getHeight() + 8;
      entries.push_back(e);
      idx++;
   }
}

// 0x4df2a0 (slot 43)
void GuiTickerControl::onPreRender()
{
   if (entries.empty())
      return;
   Int32 elapsed = GetTickCount();
   elapsed -= lastTick;
   Int32 steps = elapsed / 70;
   if (steps != 0)
   {
      setUpdate();
      Int32 adv = steps * 70;
      scrollY -= steps;
      lastTick += adv;
      Int32 h = entries[0]->height;
      if (h < -scrollY)
      {
         scrollY += h;
         TickerEntry *e = entries[0];
         entries.erase(0);
         entries.push_back(e);
      }
   }
}

// 0x4df370 (slot 30)
void GuiTickerControl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   renderEntries(sfc, offset);
   renderFrame(sfc, offset);
}

// 0x4df3b4
void GuiTickerControl::renderEntries(GFXSurface *sfc, Point2I offset)
{
   if (entries.empty())
      return;
   Int32 y = scrollY + 3;
   Int32 idx = 0;
   while (y < extent.y)
   {
      Point2I p(offset.x + 4, offset.y + y);
      TickerEntry *e = entries[idx];
      if (e->icon != 0)
         sfc->drawBitmap2d(icons[e->icon], &p, GFX_FLIP_NONE);
      p.x += 0x1b;
      p.y += -5;
      char buf[256];
      makeFileName(e->id, buf);
      sfc->drawText_p(font, &p, buf);
      p.y += font->getHeight();
      for (int i = 0; i < e->starts.size(); i++)
      {
         strncpy(buf, e->text + e->starts[i], e->lens[i]);
         buf[e->lens[i]] = 0;
         sfc->drawText_p(font, &p, buf);
         p.y += font->getHeight();
      }
      y += e->height;
      idx++;
      if (entries.size() <= idx)
         idx = 0;
   }
}

// 0x4df568
void GuiTickerControl::renderFrame(GFXSurface *sfc, Point2I offset)
{
   if (static_cast<Responder *>(this) == root->getFirstResponder())
   {
      if (bool(frame))
      {
         // the same corner/edge drawing as GuiScanXList::drawSelection (0x507844), inline here
         Int32 ry;
         RectI r(offset, Point2I(offset.x + extent.x, ry = offset.y + extent.y));
         sfc->drawBitmap2d(frame, &r.upperL, GFX_FLIP_NONE);
         Point2I p2;
         p2.x = r.upperL.x;
         p2.y = r.lowerR.y - frame->height;
         sfc->drawBitmap2d(frame, &p2, GFX_FLIP_Y);
         Point2I p3;
         p3.x = r.lowerR.x - frame->width;
         p3.y = r.upperL.y;
         sfc->drawBitmap2d(frame, &p3, GFX_FLIP_X);
         Point2I p4;
         p4.x = r.lowerR.x - frame->width;
         p4.y = r.lowerR.y - frame->height;
         sfc->drawBitmap2d(frame, &p4, GFX_FLIP_XY);
         RectI left;
         left.upperL.set(r.upperL.x, frame->height + r.upperL.y);
         left.lowerR.set(r.upperL.x + 1, r.lowerR.y - frame->height);
         sfc->drawRect2d(&left, 0xec);
         RectI right;
         right.upperL.set(r.lowerR.x - 1, frame->height + r.upperL.y);
         right.lowerR.set(r.lowerR.x - 2, r.lowerR.y - frame->height);
         sfc->drawRect2d(&right, 0xec);
         Point2I a(frame->width + r.upperL.x, r.upperL.y);
         Point2I b(r.lowerR.x - frame->width, r.upperL.y);
         sfc->drawLine2d(&a, &b, 0xec);
         Point2I c(frame->width + r.upperL.x, r.lowerR.y - 1);
         Int32 yy = r.lowerR.y - 1;
         Point2I d(r.lowerR.x - frame->width, yy);
         sfc->drawLine2d(&c, &d, 0xec);
      }
   }
}

// 0x4df8b8 (slot 0)
Persistent::Base::Error GuiTickerControl::read( StreamIO &sio, int version, int user )
{
   Int32 dummy;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   return Parent::read(sio, version, user);
}

// 0x4df968 (slot 1)
Persistent::Base::Error GuiTickerControl::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   return Parent::write(sio, version, user);
}

// IMPLEMENT_PERSISTENT(GuiTickerControl);   // retail 1.000: emitted by guiPersTags.cpp (IMPLEMENT_PERSISTENT_TAG, 0x4c598c..), not here (166th)

};
