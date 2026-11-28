// Reconstruction (retail 1.000, Starsiege-only; class run `dlgchat` 2026-11-28). Partial file p1 of hudDlgChat.cpp (see the bounds there): SimGui::HudDlgChat
// onAdd 0x5282cc, slot 65 0x5283bc, onWake 0x528448 (496 B, contiguous exact run; the constructor and onKeyDown wait for the whole class).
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

};
