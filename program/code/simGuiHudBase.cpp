// Reconstruction (retail 1.000), Starsiege-only: the HUD base classes, class run "hudbase" (2026-11-26). Names are GUESSES (0.2-0.3), see include/hudBase_p.h.
// FILE BOUNDS (evidence, hudbase agent): HudBaseCtrl's constructor 0x50c118 (calls ActiveCtrl::ActiveCtrl, vtable 0x6dd4bc, +0x6c = Responder vtable 0x6dd5cc) is the
// first function; the functions before it (0x50b31c-0x50c0xx: HudHintWin and others) belong to the previous file(s). The brief's range starts at 0x50c174 (slot 63);
// this run writes only 0x50c174-0x5134c0 (the constructor 0x50c118 and its nine Responder thunks 0x50c920-0x50c960 are not written: C30).
// Order in retail: HudBaseCtrl 0x50c174-0x50c8bc (twins ActiveCtrl::write 0x50c780 and TextEdit::inspectWrite 0x50c8bc are swapped already), thunks, HudSimpleText 0x50c968-0x50d0dc,
// its thunks 0x50d174-0x50d1b4, then the end block 0x50d1bc-0x50d31c (one 8 B thunk 0x50d1bc to HudBaseCtrl::onMouseDown, then small inline-function copies: Timer reset/elapsed
// users, float getters; not written). File 1 = 0x50c118-0x50d31c. File 2 = SimGui::HudMapView (RTTI 592 B, base Control, vtable 0x6ddba4, ctor 0x50d31c)
// 0x50d31c-0x5134c0: its Vector<Icon> / Vector<Icon *> instance triples (0x5132cc-0x513400, 48/28/152 B each) and five Responder thunks 0x513498-0x5134b8 end it; the HudMtrCtrl file starts
// at 0x5137a4 (0x5134c0-0x5137a4 is another file). The brief's range was therefore TWO files.
// Work state (2026-11-26): HudBaseCtrl and HudSimpleText functions all written (22 of 25 exact; onAdd 0x50c378 92.5% = a reload of [ebx+0x1e4] after `add esp,-8` in the second
// hudSlot63 call, permuter run once, no change; HudSimpleText::hudSlot65 and HudBaseCtrl::getMouseCursorTag read 'DIFF' in port_file only because the twin gaps break its
// placement: funcdiff against the retail address says identical). HudMapView: 16 small functions written, 8 exact (removeIcon, parentResized, clearSelection, fits, isBigger,
// onRightMouseDown/Up, read); NOT matched: write 0x5128d4 (retail keeps `this` in [ebp-4] and the constant 0 for the ten locals in esi; ours the opposite), getMouseCursorTag 0x5120e0
// (switch case order differs: jump table agbcfed against abgcdef), hitKind 0x512390, resetView 0x512078 (array reload), centerMap 0x50e2a4, selectById 0x512348 (retail keeps
// the stack argument in memory), maskAt 0x50e0c8; the other 40 functions of 0x50d31c-0x5134c0 are NOT WORKED.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50c174 (slot 63): the position of the control as a fraction (0..1) of the room left in its parent (the HUD manager 0x28b or the canvas content control)
void HudBaseCtrl::hudSlot63(Point2F s)
{
   hudScale = s;
   if (hudScale.x < 0)
      hudScale.x = 0;
   if (hudScale.x > 1)
      hudScale.x = 1;
   if (hudScale.y < 0)
      hudScale.y = 0;
   if (hudScale.y > 1)
      hudScale.y = 1;
   Control *content = 0;
   if (hudFlag1bc)
      content = dynamic_cast<Control *>(manager->findObject(0x28b));
   else
   {
      if (root)
         content = root->getContentControl();
   }
   if (content)
   {
      Point2I room = content->extent;
      room -= extent;
      position.set((int)(hudScale.x * room.x), (int)(hudScale.y * room.y));
      if (position.x < 0)
         position.x = 0;
      if (position.y < 0)
         position.y = 0;
      if (position.x >= room.x)
         position.x = room.x - 1;
      if (position.y >= room.y)
         position.y = room.y - 1;
      Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
      if (layout && hudInt1e4)
      {
         int t = hudMeterTable[hudInt1e4].type;
         Point2F p = hudScale;
         layout->entry[t].pos = p;
      }
   }
}

// 0x50c348 (slot 62): is the point inside the control (0..extent)?
bool HudBaseCtrl::hudSlot62(Point2I pt)
{
   if (pt.x < 0 || pt.x > extent.x || pt.y < 0 || pt.y > extent.y)
      return false;
   return true;
}

// 0x50c378 (slot 13)
bool HudBaseCtrl::onAdd()
{
   if (!Parent::onAdd())
      return false;
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (layout && hudInt1e4)
   {
      int t = hudMeterTable[hudInt1e4].type;
      hudSlot63(layout->entry[t].pos);
   }
   else
      hudSlot63(hudScale);
   hudSlot65(hudCanvasLarge(manager));
   if (layout && hudInt1e4)
   {
      int t = hudMeterTable[hudInt1e4].type;
      hudSlot63(layout->entry[t].pos);
   }
   else
      hudSlot63(hudScale);
   return true;
}

// 0x50c484 (slot 14)
void HudBaseCtrl::onRemove()
{
   Parent::onRemove();
   if (root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

// 0x50c4a8 (slot 32)
void HudBaseCtrl::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Parent::resize(newPosition, newExtent);
   hudSlot65(hudCanvasLarge(manager));
   hudSlot63(hudScale);
}

// 0x50c4e8 (slot 64)
void HudBaseCtrl::hudSlot64(bool b)
{
   hudFlag1d0 = false;
   hudFlag1c8 = b;
   if (!hudFlag1c8 && root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

// 0x50c528 (slot 54)
void HudBaseCtrl::onMouseDown(const Event &event)
{
   if (!hudFlag1c8 || !hudSlot62(globalToLocalCoord(event.ptMouse)))
   {
      hudFlag1d0 = false;
      Parent::onMouseDown(event);
      return;
   }
   root->mouseLock(this);
   hudFlag1d0 = true;
   dragStart = event.ptMouse;
   dragScale = hudScale;
}

// 0x50c5a8 (slot 55)
void HudBaseCtrl::onMouseUp(const Event &event)
{
   if (!hudFlag1d0)
   {
      Parent::onMouseUp(event);
      return;
   }
   if (this == root->getMouseLockedControl())
      root->mouseUnlock();
   hudFlag1d0 = false;
}

// 0x50c5dc (slot 56): a drag moves the control by the mouse travel as a fraction of the room
void HudBaseCtrl::onMouseDragged(const Event &event)
{
   if (!hudFlag1d0)
   {
      Parent::onMouseUp(event);   // retail calls 0x5bcd40 = ActiveCtrl::onMouseUp here (name by address; ActiveCtrl has no separate onMouseDragged there)
      return;
   }
   Point2I delta = event.ptMouse;
   delta -= dragStart;
   Control *content;
   if (hudFlag1bc)
      content = dynamic_cast<Control *>(manager->findObject(0x28b));
   else
      content = root->getContentControl();
   Point2I room = content->extent;
   room -= extent;
   Point2F d(delta.x / (float) room.x, delta.y / (float) room.y);
   Point2F n(dragScale.x + d.x, dragScale.y + d.y);
   hudSlot63(n);
}

// 0x50c700 (slot 65)
void HudBaseCtrl::hudSlot65(int m)
{
   hudMode = m;
}

// 0x50c708 (slot 40)
Int32 HudBaseCtrl::getMouseCursorTag()
{
   Point2I mouse = root->getCursorPos();
   if (hudFlag1d0)
      return 0x224da;
   if (hudFlag1c8)
   {
      if (hudSlot62(globalToLocalCoord(mouse)))
         return 0x224dc;
   }
   return 0;
}

// [twin] 0x50c780 (slot 1, write): swapped as the twin recon/twins/int/code/ActiveCtrl_50c780.cpp (HudBaseCtrl::write: hudInt1e4, then the bool hudFlag1c8, ActiveCtrl::write); not written here.

// 0x50c7dc (slot 0)
Persistent::Base::Error HudBaseCtrl::read(StreamIO &sio, int a, int b)
{
   sio.read(&hudInt1e4);
   sio.read(&hudFlag1c8);
   return Parent::read(sio, a, b);
}

// 0x50c850 (slot 11): ids 400046 (meter index, 0..0x11) and 400047 (the draggable flag); GUESS names
void HudBaseCtrl::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(400046, hudInt1e4);
   insp->read(400047, hudFlag1c8);
   if (hudInt1e4 >= 0x12)
      hudInt1e4 = 0;
}

// [twin] 0x50c8bc (slot 12, inspectWrite): swapped as the twin recon/twins/int/code/TextEdit_50c8bc.cpp; not written here.

// ---- HudSimpleText (retail 0x50c968 constructor, vtable 0x6dd61c; the constructor and the thunks 0x50c920-0x50c960 are not written here) ----

// 0x50c9f8 (slot 65): the control takes the size of its set `m`
void HudSimpleText::hudSlot65(int m)
{
   HudBaseCtrl::hudSlot65(m);
   extent = sets[hudMode].size;
   hudSlot63(hudScale);
}

// 0x50ca4c (slot 13)
bool HudSimpleText::onAdd()
{
   if (!HudBaseCtrl::onAdd())
      return false;
   loadSets();
   setTitle(titleTag);
   return true;
}

// 0x50ca78 (GUESS 0.3): load the two fonts and the two bitmaps of the sets by tag
void HudSimpleText::loadSets()
{
   if (sets[0].fontTag)
      sets[0].font = SimResource::loadByTag(manager, sets[0].fontTag, true);
   if (sets[0].bitmapTag)
      sets[0].bitmap = SimResource::loadByTag(manager, sets[0].bitmapTag, true);
   if (sets[1].fontTag)
      sets[1].font = SimResource::loadByTag(manager, sets[1].fontTag, true);
   if (sets[1].bitmapTag)
      sets[1].bitmap = SimResource::loadByTag(manager, sets[1].bitmapTag, true);
}

// 0x50cb48 (GUESS 0.3): a literal text
void HudSimpleText::setText(const char *s)
{
   titleTag = 0;
   text[0] = 0;
   if (s)
      strncpy(text, s, 0x4f);
}

// 0x50cb70 (GUESS 0.3): the text from a string tag
void HudSimpleText::setTitle(Int32 tag)
{
   titleTag = tag;
   text[0] = 0;
   if (titleTag)
   {
      const char *s = SimTagDictionary::getString(manager, titleTag);
      if (s)
         strncpy(text, s, 0x4f);
   }
}

// 0x50cbac (Responder override, slot 66): a click sound when the control is active
void HudSimpleText::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}

// 0x50cbe4 (GUESS 0.3): measure the text in both sets
void HudSimpleText::update()
{
   if ((bool) sets[0].font)
   {
      if ((bool) sets[1].font)
      {
         sets[0].size.x = sets[0].font->getStrWidth(text);
         sets[0].size.y = sets[0].font->getHeight() + 2;
         sets[1].size.x = sets[1].font->getStrWidth(text);
         sets[1].size.y = sets[1].font->getHeight() + 2;
         hudSlot65(hudMode);
      }
   }
}

// 0x50ccac (slot 1)
Persistent::Base::Error HudSimpleText::write(StreamIO &sio, int a, int b)
{
   for (int i = 0; i < 2; i++)
   {
      Int32 v0 = sets[i].fontTag;
      sio.write(4, &v0);
      Int32 v1 = sets[i].bitmapTag;
      sio.write(4, &v1);
      Int32 v2 = sets[i].setInt;
      sio.write(4, &v2);
      sio.write(8, &sets[i].size);
   }
   Int32 t = titleTag;
   sio.write(4, &t);
   return HudBaseCtrl::write(sio, a, b);
}

// 0x50cd70 (slot 0)
Persistent::Base::Error HudSimpleText::read(StreamIO &sio, int a, int b)
{
   for (int i = 0; i < 2; i++)
   {
      sio.read(&sets[i].fontTag);
      sio.read(&sets[i].bitmapTag);
      sio.read(&sets[i].setInt);
      sio.read(8, &sets[i].size);
   }
   sio.read(&titleTag);
   return HudBaseCtrl::read(sio, a, b);
}

// 0x50ce3c (slot 11)
void HudSimpleText::inspectRead(Inspect *insp)
{
   HudBaseCtrl::inspectRead(insp);
   insp->read(IDITG_TEXT_TAG, NULL, NULL, NULL, titleTag);
   for (int i = 0; i < 2; i++)
   {
      insp->readDivider();
      int des = 400020;
      if (i == 0)
         des--;
      insp->read(des);
      insp->read(IDITG_FONTNAME_TAG, NULL, NULL, NULL, sets[i].fontTag);
      insp->read(IDITG_HL_FONTNAME_TAT, NULL, NULL, NULL, sets[i].bitmapTag);
      insp->read(IDITG_TEXT_V_POS_DELTA, sets[i].setInt);
      insp->read(IDITG_EXTENT_DIM, sets[i].size);
   }
   loadSets();
   setTitle(titleTag);
}

// 0x50cf88 (slot 12)
void HudSimpleText::inspectWrite(Inspect *insp)
{
   HudBaseCtrl::inspectWrite(insp);
   insp->write(IDITG_TEXT_TAG, false, 130000, 139999, titleTag);
   for (int i = 0; i < 2; i++)
   {
      insp->writeDivider();
      int des = 400020;
      if (i == 0)
         des--;
      insp->write(des);
      insp->write(IDITG_FONTNAME_TAG, true, 150000, 159999, sets[i].fontTag);
      insp->write(IDITG_HL_FONTNAME_TAT, true, 150000, 159999, sets[i].bitmapTag);
      insp->write(IDITG_TEXT_V_POS_DELTA, sets[i].setInt);
      insp->write(IDITG_EXTENT_DIM, sets[i].size);
   }
}

// 0x50d0dc (slot 30)
void HudSimpleText::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if ((bool) sets[0].font)
   {
      if ((bool) sets[1].font)
         sfc->drawText_p(sets[hudMode].font, &offset, text);
   }
}


// ---- HudMapView (retail 0x50d31c constructor; the functions below are small ones; the constructor, vtable and thunks are not written here) ----

// 0x50dc80 (GUESS 0.3): remove the icon with this id
void HudMapView::removeIcon(Int32 id)
{
   for (int i = 0; i < icons.size(); i++)
   {
      if (icons[i].id == id)
      {
         icons.erase(i);
         return;
      }
   }
}

// 0x50e0c8 (GUESS 0.2): is the bit set at (x, y) of a mask rotated by rot (0..3)?
bool HudMapView::maskAt(HudMapMask *m, int rot, int x, int y)
{
   if (x < 0 || y < 0 || x >= m->width || y >= m->height)
      return false;
   if (rot == 1)
      x = (m->width - x) + y * m->stride - 1;
   else if (rot == 2)
      x = (m->height - y - 1) * m->stride + x;
   else if (rot == 3)
      x = (m->width - x) + (m->height - y - 1) * m->stride - 1;
   else
      x = y * m->stride + x;
   return m->bits[x] != 0;
}

// 0x50e29c (slot 34)
void HudMapView::parentResized(const Point2I &oldParentExtent, const Point2I &newParentExtent)
{
   dirty = true;
}

// 0x50e410 (GUESS 0.2)
void HudMapView::clearSelection()
{
   selIcon = 0;
}

// 0x50fb7c (GUESS 0.2): does a rectangle at pos of this size lie inside the control?
bool HudMapView::fits(Point2I size, Point2I pos)
{
   if (size.x < 0 || size.y < 0)
      return false;
   if (size.x + pos.x > extent.x || size.y + pos.y > extent.y)
      return false;
   return true;
}

// 0x512078 (GUESS 0.2): reset the view: centre on the first icon without a type 0x4c
void HudMapView::resetView()
{
   mapCenter.set(512.0f, 512.0f);
   for (int i = 0; i < icons.size(); i++)
   {
      if (icons[i].int4c == 0)
      {
         HudMapIcon *ic = &icons[i];
         mapCenter.x = ic->x;
         mapCenter.y = ic->y;
         break;
      }
   }
   centerMap();
   dirty = true;
}

// 0x512190 (GUESS 0.2)
bool HudMapView::isBigger()
{
   if (parent->extent.x < extent.x)
      return true;
   if (parent->extent.y < extent.y)
      return true;
   return false;
}

// 0x512348 (GUESS 0.3)
void HudMapView::selectById(int unusedA, int unusedB, Int32 id)
{
   selIcon = 0;
   for (int i = 0; i < icons.size(); i++)
   {
      if (icons[i].id == id)
      {
         selIcon = &icons[i];
         return;
      }
   }
}

// [separate file] 0x51201c HudMapView::onRemove is in simGuiHudBase_m8.cpp (it needs console.h: the Vector<const char*> communals)

// 0x512714 (slot 52)
void HudMapView::onRightMouseDown(const Event &event)
{
   dragging = false;
   if (flag204 || !isBigger())
   {
      Responder::onRightMouseDown(event);
      return;
   }
   root->mouseLock(this);
   dragging = true;
   dragStart = event.ptMouse;
}

// 0x51276c (slot 53)
void HudMapView::onRightMouseUp(const Event &event)
{
   dragging = false;
   if (flag204)
   {
      Responder::onRightMouseUp(event);
      return;
   }
   if (this == root->getMouseLockedControl())
      root->mouseUnlock();
}

// 0x5128d4 (slot 1): ten zero dwords (members removed from the persistent form), then Control::write
Persistent::Base::Error HudMapView::write(StreamIO &sio, int a, int b)
{
   Int32 v0 = 0;
   sio.write(4, &v0);
   Int32 v1 = 0;
   sio.write(4, &v1);
   Int32 v2 = 0;
   sio.write(4, &v2);
   Int32 v3 = 0;
   sio.write(4, &v3);
   Int32 v4 = 0;
   sio.write(4, &v4);
   Int32 v5 = 0;
   sio.write(4, &v5);
   Int32 v6 = 0;
   sio.write(4, &v6);
   Int32 v7 = 0;
   sio.write(4, &v7);
   Int32 v8 = 0;
   sio.write(4, &v8);
   Int32 v9 = 0;
   sio.write(4, &v9);
   return Parent::write(sio, a, b);
}

// 0x5129b8 (slot 0): ten dwords read and dropped, then Control::read
Persistent::Base::Error HudMapView::read(StreamIO &sio, int a, int b)
{
   Int32 v;
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   sio.read(4, &v);
   return Parent::read(sio, a, b);
}


// 0x5120e0 (slot 40): the cursor over the map
Int32 HudMapView::getMouseCursorTag()
{
   if (dragging)
      return 0x224da;
   switch (hitKind())
   {
   case 0:
      return 0x224d6;
   default:
      return 0x224d6;
   case 2:
      break;
   case 3:
      return 0x224e3;
   case 4:
      return 0x224e2;
   case 5:
      return 0x224e1;
   case 6:
      return 0x224e0;
   }
   int k = selIcon->kind;
   if (k == 1)
      return 0x224e5;
   if (k == 2)
      return 0x224e4;
   if (k == 4)
      return 0x224e6;
   if (k == 8)
      return 0x224e7;
   return 0x224e7;
}

// 0x512390 (GUESS 0.2): what the mouse is over, as a code 0..7 (0 nothing, 1 a type-5 icon, 2 own selection, 3..6 the selection against the icon, 7 no icon)
Int32 HudMapView::hitKind()
{
   if (selIcon == 0 && hoverIcon != 0)
   {
      if (hoverIcon->int4c == 5)
         return 1;
      return 0;
   }
   if (selIcon == 0)
      return 7;
   if (selIcon->int4c == 0)
      return 2;
   HudMapIcon *h = hoverIcon;
   if (h == 0 || (h->flags & 0x80000) != 0)
      return 3;
   unsigned char hk = h->kind;
   unsigned char sk = selIcon->kind;
   bool hit;
   if (sk == 0 || hk == 0)
      hit = false;
   else
      hit = (mapKindMask[mapKindIndex(sk)] & hk) != 0;
   if (hit)
      return 6;
   if (hoverIcon->int4c == 0)
      return 4;
   return 5;
}


// 0x50e2a4 (GUESS 0.2): put the map centre in the middle of the parent
void HudMapView::centerMap()
{
   Point2F c = mapCenter;
   Point2I o((int)(c.x * pixelsPerUnit), (int)(c.y * pixelsPerUnit));
   Point2I t = o + position;
   Point2I d = t - position;
   position = (parent->extent / 2) - d;
}

}
