// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiMisBriefController, the mission briefing screen (work draft of the whole file).
// Layout and names: guiMisBriefController_p.h (all names GUESSES 0.3, the tags are retail's resource ids).
// BOUNDS (evidence, run misbriefcont 2026-11-27): ONE file, code 0x4fce94-0x4fe113, data 0x6da7cc-0x6dab7f.
//  * 0x4fcda0-0x4fce93 is the compiler's inline helper block (the Axis/Timer helper set: float getters, Timer::reset and getElapsed callers) that ENDS the previous file
//    (GuiFireChainController, the 252 B function 0x4fcd98 = its last Responder thunk `add eax,-0x6c / jmp 0x4f677c` + this block; as guiServerInfo files A and B end);
//    its write/read 0x4fcc24/0x4fcce4 and the thunks 0x4fcd88-0x4fcd98 are FireChain's. 0x4fce94 is the first user of vtable 0x6daa64: the constructor.
//  * the file ends with the Responder thunk 0x4fe10c (8 B, `add eax,-0x6c / jmp 0x4fdd70`); 0x4fe114 is the compare callback of the next file (GuiScoreList,
//    swapped: guiScoreList.cpp says so). No end helper block, no Vector instance.
//  * data: 0x6da7cc is the first byte after the previous file's Responder vtable (ends 0x6da7cb): two local-array initialisers (0x100 B each + 1 B, copied by
//    `rep movsd` in 0x4fda7c), ".sae" ".dtb" ".dtf" (C38) at 0x6da9ce, the literals 0x6da9dd-0x6daa5a, the type descriptor pointer 0x6daa5c, vtable 0x6daa64 (52 slots)
//    and the Responder vtable 0x6dab3c-0x6dab7f; 0x6dab80 is the first static of the GuiScoreList file.
#include <string.h>
#include <stdio.h>
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiMisBriefController_p.h"

namespace SimGui
{

// local workaround (header request: ActiveCtrl +0x1b8 is a DWORD, the action's message tag (guiSlider_p.h calls it message; guiActionList.h 0x84/0x1b8);
// not Control::tag at +0x84, and TagAccess::set of guiMisBriefController_p.h compiles to a member pointer in a global): retail stores it with one `mov [obj+0x1b8], imm`
#define TAGSET(c, t) (*(DWORD *) ((char *) (c) + 0x1b8) = (t))

// 0x4fce94
GuiMisBriefController::GuiMisBriefController()
{
   soundHandle = 0;
}

// 0x4fceb8 (slot 13)
bool GuiMisBriefController::onAdd()
{
   if (!Parent::onAdd())
      return false;
   return true;
}

// 0x4fced0 (slot 14)
void GuiMisBriefController::onRemove()
{
   if (soundHandle)
   {
      Sfx::Manager::Stop(manager, soundHandle);
      soundHandle = 0;
   }
   Parent::onRemove();
}

// 0x4fcf18 (slot 39)
void GuiMisBriefController::setVisible(bool visible)
{
   if (isVisible() != visible)
   {
      Parent::setVisible(visible);
      if (visible)
         startBriefing();
      else
      {
         ((SmackerCtrl *) findControlWithTag(0x22eff))->close();
         Sfx::Manager::Stop(manager, soundHandle);
         soundHandle = 0;
      }
   }
}

// 0x4fcfa0 (slot 44)
void GuiMisBriefController::onWake()
{
   fillTexts();
   buildLists();
   focusDropPoint(Console->getIntVariable("$Client::DropPoint", 0));
   startBriefing();
}

// 0x4fcfd4: the briefing text, the campaign, the mission, the planet, the location and the date
void GuiMisBriefController::fillTexts()
{
   if (gMissionBriefInfo)
   {
      GuiTextFormat *text = dynamic_cast<GuiTextFormat *>(findControlWithTag(0x22f01));
      if (text)
      {
         text->setFont(0, 0x251e0);
         text->setFont(1, 0x251e2);
         text->formatControlString(gMissionBriefInfo->longDescRichText, text->extent.x, false, true);
         text->extent.y = text->getHeight();
         text->resize(text->position, text->extent);
      }
      SimpleText *st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f04));
      if (st)
         st->setText(gMissionBriefInfo->campaign);
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f05));
      if (st)
         st->setText(gMissionBriefInfo->title);
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f06));
      if (st)
      {
         if (gMissionBriefInfo->planet)
         {
            bool known = false;
            if (stricmp(gMissionBriefInfo->planet, SimTagDictionary::getString(0x1fe3b)) == 0)
               known = true;
            if (stricmp(gMissionBriefInfo->planet, SimTagDictionary::getString(0x1fe39)) == 0)
               known = true;
            if (stricmp(gMissionBriefInfo->planet, SimTagDictionary::getString(0x1fe40)) == 0)
               known = true;
            if (known)
               st->setText(SimTagDictionary::getString(0x1ff36));
            else
               st->setText(gMissionBriefInfo->planet);
         }
         else
            st->setText("");
      }
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f07));
      if (st)
         st->setText(gMissionBriefInfo->location);
      st = dynamic_cast<SimpleText *>(findControlWithTag(0x22f08));
      if (st)
      {
         char date[32];
         makeFileName(gSaveGame.campaign->date, date);
         st->setText(date);
      }
   }
}

// 186th round: strict 60.4% -> 68.1% (2024 B retail, 1992 B compiled; frame 0x70 now equal). Moved it: Point2I::set(x, y) for position/extent (retail's
// pointer + temp stores), one `mov [obj+0x1b8], imm` for the tag (TAGSET), resize(Point2I(..), Point2I(..)) temporaries. Left: `this` kept in esi, list in ebp (ours
// spills this, leaves ebp unused), the inlined getMinYExtent's `lines` temp ([esp+0x1c]) in the first expansion. Variants tried without effect: row/head at function
// scope, first/list declaration order.
// 0x4fd294: the rows of the active objectives (primary, then secondary) and the drop point buttons
void GuiMisBriefController::buildLists()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      Control *pane = findControlWithTag(0x22f0b);
      Control *list = findControlWithTag(0x22f03);
      bool first = true;
      for (int i = 0; i < primaryObjectives.size(); i++)
      {
         if (SimTagDictionary::getString(0x1fe31) == primaryObjectives[i]->status)
         {
            if (first)
            {
               SimpleText *head = new SimpleText;
               manager->addObject(head);
               head->setFont(0x251e0);
               head->setText(SimTagDictionary::getString(0x1fe7d));
               head->position.x = 0;
               head->extent.x = list->extent.x - 8;
               head->extent.y = 0x16;
               list->addObject(head);
               first = false;
            }
            GuiTextWrap *row = new GuiTextWrap;
            manager->addObject(row);
            row->textVPosDelta = 5;
            row->position.x = 6;
            row->extent.x = list->extent.x - 8;
            row->value = i + 1;
            TAGSET(row, 0x22f03);
            row->setFont(0x251df);
            row->setText(primaryObjectives[i]->longTxt);
            row->extent.y = row->getMinYExtent();
            list->addObject(row);
         }
      }
      first = true;
      for (int j = 0; j < secondaryObjectives.size(); j++)
      {
         if (SimTagDictionary::getString(0x1fe31) == secondaryObjectives[j]->status)
         {
            if (first)
            {
               SimpleText *head = new SimpleText;
               manager->addObject(head);
               head->setFont(0x251e0);
               head->setText(SimTagDictionary::getString(0x1fe7e));
               head->position.x = 0;
               head->extent.x = list->extent.x - 8;
               head->extent.y = 0x16;
               list->addObject(head);
               first = false;
            }
            GuiTextWrap *row = new GuiTextWrap;
            manager->addObject(row);
            row->textVPosDelta = 5;
            row->position.x = 6;
            row->extent.x = list->extent.x - 8;
            row->value = -(j + 1);
            TAGSET(row, 0x22f03);
            row->setFont(0x251df);
            row->setText(secondaryObjectives[j]->longTxt);
            row->extent.y = row->getMinYExtent();
            list->addObject(row);
         }
      }
      pane->extent.y = list->position.y + list->extent.y;
      if (dropPoints.size() < 2)
         selectDropPoint(0);
      else
      {
         Control *panel = new Control;
         manager->addObject(panel);
         panel->setTag(0x22f0d);
         panel->position.set(list->position.x, pane->extent.y);
         panel->extent.x = list->extent.x;
         pane->addObject(panel);
         SimpleText *label = new SimpleText;
         manager->addObject(label);
         panel->addObject(label);
         label->setFont(0x251e0);
         label->setText(SimTagDictionary::getString(0x1fe7c));
         label->position.set(0, 0);
         label->extent.set(panel->extent.x, 0x12);
         int y = label->extent.y + 5;
         for (int k = 0; k < dropPoints.size(); k++)
         {
            GuiButton *button = new GuiButton;
            manager->addObject(button);
            panel->addObject(button);
            button->setStyle(4);
            button->setText("");
            button->flag418 = true;
            TAGSET(button, 0x22f0a);
            button->value = k;
            button->resize(Point2I(10, y + 5), Point2I(0x14, 0xf));
            GuiTextWrap *desc = new GuiTextWrap;
            manager->addObject(desc);
            panel->addObject(desc);
            desc->position.set(0x1e, y);
            desc->textVPosDelta = 5;
            desc->extent.x = panel->extent.x - 0x1e;
            desc->flag214 = true;
            desc->active = false;
            TAGSET(desc, 0x22f0c);
            desc->value = k;
            desc->setFont(0x251df);
            desc->setText(dropPoints[k]->desc);
            desc->extent.y = desc->getMinYExtent();
            y += desc->getMinYExtent();
         }
         panel->extent.y = y;
         pane->extent.y += y;
         pane->resize(pane->position, pane->extent);
      }
   }
}

// 0x4fda7c: show the briefing pane, play the mission's movie or picture and sound ("file,sound" in the brief's media field)
void GuiMisBriefController::startBriefing()
{
   shellMusicDuck(true);
   Control *c = findControlWithTag(0x22f00);
   if (c)
      c->setVisible(true);
   c = findControlWithTag(0x22f02);
   if (c)
      c->setVisible(false);
   SmackerCtrl *smk = (SmackerCtrl *) findControlWithTag(0x22eff);
   smk->setVisible(false);
   smk->close();
   GuiBitmapCtrl *bmp = (GuiBitmapCtrl *) findControlWithTag(0x22efe);
   bmp->setVisible(false);
   const char *media = (gMissionBriefInfo && gMissionBriefInfo->media) ? gMissionBriefInfo->media : "";
   char file[256] = "";
   char sound[256] = "";
   sscanf(media, "%[^,],%s", file, sound);
   if (file[0])
   {
      int len = strlen(file);
      if (len > 4)
      {
         if (stricmp(file + len - 4, ".smk") == 0)
         {
            smk->setVisible(true);
            smk->movieDoneTag = 0x22eff;
            smk->open(file);
         }
         else
         {
            bmp->setVisible(true);
            bmp->setBitmap(file);
            if (sound[0])
               soundHandle = Sfx::Manager::Play(manager, sound);
         }
      }
   }
}

// 0x4fdc0c: back to the objectives pane, stop the movie and the sound, focus the first objective row
void GuiMisBriefController::stopBriefing()
{
   shellMusicDuck(false);
   Control *c = findControlWithTag(0x22f00);
   c->setVisible(false);
   c = findControlWithTag(0x22f02);
   c->setVisible(true);
   SmackerCtrl *smk = (SmackerCtrl *) findControlWithTag(0x22eff);
   smk->setVisible(false);
   smk->close();
   Sfx::Manager::Stop(manager, soundHandle);
   soundHandle = 0;
   c = findControlWithTag(0x22f03);
   for (SimGroup::iterator it = c->begin(); it < c->end(); it++)
   {
      GuiTextWrap *row = dynamic_cast<GuiTextWrap *>(*it);
      if (row)
      {
         row->onAction();
         root->makeFirstResponder(row);
         break;
      }
   }
}

// 0x4fdd10: show the picture of the objective (index > 0 primary, < 0 secondary)
void GuiMisBriefController::showObjective(int index)
{
   GuiBitmapCtrl *bmp = (GuiBitmapCtrl *) findControlWithTag(0x22efe);
   bmp->setVisible(false);
   const char *name;
   if (index > 0)
      name = primaryObjectives[index - 1]->bmpName;
   else
      name = secondaryObjectives[-index - 1]->bmpName;
   if (name && *name)
   {
      bmp->setBitmap(name);
      bmp->setVisible(true);
   }
}

// 0x4fdd70 onMessage: exact since 2026-12-05 (186th swarm agent misbrief: cast result in a named local per case), moved to simGuiMisBriefController_p2.cpp

// 0x4fde78: remember the chosen drop point for the script ($Client::DropPoint, its name in $Client::DropPointName)
void GuiMisBriefController::selectDropPoint(int index)
{
   if (dropPoints.size() == 0)
   {
      Console->setVariable("$Client::DropPointName", "");
      return;
   }
   const char *name = dropPoints[index]->name;
   Console->setIntVariable("$Client::DropPoint", index);
   Console->setVariable("$Client::DropPointName", name ? name : "");
}

// 0x4fded8: focus the drop point button with that number
void GuiMisBriefController::focusDropPoint(int index)
{
   if (dropPoints.size() > 1)
   {
      Control *panel = findControlWithTag(0x22f0d);
      for (SimGroup::iterator it = panel->begin(); it < panel->end(); it++)
      {
         GuiButton *button = dynamic_cast<GuiButton *>(*it);
         if (button && button->value == index)
         {
            button->onAction();
            root->makeFirstResponder(button);
            return;
         }
      }
   }
}

// 0x4fdf68 (slot 1): ten dummy dwords, then the Control
Persistent::Base::Error GuiMisBriefController::write(StreamIO &sio, int version, int user)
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
   sio.write(zero);
   return Parent::write(sio, version, user);
}

// 0x4fe04c (slot 0)
Persistent::Base::Error GuiMisBriefController::read(StreamIO &sio, int version, int user)
{
   Int32 z;
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   sio.read(&z);
   return Parent::read(sio, version, user);
}

}
