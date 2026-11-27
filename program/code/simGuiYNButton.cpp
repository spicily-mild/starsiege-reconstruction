// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiYNButton, a two-half "yes / no" toggle button. Layout and names:
// guiYNButton_p.h (names GUESSES, confidence 0.2-0.4).
// Bounds (evidence): the file starts at the GuiYNButton constructor 0x4db344 (the only user of vtable 0x6d6774); before it ends a function
// 0x4db158-0x4db343 of another file (a 28 B + 52 B + body group, the same shape repeats at 0x4da688, 0x4da8fc, 0x4dadbc, 0x4db108). It ends
// with the ten 8-byte Responder thunks 0x4dbfd0-0x4dc018 (the GUI file-end marker: add eax,-0x6c / jmp), then the swapped
// simGuiCombo_p1.cpp at 0x4dc020. Data: ".sae" 0x6d675c (simAction.h default-argument literal, after the previous file's Responder vtable),
// the two inspect filters "*" 0x6d6761 / 0x6d6763, the RTTI block and vtable 0x6d6774, the Responder vtable 0x6d6888-0x6d68cb; the next
// file's ".sae.dtb.dtf" follows at 0x6d68cc.
#include "guiYNButton_p.h"

namespace SimGui
{

// 0x4db344
GuiYNButton::GuiYNButton()
{
   onSelectedCursorTag = 0x224d6;
   active = true;
   yesMessage = 0;
   noMessage = 0;
   yes = true;
}

// 0x4db394 (slot 52): the message of the selected half
void GuiYNButton::onAction()
{
   if (active)
      onMessage(this, yes ? yesMessage : noMessage);
}

// 0x4db3c4 (slot 66, Responder onMouseEnter): the click sound of an active button (as GuiButton)
void GuiYNButton::onMouseEnter(const Event &event)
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

// 0x4db3fc (slot 54): a click selects the half under the mouse
void GuiYNButton::onMouseDown(const Event &event)
{
   if (!active)
      Parent::onMouseDown(event);
   else
   {
      root->mouseLock(this);
      root->makeFirstResponder(this);
      stateDepressed = true;
      Point2I pt = globalToLocalCoord(event.ptMouse);
      yes = pt.x <= (extent.x >> 1);
   }
}

// 0x4db464 (slot 59): Return toggles the selection
void GuiYNButton::onKeyDown(const Event &event)
{
   if (!active || event.diKeyCode != DIK_RETURN)
   {
      Parent::onKeyDown(event);
      return;
   }
   if (root->getMouseLockedControl() != this)
   {
      yes = !yes;
      stateDepressed = true;
   }
}

// 0x4db4a8 (slot 30)
void GuiYNButton::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   if (bool(hFont) && bool(hFontHL))
   {
      renderYes(sfc, offset);
      renderNo(sfc, offset);
   }
}

// 0x4db52c (GUESS 0.3): the left half, the "yes" text (tag 0x1fc08)
void GuiYNButton::renderYes(GFXSurface *sfc, Point2I offset)
{
   GFXBitmap *bm;
   bool first = this == root->getFirstResponder();
   if (active)
   {
      if (yes)
      {
         if (first)
            bm = pba->getBitmap(stateDepressed ? 6 : 5);
         else
            bm = pba->getBitmap(4);
      }
      else
      {
         if (first)
            bm = pba->getBitmap(stateDepressed ? 3 : 2);
         else
            bm = pba->getBitmap(1);
      }
   }
   else
      bm = pba->getBitmap(0);

   RectI r(bm->width + offset.x - 1, offset.y + 1, (extent.x >> 1) + offset.x - 1, offset.y + extent.y - 2);
   sfc->drawRect2d_f(&r, yes ? 0xef : 0xf0);
   r.upperL.x--;
   r.upperL.y--;
   r.lowerR.x++;
   r.lowerR.y++;
   DWORD lcol = active ? (root->getFirstResponder() == this ? 0xec : 0xee) : 0xf1;
   Point2I st, en;
   st.x = r.upperL.x + 2;
   st.y = r.upperL.y;
   en.x = r.lowerR.x;
   en.y = r.upperL.y;
   sfc->drawLine2d(&st, &en, lcol);
   st.y = r.lowerR.y;
   en.y = r.lowerR.y;
   sfc->drawLine2d(&st, &en, lcol);
   st.x = r.lowerR.x;
   st.y = r.upperL.y;
   en.x = r.lowerR.x;
   en.y = r.lowerR.y;
   sfc->drawLine2d(&st, &en, lcol);
   Point2I at(offset.x, offset.y);
   sfc->drawBitmap2d(bm, &at, GFX_FLIP_NONE);
   r.upperL.x += 4;
   r.upperL.y += 4;
   r.upperL.x += 2;
   r.lowerR.x -= 4;
   r.lowerR.y -= 4;
   const char *str = SimTagDictionary::getString(manager, 0x1fc08);
   Int32 w = hFont->getStrWidth(str);
   Int32 x = (((r.lowerR.x - r.upperL.x) - w) >> 1) + r.upperL.x;
   Point2I tp(x, (((r.lowerR.y - r.upperL.y) - hFont->getHeight()) >> 1) + r.upperL.y + textVPosDelta);
   sfc->drawText_p(*(yes ? &hFontHL : &hFont), &tp, str);
}

// 0x4db8ec (GUESS 0.3): the right half, the "no" text (tag 0x1fc09), the bitmap flipped in x
void GuiYNButton::renderNo(GFXSurface *sfc, Point2I offset)
{
   GFXBitmap *bm;
   bool first = this == root->getFirstResponder();
   if (active)
   {
      if (!yes)
      {
         if (first)
            bm = pba->getBitmap(stateDepressed ? 6 : 5);
         else
            bm = pba->getBitmap(4);
      }
      else
      {
         if (first)
            bm = pba->getBitmap(stateDepressed ? 3 : 2);
         else
            bm = pba->getBitmap(1);
      }
   }
   else
      bm = pba->getBitmap(0);

   RectI r((extent.x >> 1) + offset.x + 2, offset.y + 1, (offset.x + extent.x) - bm->width, offset.y + extent.y - 2);
   sfc->drawRect2d_f(&r, !yes ? 0xef : 0xf0);
   r.upperL.x--;
   r.upperL.y--;
   r.lowerR.x++;
   r.lowerR.y++;
   DWORD lcol = active ? (root->getFirstResponder() == this ? 0xec : 0xee) : 0xf1;
   Point2I st, en;
   st.x = r.upperL.x;
   st.y = r.upperL.y;
   en.x = r.lowerR.x - 2;
   en.y = r.upperL.y;
   sfc->drawLine2d(&st, &en, lcol);
   st.y = r.lowerR.y;
   en.y = r.lowerR.y;
   sfc->drawLine2d(&st, &en, lcol);
   st.x = r.upperL.x;
   st.y = r.upperL.y;
   en.x = r.upperL.x;
   en.y = r.lowerR.y;
   sfc->drawLine2d(&st, &en, lcol);
   Point2I at((offset.x + extent.x) - bm->width, offset.y);
   sfc->drawBitmap2d(bm, &at, GFX_FLIP_X);
   r.upperL.x += 4;
   r.upperL.y += 4;
   r.lowerR.x -= 4;
   r.lowerR.y -= 4;
   r.lowerR.x -= 2;
   const char *str = SimTagDictionary::getString(manager, 0x1fc09);
   Int32 w = hFont->getStrWidth(str);
   Int32 x = (((r.lowerR.x - r.upperL.x) - w) >> 1) + r.upperL.x;
   Point2I tp(x, (((r.lowerR.y - r.upperL.y) - hFont->getHeight()) >> 1) + r.upperL.y + textVPosDelta);
   sfc->drawText_p(*(yes ? &hFont : &hFontHL), &tp, str);
}

// 0x4dbcd4 (slot 11)
void GuiYNButton::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x61a91, NULL, NULL, yesMessage);
   insp->read(0x61a92, NULL, NULL, noMessage);
}

// 0x4dbd40 (slot 12)
void GuiYNButton::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x61a91, true, "*", yesMessage);
   insp->write(0x61a92, true, "*", noMessage);
}

// 0x4dbdf0 (slot 13)
bool GuiYNButton::onAdd()
{
   fontNameTag = 0x24e15;
   fontNameTagHL = 0x24e14;
   textVPosDelta = -2;
   if (!Parent::onAdd())
      return false;
   loadBitmaps(0x29819);
   return true;
}

// 0x4dbe30 (GUESS 0.3): the seven frame bitmaps (bit 1 of every attribute word set); the control height is the bitmaps' height
void GuiYNButton::loadBitmaps(Int32 tag)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         pba = rm->load(name, true);
         for (int i = 0; i < 7; i++)
            pba->getBitmap(i)->attribute |= 1;
         extent.y = pba->getBitmap(0)->height;
      }
   }
}

// 0x4dbf24 (slot 1)
Persistent::Base::Error GuiYNButton::write( StreamIO &sio, int version, int user )
{
   sio.write(yesMessage);
   sio.write(noMessage);
   return Parent::write(sio, version, user);
}

// 0x4dbf80 (slot 0; the twin recon/twins/int/code/PaletteCtrl_4dbf80.cpp, same code)
Persistent::Base::Error GuiYNButton::read( StreamIO &sio, int version, int user )
{
   sio.read(&yesMessage);
   sio.read(&noMessage);
   return Parent::read(sio, version, user);
}

};
