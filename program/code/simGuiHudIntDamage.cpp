// intdmg run 2026-11-26: FILE BOUNDS (evidence from the brief, work/briefs/SimGui_HudMtrIntDamage.md, and the swapped neighbours). The 1999 file this
// draft belongs to is the Chat + SelectPopUp file, retail 0x524514-0x525ab0: it opens with a copy of the Axis/Timer helper set (0x524514/0x524550 event
// posting inlines calling 0x558490, 0x524588 a getElapsed/reset helper; compare 0x525ab0, the same set opening the HudMtrTimer file, which this
// file's last Responder thunks 0x525a70-0x525aa8 precede); before it lie the IntDamage file's end (empty slot 36 0x5244c8 and 8 Responder thunks
// 0x5244cc-0x52450c); its data is 0x6ded90 (lastScrollTime) + ".sae .dtb .dtf" + the chat literals "<F4> <F5> <F3> <F0> <F1> %s: %s" up to 0x6dedcc.
// 0x524284-0x5244c4 (576 B, "%s: %i%" announce/nextLine) is an IntDamage function outside this file (not written here).
// State: 17 of 24 EXACT; addLine (88.3%), processEvent (body -S identical except the compiler tail), PopUp onAdd (-S identical), PopUp hudSlot65
// (97.6%) are register-allocation DIFFs at the stop rule (see recon/notes/reports/intdmg_2026-11-26.md).
// Reconstruction (retail 1.000, Starsiege-only; work draft). SimGui::HudMtrChatRecieve (the chat message window of the HUD; the retail RTTI
// spelling "Recieve" is kept), retail 0x5246b8-0x52530c: constructor, 8 Responder thunks (0x525314-0x52534c, compiler output), 13 functions.
// File bounds guess: part of the second half of the HUD meter file (0x5244d4-0x52962c); the three helpers 0x524514-0x5246b8 are the
// tail of the IntDamage file (event posting inlines). Names are GUESSES (0.2-0.3), see simGuiHud.h / simGuiHud2.h.
// The 1999 scripts name the chat HUD only by id (IDDLG_CHAT 00110011 "Chat.dlg"); no function names found.
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>
#include <stdio.h>
#include "simEv.h"
#include "PlayerManager.h"
#include "simGuiHud2.h"
#include "simTagDictionary.h"
#include "soundFX.h"     // Sfx::Manager::play 0x5af408
#include "simAction.h"   // ".sae": retail 0x6ded95, first literal of the file's _DATA (default argument)
#include "grdBlock.h"    // ".dtb" 0x6ded99
#include "grdFile.h"     // ".dtf" 0x6ded9d

namespace SimGui
{

extern bool hudChatShowAlways;          // 0x6dc6f4 (GUESS 0.2)
extern bool hudChatShowOverride;        // 0x6dc6f5 (GUESS 0.2)
extern BYTE hostileMask[4];           // 0x71e074 (PlayerManager.cpp)
extern int sub_4194c4(BYTE team);      // 0x4194c4 (teamHost_p1.cpp; was teamIndex (stand-in), 2026-12-04)
extern void setFontSet(TextFormat *t, Int32 tag);   // 0x4c4624 (GUESS 0.3: picks the font set holding tag, loads its 7 fonts)
// was extern void playHudSound(SimObject *o, Int32 tag) (stand-in, 0x5af408): now Sfx::Manager::play(DWORD) (soundFX.h), 2026-12-04
static float lastScrollTime = 0;                      // 0x6ded90 (initialised: it sits in retail _DATA, first item of the file)

// 0x5246b8
HudMtrChatRecieve::HudMtrChatRecieve()
{
   mtrFlag1ea = false;
   chatSize = 0;
   setIds.clear();
   setIds.push_back(8);
   setIds.push_back(7);
   frameCtrl = 0;
   listCtrl = 0;
   scrollOffset = 0;
   cc[0].fontTag[0] = 0x24a4a;
   cc[0].fontTag[1] = 0x24a48;
   cc[0].fontTag[2] = 0x24a46;
   cc[0].extra = 0;
   cc[0].size[0].set(0x136, 0x1f);
   cc[0].size[1].set(0x136, 0x3f);
   cc[0].size[2].set(0x136, 0x57);
   cc[1].fontTag[0] = 0x24a4b;
   cc[1].fontTag[1] = 0x24a49;
   cc[1].fontTag[2] = 0x24a47;
   cc[1].extra = 0;
   cc[1].size[0].set(400, 0x27);
   cc[1].size[1].set(400, 0x53);
   cc[1].size[2].set(400, 0x74);
}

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

// 0x524c48 (slot 43): scrolls the line list up as time passes
void HudMtrChatRecieve::onPreRender()
{
   if (scrollOffset != 0 && listCtrl != 0 && frameCtrl != 0)
   {
      float dt = manager->getCurrentTime() - lastScrollTime;
      int n = (int) (dt * (1.0L / 0.017f));
      if (n)
         lastScrollTime = manager->getCurrentTime();
      for (; scrollOffset && n && listCtrl->extent.y > frameCtrl->extent.y; n--)
      {
         listCtrl->position.y--;
         scrollOffset--;
      }
   }
   else
      lastScrollTime = manager->getCurrentTime();
}

// 0x524d04 (slot 30)
void HudMtrChatRecieve::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (hudChatShowAlways)
   {
      SimObject *o = manager->findObject(0x28b);
      if ((o == 0 || *(int *) ((char *) o + 0x270) == 0) && !hudChatShowOverride)
         return;
   }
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
      Point2I a;
      a = r.upperL;
      Point2I b(a.x, r.lowerR.y);
      sfc->drawLine2d(&a, &b, 0xf6);
      Point2I c(a.x + 5, a.y);
      sfc->drawLine2d(&a, &c, 0xf6);
      c.y = b.y;
      sfc->drawLine2d(&b, &c, 0xf6);
      b = r.lowerR;
      a.set(b.x, r.upperL.y);
      sfc->drawLine2d(&a, &b, 0xf6);
      c.set(a.x - 5, a.y);
      sfc->drawLine2d(&c, &a, 0xf6);
      c.y = b.y;
      sfc->drawLine2d(&c, &b, 0xf6);
      renderChildControls(sfc, offset, updateRect);
   }
}

// 0x524ef8
void HudMtrChatRecieve::addLine(HudChatMsg *msg, bool sound)
{
   GuiTextFormat *t;
   if (listCtrl->size() >= 25)
   {
      SimObject *first = *listCtrl->begin();
      t = dynamic_cast<GuiTextFormat *>(first);
      listCtrl->removeObject(t);
   }
   else
   {
      t = new GuiTextFormat;
      manager->addObject(t);
      setFontSet(t, hudMode == 0 ? 0x24a46 : 0x24a47);
   }
   listCtrl->addObject(t);
   t->extent.x = listCtrl->extent.x;
   HudLocalPlayer *me = *(HudLocalPlayer **) ((char *) manager->findObject(0x27c) + 0x68);
   char buf[1024];
   if (msg->targetId == msg->senderId && msg->targetId == hudLocalId(manager))
      strcpy(buf, "<F4>");
   else if (msg->targetId == msg->senderId && msg->targetId != hudLocalId(manager))
      strcpy(buf, "<F5>");
   else if (msg->targetId == 0xf)
      strcpy(buf, "<F3>");
   else if (msg->targetId != msg->senderId)
   {
      strcpy(buf, "<F0>");
      if (me)
      {
         BYTE team = me->team;
         BYTE mask = msg->teamMask;
         bool hostile;
         if (team == 0 || mask == 0)
            hostile = false;
         else
            hostile = (hostileMask[sub_4194c4(team)] & mask) != 0;
         if (hostile)
            strcpy(buf, "<F5>");
      }
   }
   else
      strcpy(buf, "<F1>");
   if (msg->senderId == 0x800)
      strcpy(buf, msg->text);
   else
   {
      SimManager *m = manager;
      SimObject *po = m->findObject(0x273);
      PlayerManager *pm = dynamic_cast<PlayerManager *>(po);
      PlayerManager::PlayerRep *rep = pm->findClient(msg->senderId);
      if (rep && msg->senderId != msg->targetId)
         sprintf(buf + 4, "%s: %s", rep->name, msg->text);
      else
         sprintf(buf + 4, "%s", msg->text);
   }
   t->formatControlString(buf, t->extent.x, true, false);
   scrollOffset += t->getHeight() - 4;
   layoutLines();
   if (sound)
   {
      SimObject *o = manager->findObject(0x15);
      if (o)
         ((Sfx::Manager *) o)->play((DWORD) 0x70ac8);
   }
}

// 0x5251dc
bool HudMtrChatRecieve::setChatSize(int n)
{
   if (n < 0 || n >= 3)
      return false;
   chatSize = n;
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   hudSlot70();
   return true;
}

// 0x525230 (slot 8)
bool HudMtrChatRecieve::processEvent(const SimEvent *ev)
{
   switch (ev->type)
   {
   case 0x401:
      if (static_cast<const SimMessageEvent *>(ev)->message == 0x7a174)
      {
         if (!mtrFlag1e8)
         {
            HudMtrChatRecieve *p = this;
            chatSize = 0;
            p->hudSlot71(0);
         }
         else
         {
            chatSize++;
            if (chatSize >= 3)
            {
               HudMtrChatRecieve *p = this;
               chatSize = 0;
               p->hudSlot71(1);
            }
         }
         hudSlot65(hudMode);
         hudSlot63(hudScale);
         hudSlot70();
      }
      break;
   }
   return HudMtrCtrl::processEvent(ev);
}


// ---- SimGui::HudMtrSelectPopUp ----

// 0x525354
HudMtrSelectPopUp::HudMtrSelectPopUp()
{
   tag = 0x223ad;
   hudInt1e4 = 4;
   mtrFlag1ea = false;
   titleCtrl = 0;
   listCtrl = 0;
   padX[0] = 2;
   padY[0] = 1;
   padX[1] = 4;
   padY[1] = 2;
   dims[0].set(0x78, 0xb);
   dims[1].set(0xa5, 0xe);
   resourceSets[0].tag0 = 0x24a46;
   resourceSets[1].tag0 = 0x24a47;
   resourceSets[0].size.x = padX[0] * 2 + dims[0].x;
   resourceSets[1].size.x = padX[1] * 2 + dims[1].x;
}

// 0x525444 (slot 13)
bool HudMtrSelectPopUp::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   titleCtrl = new HudPopTitle;
   int v = dims[0].y;
   titleCtrl->sizeA.set(v, v);
   int w = dims[1].y;
   titleCtrl->sizeB.set(w, w);
   titleCtrl->setTextTag(tag);
   manager->addObject(titleCtrl);
   addObject(titleCtrl);
   listCtrl = new HudPalModCtrl;
   listCtrl->sets[0].size = dims[0];
   listCtrl->sets[1].size = dims[1];
   manager->addObject(listCtrl);
   addObject(listCtrl);
   return true;
}

// 0x52554c
void HudMtrSelectPopUp::setItems(Vector<Hud::MeterType> items)
{
   if (listCtrl == 0 || titleCtrl == 0)
      return;
   for (int i = 0; i < items.size(); i++)
   {
      HudMeterCheckBox *it = new HudMeterCheckBox;
      it->sets[0].size = dims[0];
      it->sets[1].size = dims[1];
      it->setMeterType(items[i]);
      manager->addObject(it);
      addObject(it);
   }
   resourceSets[0].size.y = (dims[0].y + padY[0]) * (items.size() + 2) + padY[0] * 2;
   resourceSets[1].size.y = (dims[1].y + padY[1]) * (items.size() + 2) + padY[1] * 2;
   mtrFlag1e8 = true;
   hudFlag1c8 = true;
   setVisible(true);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
}

// 0x525694 (slot 67)
void HudMtrSelectPopUp::hudSlot67()
{
   if (size() != 0)
   {
      for (iterator it = end() - 1; it >= begin(); it--)
      {
         SimObject *o = *it;
         if (o != titleCtrl && o != listCtrl)
         {
            removeObject(o);
            manager->deleteObject(*it);
         }
      }
   }
   mtrFlag1e8 = false;
   hudFlag1c8 = false;
   setVisible(false);
   if (root && this == root->getMouseLockedControl())
      root->mouseUnlock();
}

// 0x525718 (slot 62)
bool HudMtrSelectPopUp::hudSlot62(Point2I p)
{
   bool r;
   if (titleCtrl)
   {
      Point2I lr(extent.x - 1, titleCtrl->extent.y + padY[hudMode] * 2 - 1);
      if (p.x < 0 || p.y < 0 || p.x > lr.x || p.y > lr.y)
         r = false;
      else
         r = true;
   }
   else
      r = false;
   return r;
}

// 0x525780 (slot 30)
void HudMtrSelectPopUp::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (mtrFlag1e8 && size() != 0)
   {
      sfc->setHazeSource(GFX_HAZE_NONE);
      sfc->setShadeSource(GFX_SHADE_NONE);
      sfc->setFillMode(GFX_FILL_CONSTANT);
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
      RectI r(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
      sfc->drawRect2d_f(&r, 0xf7);
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      HudMtrCtrl::onRender(sfc, offset, updateRect);
      if (titleCtrl)
      {
         int y = titleCtrl->extent.y + padY[hudMode] * 2 - 1;
         Point2I a(0, y);
         Point2I b(extent.x - 1, a.y);
         a += offset;
         b += offset;
         sfc->drawLine2d(&a, &b, hudFlag1d0 ? 0xf0 : 0xf1);
      }
      int m = hudMode;
      Point2I at(padX[m], padY[m]);
      at += offset;
      sfc->drawText_p(resourceSets[m].res0, &at, SimTagDictionary::getString(manager, 0x1fc15));
      renderChildControls(sfc, offset, updateRect);
   }
}

// 0x525940 (slot 65)
void HudMtrSelectPopUp::hudSlot65(int p)
{
   int y;
   HudMtrCtrl::hudSlot65(p);
   if (size() != 0)
   {
      titleCtrl->position.set((extent.x - padY[hudMode]) - dims[hudMode].y, padY[hudMode]);
      y = dims[hudMode].y + padY[hudMode] * 2 + padY[hudMode];
      listCtrl->position.set(padX[hudMode], y);
      y += dims[hudMode].y + padY[hudMode];
      for (int i = size() - 1; i >= 0; i--)
      {
         if (objectList[i] != titleCtrl && objectList[i] != listCtrl && objectList[i] != 0)
         {
            static_cast<Control *>(objectList[i])->position.set(padX[hudMode], y);
            y += dims[hudMode].y + padY[hudMode];
         }
      }
   }
}

// 0x525a68 (slot 64)
void HudMtrSelectPopUp::hudSlot64(bool)
{
}

// 0x525a6c (slot 66)
void HudMtrSelectPopUp::hudSlot66()
{
}

};
