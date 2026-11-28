// Reconstruction (retail 1.000, Starsiege-only; class run `dlgchat` 2026-11-28). The 1999 file of SimGui::HudDlgChat (the "say" dialog of the HUD:
// a title, one text field; Return sends the line to everybody, the team or the target chosen with $Tell::Type), retail 0x528130-0x528638.
// BOUNDS (evidence): (1) starts at 0x528130: three chat-dispatcher senders (copies of ActionCoordinator's 0x45915c/0x459198/0x4591d0, here emitted again
// because the file includes the header that holds them), the constructor 0x5281e0 follows (vtable 0x6df6f8 of 67 slots, Responder vtable 0x6df80c).
// The previous file (HudMtrCommand, simGuiHudCommand.cpp) ends with its nine Responder thunks 0x5280e8-0x528128. (2) ends with the ten 8-byte
// Responder thunks 0x5285f0-0x528638 (this -0x6c; the vtable users are the constructor only) and the empty inline constructor 0x5285ec of
// HudChatEditSet. (3) Data: ".sae .dtb .dtf" at 0x6df6c4 (default-argument literals, C38), "" (shares the NUL of ".dtf"), "Tell::Type",
// "Tell::Target" 0x6df6d4-0x6df6e8, then the RTTI/vtable 0x6df6f8..; the next file's (HudDlgScoreBoard, simGuiHudScoreBoard.cpp) own ".sae .dtb .dtf"
// opens at 0x6df850, so the data of the two classes are two files, not one. The PrefPopUp file (hudDlgPref.cpp) starts at 0x528890 with its own
// helper block and its literals at 0x6df9xx.
// Names are GUESSES (0.2-0.3), see hudDlgChat.h. Sources run (sources.py): not in Tribes/forks/June 1999 build; layout from the retail code.
#include <g_surfac.h>
#include <string.h>
#include <ctype.h>
#include "simGuiCanvas.h"
#include "hudDlgChat.h"
#include "simTagDictionary.h"
#include "actionCoordinator.h"
#include "PlayerManager.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

// 0x528130 / 0x52816c / 0x5281a4: copies of chatSendDelayed / chatSendB / chatSendC (actionCoordinator.cpp, 0x45915c..)
static void sendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, delay, 0, 0);
}

static void sendB(SimManager *manager, int sender, int target, const char *text, int x2)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, 0, x2, 0.0f, 0, 0);
}

static void sendC(SimManager *manager, int sender, int target, const char *text, int x2, int x3, int x4)
{
   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, x2, 0, 0.0f, x3, x4);
}

static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // as in chatScheduler.cpp (an inline helper)

// 0x5281e0
HudDlgChat::HudDlgChat()
{
   edit = 0;
   hudFlag1c8 = true;
   hudInt1e4 = 10;
   sets[0].size.set(0x118, 0x32);
   sets[0].fontTag = 0x24a46;
   editSets[0].fontTag = 0x24a48;
   editSets[0].pos.set(10, 0x14);
   editSets[0].size.set(0x104, 0x18);
   sets[1].size.set(0x14a, 0x40);
   sets[1].fontTag = 0x24a47;
   editSets[1].fontTag = 0x24a49;
   editSets[1].pos.set(0xf, 0x1e);
   editSets[1].size.set(300, 0x18);
}

// 0x5282cc (slot 13)
bool HudDlgChat::onAdd()
{
   if (!HudTitleWin::onAdd())
      return false;
   edit = new GuiTextEdit;
   edit->message = 0x1fc63;
   edit->setColours(0xf4, 0xf5, 0xf8, 0xf7);
   manager->addObject(edit);
   addObject(edit);
   edit->setText("");
   edit->loadBitmaps(0x29824);
   edit->setCursorColor(0xf1);
   edit->setHighlightColor(0xf1);
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   return true;
}

// 0x5283bc (slot 65)
void HudDlgChat::hudSlot65(int p)
{
   HudTitleWin::hudSlot65(p);
   if (edit)
   {
      edit->position = editSets[hudMode].pos;
      edit->extent.x = editSets[hudMode].size.x;
      edit->setFont(sets[hudMode].fontTag);
      edit->setFontHL(editSets[hudMode].fontTag);
   }
}

// 0x528448 (slot 44)
void HudDlgChat::onWake()
{
   tellType = Console->getIntVariable("Tell::Type", 0x1fc7c);
   switch (tellType)
   {
   case 0x1fc79:
      break;
   case 0x1fc7a:
      tellTarget = Console->getIntVariable("Tell::Target", 0);
      break;
   case 0x1fc7b:
      break;
   case 0x1fc7c:
      break;
   }
   const char *s = SimTagDictionary::getString(manager, tellType);
   strncpy(text, s, 0x50);
   HudTitleWin::onWake();
}

// 0x5284bc (slot 59)
void HudDlgChat::onKeyDown(const Event &event)
{
   if (edit && (char) edit->lastKey == 0x1c)
   {
      char buf[256];
      edit->getText(buf);
      char *p = buf;
      while (*p && isspace(*p))
         p++;
      if (*p)
      {
         int dest;
         for (; *p; p++)
            if (*p == '"')
               *p = '\'';
         switch (tellType)
         {
         case 0x1fc79:
         case 0x1fc7a:
            dest = tellTarget;
            break;
         case 0x1fc7b:
         {
            SimManager *m = SimGame::get()->getManager(2);
            PlayerManager *pm = findPM(m);
            PlayerManager::PlayerRep *rep = pm->findClient(m->getId());
            dest = rep->team;
            break;
         }
         case 0x1fc7c:
            dest = 0xf;
            break;
         }
         ActionCoordinator *ac = ActionCoordinator::find(manager);
         if (!ac->chatFlooded())
            sendDelayed(manager, dest, 0, buf, 0, 0.0f);
         root->onMessage(0, IDDLG_CANCEL);
         return;
      }
   }
   ActiveCtrl::onKeyDown(event);
}

};
