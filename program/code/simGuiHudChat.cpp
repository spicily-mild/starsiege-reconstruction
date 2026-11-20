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

namespace SimGui
{

extern bool hudChatShowAlways;          // 0x6dc6f4 (GUESS 0.2)
extern bool hudChatShowOverride;        // 0x6dc6f5 (GUESS 0.2)
extern BYTE teamHostility[4];           // 0x71e074 (PlayerManager.cpp)
extern int teamIndex(BYTE team);        // 0x4194c4
extern void setFontSet(TextFormat *t, Int32 tag);   // 0x4c4624 (GUESS 0.3: picks the font set holding tag, loads its 7 fonts)
extern void playHudSound(SimObject *o, Int32 tag);  // 0x5af408 (GUESS 0.2)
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
            hostile = (teamHostility[teamIndex(team)] & mask) != 0;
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
         playHudSound(o, 0x70ac8);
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
            chatSize = 0;
            hudSlot71(0);
         }
         else
         {
            chatSize++;
            if (chatSize >= 3)
            {
               chatSize = 0;
               hudSlot71(1);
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

};
