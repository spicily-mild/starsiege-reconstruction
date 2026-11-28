// Reconstruction (retail 1.000), Starsiege-only: SimGui::DebriefDelegate, the debriefing screen. Whole-file draft of retail 0x5424e4-0x546f20
// WITHOUT the two big functions 0x542738 (1796 B) and 0x543478 (slot 29, 14764 B), which another agent of this run writes.
// Bounds evidence (2026-11-28): the previous file is SaveLoadDelegate (saveloadDelegate.cpp: ctor 0x541950, ends with its helper set 0x5423f0-0x5424e4
// and the thunk of slot 32); this file starts with the DebriefDelegate constructor 0x5424e4 (first vtable user of class DebriefDelegate, vtable
// 0x6e660c behind the file's own literals 0x6e6507-0x6e6600: vtable, literals, vtable = a TU boundary at 0x6e6507). The code: ctor, preRender
// 0x542554, onRemove 0x5425b8, onMessage 0x542600, the 1.8 KB 0x542738, onAdd 0x542e3c, the five-function control helper set 0x5430ac-0x543478
// (inline GuiTextFormat constructor at 0x5432f4: its vptr stores 0x6ce364 / 0x6ce468 are the 63-slot GuiTextFormat vtables, so the helper set is
// this file's, as the vtable user list of the brief says), the 14.7 KB slot 29, then the Responder thunk of slot 32 0x546e24 and a Timer
// helper set 0x546e40-0x546f20 (getElapsed / reset). The next file starts at 0x546f20 (SmkCinDelegate::onMessage, a different class). The
// thunk 0x546e24 is emitted with the vtable (the constructor), as in the SaveLoad file. Layout and names: debriefDelegate_p.h (all GUESSES).
#include "debriefDelegate_p.h"

namespace SimGui
{

static inline Sfx::Manager *findSfx(SimManager *m) { return (Sfx::Manager *) m->findObject(0x15); }   // GUESS: an inline helper (as chatScheduler.cpp)

static inline BriefInfoView *briefView() { return (BriefInfoView *) gMissionBriefInfo; }

// 0x5424e4
DebriefDelegate::DebriefDelegate()
{
   completed = false;
   sound = 0;
}

// 0x542554 (slot 23): show the cursor; stop watching the success wav once it is done
void DebriefDelegate::preRender()
{
   if (!canvas->isCursorON())
      Console->evaluate("clientCursorOn();", true, 0, 0);
   if (sound != 0)
   {
      Sfx::Manager *sfx = findSfx(manager);
      if (sfx != 0)
      {
         sfx->selectHandle(sound);
         if (sfx->isDone())
         {
            sound = 0;
            startShellMusic();
         }
      }
   }
}

// 0x5425b8 (slot 14)
void DebriefDelegate::onRemove()
{
   if (sound != 0)
   {
      SFX_HANDLE h = sound;
      Sfx::Manager *sfx = (Sfx::Manager *) manager->findObject(0x15);
      if (sfx != 0)
      {
         sfx->selectHandle(h);
         sfx->stop();
      }
      sound = 0;
      startShellMusic();
   }
   Parent::onRemove();
}

// 0x542600 (slot 32): the buttons of the screen (tags 0x233df, 0x233e1, 0x233e2)
DWORD DebriefDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x233df:
         missionBriefFlush();
         missionBriefSetVolumes(manager);
         gSaveGame.clear();
         gSaveGame2.clear();
         canvas->onMessage(this, 0x186ad);
         return 0;
      case 0x233e1:
      {
         gSaveGame.initialized = true;
         Campaign *c = gSaveGame.campaign;
         c->intfe74 = c->intfe78;
         c->intfe78 = gMissionBriefInfo->dateOnMissionEnd;
         c->str20 = gMissionBriefInfo->nextMission;
         c->flag30 = gMissionBriefInfo->scrambleNextMission;
         c->str24 = gMissionBriefInfo->endCinematicRec;
         c->str28 = gMissionBriefInfo->endCinematicSmk;
         missionBriefFlush();
         missionBriefSetVolumes(manager);
         gSaveGame2.clear();
         gSaveGame.exportVariables();
         gSaveGame.compactSlots();
         leaveSaveLoad(manager, canvas);
         return 0;
      }
      case 0x233e2:
         missionBriefFlush();
         missionBriefSetVolumes(manager);
         gSaveGame.clear();
         gSaveGame = gSaveGame2;
         gSaveGame.installCampaign();
         gSaveGame2.clear();
         leaveSaveLoad(manager, canvas);
         return 0;
   }
   return Responder::onMessage(sender, msg);
}

// 0x542e3c (slot 13)
bool DebriefDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   int i;
   Console->evaluate("cdAudioFadeStop();", false, 0, 0);
   canvas = (Canvas *) manager->findObject("simCanvas");
   missionBriefReload();
   completed = stricmp(Console->evaluate("missionObjStatus();", true, 0, 0), "ALL_COMPLETED") == 0;
   for (i = 0; i < primaryObjectives.size(); i++)
   {
      const char *status = primaryObjectives[i]->status;
      if (stricmp(status, SimTagDictionary::getString(0x1fe30)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe32)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe33)) != 0)
         primaryObjectives[i]->status = SimTagDictionary::getString(0x1fff0);
   }
   for (i = 0; i < secondaryObjectives.size(); i++)
   {
      const char *status = secondaryObjectives[i]->status;
      if (stricmp(status, SimTagDictionary::getString(0x1fe30)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe32)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe33)) != 0)
         secondaryObjectives[i]->status = SimTagDictionary::getString(0x1fff0);
   }
   if (!completed)
   {
      startShellMusic();
      return true;
   }
   if (!briefView()->allowSalvage)
   {
      gSaveGame.inventory = gSaveGame2.inventory;
      for (i = 0; i < 10; i++)
         gSaveGame.campaign->inventory[i] = gSaveGame2.campaign->inventory[i];
   }
   if (gMissionBriefInfo->successWavFile != 0 && !briefView()->debriefed)
   {
      Console->evaluate("cdAudioFadeStop();", false, 0, 0);
      Sfx::Manager *sfx = findSfx(manager);
      sound = sfx->play(gMissionBriefInfo->successWavFile, 1.0f, sfx->findProfile(0x6ddd1));
   }
   else
      startShellMusic();
   buildScreen();
   if (!briefView()->debriefed)
   {
      for (i = 0; i < 4; i++)
         if (gSaveGame.current[i] != 0)
         {
            gSaveGame.current[i]->combatDrops++;
            gSaveGame.current[i]->updateSkills();
         }
   }
   briefView()->debriefed = true;
   return true;
}

// 0x5430ac: a text-wrap control (GuiTextWrap) with the given font, text and rectangle, added to parent; its height is then set from its lines
void DebriefDelegate::addTextWrap(long fontTag, const char *text, Control *parent, const Point2I &pos, Point2I &ext)
{
   GuiTextWrap *w = new GuiTextWrap;
   manager->addObject(w);
   w->setFont(fontTag);
   w->setFontDisabled(fontTag);
   w->resize(pos, ext);
   w->setText(text != 0 && *text != '\0' ? text : " ");
   w->setVisible(true);
   w->active = false;
   parent->addObject(w);
   ext.y = w->getMinYExtent() + 5;
   w->resize(pos, ext);
   ext.y -= 5;
}

// 0x5431d4: a SimpleText with the three fonts, text, rectangle and alignment (+0x2dc, the last dword of the 736 B)
void DebriefDelegate::addSimpleText(long fontTag, const char *text, Control *parent, const Point2I &pos, const Point2I &ext, SimpleText::AlignmentType align)
{
   SimpleText *t = new SimpleText;
   manager->addObject(t);
   t->setFont(fontTag);
   t->setFontHL(fontTag);
   t->setFontDisabled(fontTag);
   t->setText(text != 0 && *text != '\0' ? text : " ");
   t->setVisible(true);
   t->resize(pos, ext);
   t->alignment = align;
   parent->addObject(t);
}

// 0x543288: an opaque panel (fill colour 0xf1)
void DebriefDelegate::addPanel(const Point2I &pos, const Point2I &ext, Control *parent)
{
   Control *c = new Control;
   c->mbOpaque = true;
   c->fillColor = 0xf1;
   c->resize(pos, ext);
   c->setVisible(true);
   manager->addObject(c);
   parent->addObject(c);
}

// 0x5432f4: a GuiTextFormat with two fonts and formatted text; its height is then set from the first font line
void DebriefDelegate::addTextFormat(long fontTag, const char *text, Control *parent, const Point2I &pos, Point2I &ext)
{
   GuiTextFormat *f = new GuiTextFormat;
   manager->addObject(f);
   f->setFont(0, fontTag);
   f->setFont(1, fontTag);
   f->resize(pos, ext);
   f->formatControlString(text != 0 && *text != '\0' ? text : " ", ext.x, false, true);
   f->setVisible(true);
   parent->addObject(f);
   ext.y = f->getHeight() + 2;
   f->resize(pos, ext);
}

// 0x5433d0: a BulletSimpleText with the three fonts and text
void DebriefDelegate::addBulletText(long fontTag, const char *text, Control *parent, const Point2I &pos, const Point2I &ext)
{
   BulletSimpleText *t = new BulletSimpleText;
   manager->addObject(t);
   t->setFont(fontTag);
   t->setFontHL(fontTag);
   t->setFontDisabled(fontTag);
   t->setText(text != 0 && *text != '\0' ? text : " ");
   t->setVisible(true);
   t->resize(pos, ext);
   parent->addObject(t);
}

};
